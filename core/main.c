
#include <stdio.h>

int get_valid_number(int *number, int min, int max);
int read_sample_file(void);

void run_fits(void);
void run_replacement(void);
void run_paging(void);

int main(void)
{
    int choice = 0;

    printf("1. Fits  2. Replacement  3. Paging\n");

    if (!read_sample_file())
    {
        printf("Could not read sample file.\n");
        return 1;
    }

    if (!get_valid_number(&choice, 1, 3))
    {
        printf("Invalid choice! Enter a number from 1 to 3.\n");
        return 1;
    }

    if (choice == 1)
        run_fits();

    else if (choice == 2)
        run_replacement();

    else if (choice == 3)
        run_paging();

    return 0;
}
