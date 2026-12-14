
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>
#include <ctype.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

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
        while ((ch = getchar()) != '\n' && ch != EOF);
        return 0;
    }

    if (input[0] == '\n')
        return 0;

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

int read_sample_file(void)
{
    int fd;
    struct stat file_info;
    char buffer[1024];

    fd = open("tests/sample.txt", O_RDONLY);

    if (fd < 0)
    {
        perror("Error opening file");
        return 0;
    }

    if (fstat(fd, &file_info) < 0)
    {
        perror("Error getting file information");
        close(fd);
        return 0;
    }

    ssize_t bytes = read(fd, buffer, sizeof(buffer) - 1);

    if (bytes < 0)
    {
        perror("Error reading file");
        close(fd);
        return 0;
    }

    buffer[bytes] = '\0';

    printf("File size: %ld bytes\n", (long)file_info.st_size);
    printf("File contents:\n%s\n", buffer);

    if (close(fd) < 0)
    {
        perror("Error closing file");
        return 0;
    }

    return 1;
}
