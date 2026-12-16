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
}
