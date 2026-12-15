#include <stdio.h>
#include <stdlib.h>

#define MAX_FRAMES 50
#define MAX_REF 200

static int read_int_in_range(const char *prompt, int min_val, int max_val, int *out)
{
    int ch;
    while (1)
    {
        printf("%s", prompt);
        if (scanf("%d", out) == 1)
        {
            while ((ch = getchar()) != '\n' && ch != EOF)
            {
            }
            if (*out >= min_val && *out <= max_val)
            {
                return 1;
            }
            printf("Please enter a value between %d and %d.\n", min_val, max_val);
        }
        else
        {
            if (feof(stdin))
            {
                return 0;
            }
            while ((ch = getchar()) != '\n' && ch != EOF)
            {
            }
            printf("Invalid input! Please enter a valid integer.\n");
        }
    }
}

static int read_reference_string(int *refs, int max_len)
{
    int n = 0;
    if (!read_int_in_range("Enter number of page references: ", 1, max_len, &n))
    {
        return 0;
    }

    for (int i = 0; i < n; i++)
    {
        char prompt[64];
        snprintf(prompt, sizeof(prompt), "Enter reference [%d]: ", i + 1);
        if (!read_int_in_range(prompt, 0, 1000000, &refs[i]))
        {
            return 0;
        }
    }
    return n;
}

static void print_frames(const int *frames, int count)
{
    printf("[");
    for (int i = 0; i < count; i++)
    {
        if (frames[i] == -1)
        {
            printf(" -");
        }
        else
        {
            printf(" %d", frames[i]);
        }
    }
    printf(" ]");
}

static void sim_fifo(const int *refs, int n, int frame_count)
{
    int frames[MAX_FRAMES];
    int next_idx = 0, used = 0, hits = 0, faults = 0;

    for (int i = 0; i < frame_count; i++)
    {
        frames[i] = -1;
    }

    printf("\n--- FIFO Page Replacement ---\n");
    for (int i = 0; i < n; i++)
    {
        int page = refs[i];
        int hit = 0;
        int replaced = -1;

        for (int f = 0; f < used; f++)
        {
            if (frames[f] == page)
            {
                hit = 1;
                break;
            }
        }

        if (hit)
        {
            hits++;
        }
        else
        {
            faults++;
            if (used < frame_count)
            {
                frames[used++] = page;
            }
            else
            {
                replaced = frames[next_idx];
                frames[next_idx] = page;
                next_idx = (next_idx + 1) % frame_count;
            }
        }

        printf("Step %d (Page %d): ", i + 1, page);
        print_frames(frames, frame_count);
        printf(" | %s", hit ? "HIT" : "FAULT");
        if (replaced != -1)
        {
            printf(" | Replaced: %d", replaced);
        }
        printf("\n");
    }
    printf("Total Hits: %d | Total Faults: %d\n", hits, faults);
}

static void sim_lru(const int *refs, int n, int frame_count)
{
    int frames[MAX_FRAMES];
    int last_used[MAX_FRAMES];
    int used = 0, hits = 0, faults = 0;

    for (int i = 0; i < frame_count; i++)
    {
        frames[i] = -1;
        last_used[i] = -1;
    }

    printf("\n--- LRU Page Replacement ---\n");
    for (int i = 0; i < n; i++)
    {
        int page = refs[i];
        int hit_idx = -1;
        int replaced = -1;

        for (int f = 0; f < used; f++)
        {
            if (frames[f] == page)
            {
                hit_idx = f;
                break;
            }
        }

        if (hit_idx != -1)
        {
            hits++;
            last_used[hit_idx] = i;
        }
        else
        {
            faults++;
            if (used < frame_count)
            {
                frames[used] = page;
                last_used[used] = i;
                used++;
            }
            else
            {
                int lru_pos = 0;
                for (int f = 1; f < frame_count; f++)
                {
                    if (last_used[f] < last_used[lru_pos])
                    {
                        lru_pos = f;
                    }
                }
                replaced = frames[lru_pos];
                frames[lru_pos] = page;
                last_used[lru_pos] = i;
            }
        }

        printf("Step %d (Page %d): ", i + 1, page);
        print_frames(frames, frame_count);
        printf(" | %s", (hit_idx != -1) ? "HIT" : "FAULT");
        if (replaced != -1)
        {
            printf(" | Replaced: %d", replaced);
        }
        printf("\n");
    }
    printf("Total Hits: %d | Total Faults: %d\n", hits, faults);
}

static void sim_optimal(const int *refs, int n, int frame_count)
{
    int frames[MAX_FRAMES];
    int used = 0, hits = 0, faults = 0;

    for (int i = 0; i < frame_count; i++)
    {
        frames[i] = -1;
    }

    printf("\n--- Optimal Page Replacement ---\n");
    for (int i = 0; i < n; i++)
    {
        int page = refs[i];
        int hit = 0;
        int replaced = -1;

        for (int f = 0; f < used; f++)
        {
            if (frames[f] == page)
            {
                hit = 1;
                break;
            }
        }

        if (hit)
        {
            hits++;
        }
        else
        {
            faults++;
            if (used < frame_count)
            {
                frames[used++] = page;
            }
            else
            {
                int victim = 0;
                int farthest = -1;

                for (int f = 0; f < frame_count; f++)
                {
                    int next_use = n + 1;
                    for (int k = i + 1; k < n; k++)
                    {
                        if (refs[k] == frames[f])
                        {
                            next_use = k;
                            break;
                        }
                    }
                    if (next_use > farthest)
                    {
                        farthest = next_use;
                        victim = f;
                    }
                }

                replaced = frames[victim];
                frames[victim] = page;
            }
        }

        printf("Step %d (Page %d): ", i + 1, page);
        print_frames(frames, frame_count);
        printf(" | %s", hit ? "HIT" : "FAULT");
        if (replaced != -1)
        {
            printf(" | Replaced: %d", replaced);
        }
        printf("\n");
    }
    printf("Total Hits: %d | Total Faults: %d\n", hits, faults);
}

static void sim_clock(const int *refs, int n, int frame_count)
{
    int frames[MAX_FRAMES];
    int ref_bit[MAX_FRAMES];
    int used = 0, hand = 0, hits = 0, faults = 0;

    for (int i = 0; i < frame_count; i++)
    {
        frames[i] = -1;
        ref_bit[i] = 0;
    }

    printf("\n--- Clock (Second-Chance) Page Replacement ---\n");
    for (int i = 0; i < n; i++)
    {
        int page = refs[i];
        int hit_idx = -1;
        int replaced = -1;

        for (int f = 0; f < used; f++)
        {
            if (frames[f] == page)
            {
                hit_idx = f;
                break;
            }
        }

        if (hit_idx != -1)
        {
            hits++;
            ref_bit[hit_idx] = 1;
        }
        else
        {
            faults++;
            if (used < frame_count)
            {
                frames[used] = page;
                ref_bit[used] = 1;
                used++;
                if (used == frame_count)
                {
                    hand %= frame_count;
                }
            }
            else
            {
                while (ref_bit[hand] == 1)
                {
                    ref_bit[hand] = 0;
                    hand = (hand + 1) % frame_count;
                }
                replaced = frames[hand];
                frames[hand] = page;
                ref_bit[hand] = 1;
                hand = (hand + 1) % frame_count;
            }
        }

        printf("Step %d (Page %d): ", i + 1, page);
        print_frames(frames, frame_count);
        printf(" | Bits: [");
        for (int f = 0; f < frame_count; f++)
        {
            if (frames[f] == -1)
            {
                printf(" -");
            }
            else
            {
                printf(" %d", ref_bit[f]);
            }
        }
        printf(" ] | Hand->%d | %s", hand, (hit_idx != -1) ? "HIT" : "FAULT");
        if (replaced != -1)
        {
            printf(" | Replaced: %d", replaced);
        }
        printf("\n");
    }
    printf("Total Hits: %d | Total Faults: %d\n", hits, faults);
}

void run_replacement(void)
{
    int frame_count = 0;
    int algo_choice = 0;
    int refs[MAX_REF];
    int ref_count = 0;

    if (!read_int_in_range("Enter number of frames (1-50): ", 1, MAX_FRAMES, &frame_count))
    {
        return;
    }

    ref_count = read_reference_string(refs, MAX_REF);
    if (ref_count <= 0)
    {
        return;
    }

    printf("Choose algorithm:\n");
    printf("1. FIFO\n2. LRU\n3. Optimal\n4. Clock\n5. All (Compare)\n");
    if (!read_int_in_range("Enter choice (1-5): ", 1, 5, &algo_choice))
    {
        return;
    }

    if (algo_choice == 1 || algo_choice == 5)
    {
        sim_fifo(refs, ref_count, frame_count);
    }
    if (algo_choice == 2 || algo_choice == 5)
    {
        sim_lru(refs, ref_count, frame_count);
    }
    if (algo_choice == 3 || algo_choice == 5)
    {
        sim_optimal(refs, ref_count, frame_count);
    }
    if (algo_choice == 4 || algo_choice == 5)
    {
        sim_clock(refs, ref_count, frame_count);
    }
}
