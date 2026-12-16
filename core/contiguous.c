#include <stdio.h>
#include <stdlib.h>

struct Block {
    int size;
    int used;               /* 0 = free, 1 = used */
    struct Block *prev;
    struct Block *next;
};

static void show(struct Block *head) {
    for (struct Block *b = head; b != NULL; b = b->next)
        printf("[%s %d] ", b->used ? "used" : "free", b->size);
    printf("\n");
}

/* put a program in block b, keeping the leftover free */
static void take(struct Block *b, int need) {
    if (b->size > need) {
        struct Block *rest = malloc(sizeof *rest);
        if (rest == NULL) return;
        rest->size = b->size - need;
        rest->used = 0;
        rest->prev = b;
        rest->next = b->next;
        if (b->next) b->next->prev = rest;
        b->next = rest;
        b->size = need;
    }
    b->used = 1;
}

static void first_fit(struct Block *head, int need) {
    for (struct Block *b = head; b != NULL; b = b->next)
        if (!b->used && b->size >= need) {
            take(b, need);
            return;
        }
    printf("No space for %d\n", need);
}

static void best_fit(struct Block *head, int need) {
    struct Block *best = NULL;
    for (struct Block *b = head; b != NULL; b = b->next)
        if (!b->used && b->size >= need &&
            (best == NULL || b->size > best->size))
            best = b;               /* biggest so far */
    if (best) take(best, need);
    else printf("No space for %d\n", need);
}
static void worst_fit(struct Block *head, int need) {
    struct Block *best = NULL;
    for (struct Block *b = head; b != NULL; b = b->next)
        if (!b->used && b->size >= need &&
            (best == NULL || b->size < best->size))
            best = b;               /* smallest so far */
    if (best) take(best, need);
    else printf("No space for %d\n", need);
}

static void next_fit(struct Block *head, struct Block **last, int need) {
    if (head == NULL) return;
    struct Block *start = (*last != NULL) ? *last : head;
    struct Block *b = start;
    do {
        if (!b->used && b->size >= need) {
            take(b, need);
            *last = b;                 /* remember where we stopped */
            return;
        }
        b = (b->next != NULL) ? b->next : head;   /* wrap to the start */
    } while (b != start);
    printf("No space for %d\n", need);
}

static void free_block(struct Block *b) {
    b->used = 0;
    if (b->next && !b->next->used) {          /* join with the next gap */
        struct Block *n = b->next;
        b->size += n->size;
        b->next = n->next;
        if (n->next) n->next->prev = b;
        free(n);
    }
    if (b->prev && !b->prev->used) {          /* join with the previous gap */
        struct Block *p = b->prev;
        p->size += b->size;
        p->next = b->next;
        if (b->next) b->next->prev = p;
        free(b);
    }
}

static void stats(struct Block *head) {
    int free_total = 0, biggest = 0, holes = 0;
    for (struct Block *b = head; b != NULL; b = b->next)
        if (!b->used) {
            free_total += b->size;
            holes++;
            if (b->size > biggest) biggest = b->size;
        }
    printf("Free: %d  Holes: %d  Biggest hole: %d\n", free_total, holes, biggest);
    if (free_total > 0)
        printf("External fragmentation: %.0f%%\n",
               100.0 * (free_total - biggest) / free_total);
}

static struct Block *build_memory(void) {
    struct Block *head = NULL, *tail = NULL;
    int sizes[] = {100, 500, 200, 300, 600};
    for (int i = 0; i < 5; i++) {
        struct Block *b = malloc(sizeof *b);
        if (b == NULL) break;
        b->size = sizes[i];
        b->used = 0;
        b->prev = tail;
        b->next = NULL;
        if (tail) tail->next = b;
        else head = b;
        tail = b;
    }
    return head;
}

static void free_memory(struct Block *head) {
    while (head != NULL) {
        struct Block *next = head->next;
        free(head);
        head = next;
    }
}

static void next_fit_demo(void) {
    struct Block *head = build_memory(), *last = NULL;
    printf("Next Fit:\n");
    next_fit(head, &last, 212);
    next_fit(head, &last, 417);
    next_fit(head, &last, 150);
    show(head);
    free_memory(head);
}

static void free_demo(void) {
    struct Block *head = build_memory();
    printf("Freeing and merging:\n");
    first_fit(head, 212);
    first_fit(head, 417);
    show(head);
    stats(head);
    free_block(head->next);     /* free the 212 block */
    show(head);
    stats(head);
    free_memory(head);
}



void run_fits(void) {
    struct Block *head = NULL, *tail = NULL;
    int sizes[] = {100, 500, 200, 300, 600};

    for (int i = 0; i < 5; i++) {
        struct Block *b = malloc(sizeof *b);
        if (b == NULL) break;
        b->size = sizes[i];
        b->used = 0;
        b->prev = tail;
        b->next = NULL;
        if (tail) tail->next = b;
        else head = b;
        tail = b;
    }

    first_fit(head, 212);
    first_fit(head, 417);
    show(head);
    best_fit(head, 150);
    show(head);
    worst_fit(head,100);
    show(head);

    while (head != NULL) {
        struct Block *next = head->next;
        free(head);
        head = next;
    }
next_fit_demo();
free_demo();
}
