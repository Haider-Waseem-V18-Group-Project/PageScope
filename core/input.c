/* Input checks and file rea
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <ctype.h>
#include <string.h>

int get_valid_number(int *number, int min, int max)
{
    char input[100];
    char *end;
    long value;

    printf("Enter a number: ");

    if (fgets(input, sizeof(input), stdin) == NULL)
        return 0;

    if (strchr(input, '\n') == NULL && !feof(stdin))
    {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF)
            ;
        return 0;
    }

    errno = 0;
    value = strtol(input, &end, 10);

    if (end == input || errno == ERANGE)
        return 0;

    while (isspace((unsigned char)*end))
        end++;

    if (*end != '\0')
        return 0;

    if (value < min || value > max)
        return 0;

    *number = (int)value;
    return 1;
}
ding go here */
