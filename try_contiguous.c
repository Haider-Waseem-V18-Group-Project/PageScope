#include <stdio.h>
void contiguous_json(int algo, const int *holes, int hole_count,
                     const int *kind, const int *pid, const int *size, int op_count);
int main(void) {
    int holes[] = {100,500,200,300,600};
    int kind[]  = {0,0,1,0};
    int pid[]   = {1,2,1,3};
    int size[]  = {212,417,0,150};
    contiguous_json(1, holes, 5, kind, pid, size, 4);          /* BEST_FIT doc example */
    /* failures: no space, duplicate pid, free missing pid, then next fit after free */
    int k2[] = {0,0,1,0,0,1,0};
    int p2[] = {1,1,9,2,3,1,4};
    int s2[] = {5000,300,0,1500,100,0,50};
    contiguous_json(3, holes, 5, k2, p2, s2, 7);               /* NEXT_FIT */
    int bad[] = {0};
    contiguous_json(7, holes, 5, bad, bad, bad, 1);            /* bad algorithm */
    int zero[] = {0};
    contiguous_json(0, zero, 1, bad, bad, bad, 1);             /* bad hole */
    return 0;
}
