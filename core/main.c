#include <stdio.h>

void run_fits(void);
void run_replacement(void);
void run_paging(void);

int main(void) {
    int choice = 0;
    printf("1.Fits 2.Replacement 3.Paging: ");
    if (scanf("%d", &choice) != 1) return 1;
    if (choice == 1) run_fits();
    if (choice == 2) run_replacement();
    if (choice == 3) run_paging();
    return 0;
}
