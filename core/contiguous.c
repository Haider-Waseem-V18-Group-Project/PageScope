#include <stdio.h>
#include <stdlib.h>

/* algorithm numbers used by contiguous_json() */
#define ALGO_FIRST 0
#define ALGO_BEST  1
#define ALGO_WORST 2
#define ALGO_NEXT  3

/* operation numbers used by contiguous_json() */
#define OP_ALLOC 0
#define OP_FREE  1

/* limits for contiguous_json() (see docs/json-format.md) */
#define MAX_HOLES 20
#define MAX_OPS   50
#define MAX_SIZE  100000
#define MAX_PID   1000000

struct Block {
    int size;
    int used;               /* 0 = free, 1 = used */
    int pid;                /* process number, -1 when the block is free */
    int hole;               /* starting hole this block belongs to */
    struct Block *prev;
    struct Block *next;
};

static void show(struct Block *head) {
    for (struct Block *b = head; b != NULL; b = b->next)
        printf("[%s %d] ", b->used ? "used" : "free", b->size);
    printf("\n");
}

/* put a program in block b, keeping the leftover free.
   Returns 1 if it worked, 0 if the leftover block could not be created. */
static int take(struct Block *b, int need, int pid) {
    if (b->size > need) {
        struct Block *rest = malloc(sizeof *rest);
        if (rest == NULL) return 0;
        rest->size = b->size - need;
        rest->used = 0;
        rest->pid = -1;
        rest->hole = b->hole;
        rest->prev = b;
        rest->next = b->next;
        if (b->next) b->next->prev = rest;
        b->next = rest;
        b->size = need;
    }
    b->used = 1;
    b->pid = pid;
    return 1;
}

/* The four fit functions return the block the program was placed in,
   or NULL if there was no space. They print nothing. */

static struct Block *first_fit(struct Block *head, int need, int pid) {
    for (struct Block *b = head; b != NULL; b = b->next)
        if (!b->used && b->size >= need)
            return take(b, need, pid) ? b : NULL;
    return NULL;
}

static struct Block *best_fit(struct Block *head, int need, int pid) {
    struct Block *best = NULL;
    for (struct Block *b = head; b != NULL; b = b->next)
        if (!b->used && b->size >= need &&
            (best == NULL || b->size < best->size))
            best = b;               /* smallest so far */
    if (best != NULL && take(best, need, pid)) return best;
    return NULL;
}

static struct Block *worst_fit(struct Block *head, int need, int pid) {
    struct Block *worst = NULL;
    for (struct Block *b = head; b != NULL; b = b->next)
        if (!b->used && b->size >= need &&
            (worst == NULL || b->size > worst->size))
            worst = b;              /* biggest so far */
    if (worst != NULL && take(worst, need, pid)) return worst;
    return NULL;
}

static struct Block *next_fit(struct Block *head, struct Block **last,
                              int need, int pid) {
    if (head == NULL) return NULL;
    struct Block *start = (*last != NULL) ? *last : head;
    struct Block *b = start;
    do {
        if (!b->used && b->size >= need) {
            if (!take(b, need, pid)) return NULL;
            *last = b;                 /* remember where we stopped */
            return b;
        }
        b = (b->next != NULL) ? b->next : head;   /* wrap to the start */
    } while (b != start);
    return NULL;
}

/* last is the Next Fit pointer (may be NULL): keep it valid when blocks merge */
static void free_block(struct Block *b, struct Block **last) {
    b->used = 0;
    b->pid = -1;
    if (b->next && !b->next->used && b->next->hole == b->hole) {          /* join with the next gap */
        struct Block *n = b->next;
        b->size += n->size;
        b->next = n->next;
        if (n->next) n->next->prev = b;
        if (last && *last == n) *last = b;
        free(n);
    }
    if (b->prev && !b->prev->used && b->prev->hole == b->hole) {          /* join with the previous gap */
        struct Block *p = b->prev;
        p->size += b->size;
        p->next = b->next;
        if (b->next) b->next->prev = p;
        if (last && *last == b) *last = p;
        free(b);
    }
}

/* work out the fragmentation numbers (used by the text and JSON output) */
static void get_stats(struct Block *head, int *free_total, int *holes,
                      int *biggest, int *frag_percent) {
    *free_total = 0;
    *holes = 0;
    *biggest = 0;
    for (struct Block *b = head; b != NULL; b = b->next)
        if (!b->used) {
            *free_total += b->size;
            (*holes)++;
            if (b->size > *biggest) *biggest = b->size;
        }
    *frag_percent = 0;
    if (*free_total > 0)
        *frag_percent = (int)(100.0 * (*free_total - *biggest) / *free_total + 0.5);
}

static void stats(struct Block *head) {
    int free_total, holes, biggest, frag;
    get_stats(head, &free_total, &holes, &biggest, &frag);
    printf("Free: %d  Holes: %d  Biggest hole: %d\n", free_total, holes, biggest);
    if (free_total > 0)
        printf("External fragmentation: %d%%\n", frag);
}

static void free_memory(struct Block *head) {
    while (head != NULL) {
        struct Block *next = head->next;
        free(head);
        head = next;
    }
}

/* build memory from a list of free block sizes; NULL if malloc fails */
static struct Block *build_list(const int *sizes, int count) {
    struct Block *head = NULL, *tail = NULL;
    for (int i = 0; i < count; i++) {
        struct Block *b = malloc(sizeof *b);
        if (b == NULL) {
            free_memory(head);
            return NULL;
        }
        b->size = sizes[i];
        b->used = 0;
        b->pid = -1;
        b->hole = i;
        b->prev = tail;
        b->next = NULL;
        if (tail) tail->next = b;
        else head = b;
        tail = b;
    }
    return head;
}

static struct Block *build_memory(void) {
    int sizes[] = {100, 500, 200, 300, 600};
    return build_list(sizes, 5);
}

/* used by the menu demos: say so if the fit function found no space */
static void say_if_failed(struct Block *placed, int need) {
    if (placed == NULL) printf("No space for %d\n", need);
}

static void next_fit_demo(void) {
    struct Block *head = build_memory(), *last = NULL;
    if (head == NULL) return;
    printf("Next Fit:\n");
    say_if_failed(next_fit(head, &last, 212, 1), 212);
    say_if_failed(next_fit(head, &last, 417, 2), 417);
    say_if_failed(next_fit(head, &last, 150, 3), 150);
    show(head);
    free_memory(head);
}

static void free_demo(void) {
    struct Block *head = build_memory();
    if (head == NULL) return;
    printf("Freeing and merging:\n");
    say_if_failed(first_fit(head, 212, 1), 212);
    say_if_failed(first_fit(head, 417, 2), 417);
    show(head);
    stats(head);
    free_block(head->next, NULL);     /* free the 212 block */
    show(head);
    stats(head);
    free_memory(head);
}

void run_fits(void) {
    struct Block *head = build_memory();
    if (head == NULL) return;

    say_if_failed(first_fit(head, 212, 1), 212);
    say_if_failed(first_fit(head, 417, 2), 417);
    show(head);
    say_if_failed(best_fit(head, 150, 3), 150);
    show(head);
    say_if_failed(worst_fit(head, 100, 4), 100);
    show(head);
    free_memory(head);

    next_fit_demo();
    free_demo();
}

/* ---------- JSON mode ---------- */

static const char *algo_name(int algo) {
    if (algo == ALGO_FIRST) return "FIRST_FIT";
    if (algo == ALGO_BEST)  return "BEST_FIT";
    if (algo == ALGO_WORST) return "WORST_FIT";
    return "NEXT_FIT";
}

/* find the used block that belongs to process pid (NULL if none) */
static struct Block *find_pid(struct Block *head, int pid) {
    for (struct Block *b = head; b != NULL; b = b->next)
        if (b->used && b->pid == pid) return b;
    return NULL;
}

/* where a block starts = the sizes of all blocks before it */
static int start_of(struct Block *head, struct Block *target) {
    int pos = 0;
    for (struct Block *b = head; b != NULL && b != target; b = b->next)
        pos += b->size;
    return pos;
}

static void print_blocks_json(struct Block *head) {
    int pos = 0;
    printf("\"blocks\": [");
    for (struct Block *b = head; b != NULL; b = b->next) {
        if (b != head) printf(", ");
        printf("{\"start\": %d, \"size\": %d, \"pid\": %d}",
               pos, b->size, b->used ? b->pid : -1);
        pos += b->size;
    }
    printf("]");
}

static void print_stats_json(struct Block *head) {
    int free_total, holes, biggest, frag;
    get_stats(head, &free_total, &holes, &biggest, &frag);
    printf("\"stats\": {\"free_total\": %d, \"hole_count\": %d, "
           "\"largest_hole\": %d, \"external_fragmentation\": %d}",
           free_total, holes, biggest, frag);
}

static void print_error_json(const char *message) {
    printf("{\"ok\": false, \"error\": \"%s\"}\n", message);
}

/* Runs the operations and prints the whole JSON answer.
   algo: ALGO_*   holes: sizes of the free blocks memory starts with
   kind[i]: OP_ALLOC or OP_FREE   pid[i]: process number   size[i]: size (alloc only) */
void contiguous_json(int algo, const int *holes, int hole_count,
                     const int *kind, const int *pid, const int *size,
                     int op_count) {
    /* 1. check the request first, so nothing is printed if it is wrong */
    if (algo < ALGO_FIRST || algo > ALGO_NEXT) {
        print_error_json("Unknown algorithm");
        return;
    }
    if (hole_count < 1 || hole_count > MAX_HOLES) {
        print_error_json("holes must have 1 to 20 numbers");
        return;
    }
    if (op_count < 1 || op_count > MAX_OPS) {
        print_error_json("operations must have 1 to 50 items");
        return;
    }
    for (int i = 0; i < hole_count; i++)
        if (holes[i] < 1 || holes[i] > MAX_SIZE) {
            print_error_json("each hole must be between 1 and 100000");
            return;
        }
    for (int i = 0; i < op_count; i++) {
        if (kind[i] != OP_ALLOC && kind[i] != OP_FREE) {
            print_error_json("op must be alloc or free");
            return;
        }
        if (pid[i] < 1 || pid[i] > MAX_PID) {
            print_error_json("pid must be between 1 and 1000000");
            return;
        }
        if (kind[i] == OP_ALLOC && (size[i] < 1 || size[i] > MAX_SIZE)) {
            print_error_json("size must be between 1 and 100000");
            return;
        }
    }

    /* 2. build memory and run every operation */
    struct Block *head = build_list(holes, hole_count);
    struct Block *last = NULL;      /* for Next Fit */
    if (head == NULL) {
        print_error_json("Out of memory");
        return;
    }

    printf("{\"ok\": true, \"module\": \"contiguous\", \"algorithm\": \"%s\", "
           "\"steps\": [", algo_name(algo));

    for (int i = 0; i < op_count; i++) {
        int success = 0, start = -1, step_size = size[i];
        char message[80] = "";

        if (kind[i] == OP_ALLOC) {
            if (find_pid(head, pid[i]) != NULL) {
                snprintf(message, sizeof message,
                         "Process %d is already in memory", pid[i]);
            } else {
                struct Block *placed = NULL;
                if (algo == ALGO_FIRST)
                    placed = first_fit(head, size[i], pid[i]);
                else if (algo == ALGO_BEST)
                    placed = best_fit(head, size[i], pid[i]);
                else if (algo == ALGO_WORST)
                    placed = worst_fit(head, size[i], pid[i]);
                else
                    placed = next_fit(head, &last, size[i], pid[i]);

                if (placed != NULL) {
                    success = 1;
                    start = start_of(head, placed);
                } else {
                    snprintf(message, sizeof message, "No space for %d", size[i]);
                }
            }
        } else {
            struct Block *b = find_pid(head, pid[i]);
            step_size = -1;
            if (b == NULL) {
                snprintf(message, sizeof message,
                         "Process %d is not in memory", pid[i]);
            } else {
                success = 1;
                start = start_of(head, b);
                step_size = b->size;
                free_block(b, &last); /* b may be freed here, do not use it again */
            }
        }

        if (i > 0) printf(", ");
        printf("{\"op\": \"%s\", \"pid\": %d, \"size\": %d, \"success\": %s, "
               "\"start\": %d, ",
               kind[i] == OP_ALLOC ? "alloc" : "free", pid[i], step_size,
               success ? "true" : "false", start);
        if (!success) printf("\"message\": \"%s\", ", message);
        print_blocks_json(head);
        printf(", ");
        print_stats_json(head);
        printf("}");
    }

    printf("]}\n");
    free_memory(head);
}
