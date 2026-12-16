#include <stdio.h>

#include <stdlib.h>

#include <errno.h>

#include <ctype.h>



void run_paging(void)

{

    char line[128];

    char *end;

    long address;

    int page, position, frame, i, hit = 0;

    long real_address;



    static int tlb_page[4] = {-1, -1, -1, -1};

    static int tlb_frame[4];

    static int next = 0;



    printf("Enter address (0-63): ");

    if (fgets(line, sizeof(line), stdin) == NULL) {

        printf("Error: could not read input.\n");

        return;

    }



    errno = 0;

    address = strtol(line, &end, 10);



    if (end == line || errno == ERANGE) {

        printf("Error: enter a whole-number address.\n");

        return;

    }



    while (isspace((unsigned char)*end)) {

        end++;

    }



    if (*end != '\0') {

        printf("Error: enter a whole-number address.\n");

        return;

    }



    if (address < 0 || address >= 64) {

        printf("Error: address must be between 0 and 63.\n");

        return;

    }

page = (int)(address / 4);

    position = (int)(address % 4);



    for (i = 0; i < 4; i++) {

        if (tlb_page[i] == page) {

            frame = tlb_frame[i];

            hit = 1;

            break;

        }

    }



    if (hit) {

        printf("TLB: hit\n");

    } else {

        printf("TLB: miss\n");

        frame = page % 4;

        tlb_page[next] = page;

        tlb_frame[next] = frame;

        next = (next + 1) % 4;

    }



    real_address = frame * 4 + position;



    printf("Page number: %d\n", page);

    printf("Position: %d\n", position);

    printf("Real address: %ld\n", real_address);

}

