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


/* ---------- JSON mode ---------- */

#define PG_MAX_PAGE_SIZE 4096
#define PG_MAX_TABLE     64
#define PG_MAX_FRAME     1000
#define PG_MAX_TLB       16
#define PG_MAX_ADDR      50
#define PG_MAX_ADDRESS   1000000

static void paging_json_error(const char *message)
{
    printf("{\"ok\": false, \"error\": \"%s\"}\n", message);
}

/* Translates every address and prints one complete JSON answer.
   page_table[p] is the frame of page p, or -1 if page p is not in memory.
   The TLB replaces its oldest entry first (FIFO). */
void paging_json(int page_size, const int *page_table, int table_count,
                 int tlb_size, const int *addresses, int addr_count)
{
    int tlb_page[PG_MAX_TLB];
    int tlb_frame[PG_MAX_TLB];
    int next = 0;

    /* 1. check the request first, so nothing is printed if it is wrong */
    if (page_size < 1 || page_size > PG_MAX_PAGE_SIZE)
    {
        paging_json_error("page_size must be between 1 and 4096");
        return;
    }
    if (table_count < 1 || table_count > PG_MAX_TABLE)
    {
        paging_json_error("page_table must have 1 to 64 entries");
        return;
    }
    for (int i = 0; i < table_count; i++)
    {
        if (page_table[i] < -1 || page_table[i] > PG_MAX_FRAME)
        {
            paging_json_error("each page table entry must be -1 or between 0 and 1000");
            return;
        }
    }
    if (tlb_size < 1 || tlb_size > PG_MAX_TLB)
    {
        paging_json_error("tlb_size must be between 1 and 16");
        return;
    }
    if (addr_count < 1 || addr_count > PG_MAX_ADDR)
    {
        paging_json_error("addresses must have 1 to 50 numbers");
        return;
    }
    for (int i = 0; i < addr_count; i++)
    {
        if (addresses[i] < 0 || addresses[i] > PG_MAX_ADDRESS)
        {
            paging_json_error("each address must be between 0 and 1000000");
            return;
        }
    }

    /* 2. translate each address */
    for (int i = 0; i < tlb_size; i++)
    {
        tlb_page[i] = -1;
        tlb_frame[i] = -1;
    }

    printf("{\"ok\": true, \"module\": \"paging\", \"steps\": [");

    for (int a = 0; a < addr_count; a++)
    {
        int page = addresses[a] / page_size;
        int offset = addresses[a] % page_size;
        int frame = -1;
        int hit = 0;
        int valid = 0;
        char message[80] = "";

        for (int i = 0; i < tlb_size; i++)
        {
            if (tlb_page[i] == page)
            {
                frame = tlb_frame[i];
                hit = 1;
                valid = 1;
                break;
            }
        }

        if (!hit)
        {
            if (page >= table_count)
            {
                snprintf(message, sizeof message,
                         "page %d is outside the page table", page);
            }
            else if (page_table[page] == -1)
            {
                snprintf(message, sizeof message,
                         "page %d is not in memory", page);
            }
            else
            {
                frame = page_table[page];
                valid = 1;
                tlb_page[next] = page;          /* only valid pages enter the TLB */
                tlb_frame[next] = frame;
                next = (next + 1) % tlb_size;
            }
        }

        if (a > 0)
        {
            printf(", ");
        }
        printf("{\"logical\": %d, \"page\": %d, \"offset\": %d, \"tlb\": \"%s\", "
               "\"valid\": %s, \"frame\": %d, \"physical\": %d, ",
               addresses[a], page, offset, hit ? "hit" : "miss",
               valid ? "true" : "false", valid ? frame : -1,
               valid ? frame * page_size + offset : -1);
        if (!valid)
        {
            printf("\"error\": \"%s\", ", message);
        }
        printf("\"tlb_after\": [");
        for (int i = 0; i < tlb_size; i++)
        {
            printf(i > 0 ? ", %d" : "%d", tlb_page[i]);
        }
        printf("]}");
    }

    printf("]}\n");
}
