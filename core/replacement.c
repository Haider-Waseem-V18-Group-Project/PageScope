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

/* ---- output helpers: the same code prints the menu text or the JSON answer ---- */

static int json_mode = 0;      /* 1 while replacement_json() is running */
static int steps_printed = 0;

static void out_begin(const char *title, const char *json_name, int frame_count)
{
    if (json_mode)
    {
        printf("{\"ok\": true, \"module\": \"replacement\", \"algorithm\": \"%s\", "
               "\"frames\": %d, \"steps\": [", json_name, frame_count);
        steps_printed = 0;
    }
    else
    {
        printf("\n--- %s Page Replacement ---\n", title);
    }
}

/* ref_bit is NULL for every algorithm except Clock */
static void out_step(int step_no, int page, const int *frames, int frame_count,
                     int hit, int replaced, const int *ref_bit, int hand)
{
    if (json_mode)
    {
        if (steps_printed > 0)
        {
            printf(", ");
        }
        steps_printed++;
        printf("{\"page\": %d, \"frames\": [", page);
        for (int f = 0; f < frame_count; f++)
        {
            printf(f > 0 ? ", %d" : "%d", frames[f]);
        }
        printf("], \"result\": \"%s\", \"replaced\": %d", hit ? "hit" : "fault", replaced);
        if (ref_bit != NULL)
        {
            printf(", \"ref_bits\": [");
            for (int f = 0; f < frame_count; f++)
            {
                printf(f > 0 ? ", %d" : "%d", frames[f] == -1 ? -1 : ref_bit[f]);
            }
            printf("], \"hand\": %d", hand);
        }
        printf("}");
    }
    else
    {
        printf("Step %d (Page %d): ", step_no, page);
        print_frames(frames, frame_count);
        if (ref_bit != NULL)
        {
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
            printf(" ] | Hand->%d", hand);
        }
        printf(" | %s", hit ? "HIT" : "FAULT");
        if (replaced != -1)
        {
            printf(" | Replaced: %d", replaced);
        }
        printf("\n");
    }
}

static void out_end(int hits, int faults)
{
    if (json_mode)
    {
        printf("], \"hits\": %d, \"faults\": %d}\n", hits, faults);
    }
    else
    {
        printf("Total Hits: %d | Total Faults: %d\n", hits, faults);
    }
}

static void sim_fifo(const int *refs, int n, int frame_count)
{
    int frames[MAX_FRAMES];
    int next_idx = 0, used = 0, hits = 0, faults = 0;

    for (int i = 0; i < frame_count; i++)
    {
        frames[i] = -1;
    }

    out_begin("FIFO", "FIFO", frame_count);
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

        out_step(i + 1, page, frames, frame_count, hit, replaced, NULL, 0);
    }
    out_end(hits, faults);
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

    out_begin("LRU", "LRU", frame_count);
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

        out_step(i + 1, page, frames, frame_count, hit_idx != -1, replaced, NULL, 0);
    }
    out_end(hits, faults);
}

static void sim_optimal(const int *refs, int n, int frame_count)
{
    int frames[MAX_FRAMES];
    int used = 0, hits = 0, faults = 0;

    for (int i = 0; i < frame_count; i++)
    {
        frames[i] = -1;
    }

    out_begin("Optimal", "OPTIMAL", frame_count);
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

        out_step(i + 1, page, frames, frame_count, hit, replaced, NULL, 0);
    }
    out_end(hits, faults);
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

    out_begin("Clock (Second-Chance)", "CLOCK", frame_count);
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

        out_step(i + 1, page, frames, frame_count, hit_idx != -1, replaced, ref_bit, hand);
    }
    out_end(hits, faults);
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

/* JSON mode: algo is 0 = FIFO, 1 = LRU, 2 = OPTIMAL, 3 = CLOCK.
   Checks the request, then prints one complete JSON answer. */
void replacement_json(int algo, int frames, const int *refs, int ref_count)
{
    if (algo < 0 || algo > 3)
    {
        printf("{\"ok\": false, \"error\": \"Unknown algorithm\"}\n");
        return;
    }
    if (frames < 1 || frames > MAX_FRAMES)
    {
        printf("{\"ok\": false, \"error\": \"frames must be between 1 and %d\"}\n", MAX_FRAMES);
        return;
    }
    if (ref_count < 1 || ref_count > MAX_REF)
    {
        printf("{\"ok\": false, \"error\": \"reference must have 1 to %d numbers\"}\n", MAX_REF);
        return;
    }
    for (int i = 0; i < ref_count; i++)
    {
        if (refs[i] < 0 || refs[i] > 1000000)
        {
            printf("{\"ok\": false, \"error\": \"each page number must be between 0 and 1000000\"}\n");
            return;
        }
    }

    json_mode = 1;
    if (algo == 0)
    {
        sim_fifo(refs, ref_count, frames);
    }
    else if (algo == 1)
    {
        sim_lru(refs, ref_count, frames);
    }
    else if (algo == 2)
    {
        sim_optimal(refs, ref_count, frames);
    }
    else
    {
        sim_clock(refs, ref_count, frames);
    }
    json_mode = 0;
}
