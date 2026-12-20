/* json_mode.c - machine mode for PageScope.
   Reads ONE JSON request from stdin, runs the right module, and prints ONE
   JSON answer. The JSON is read with jsmn (MIT licence, Serge Zaitsev). */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <unistd.h>

#define JSMN_STATIC
#define JSMN_STRICT
#include "jsmn.h"

#define MAX_REQUEST 65536     /* biggest request we accept, in bytes */
#define MAX_TOKENS  1024      /* biggest request we accept, in JSON pieces */

/* how many items fit in each list (see docs/json-format.md) */
#define LIST_REF     200
#define LIST_HOLES   20
#define LIST_OPS     50
#define LIST_TABLE   64
#define LIST_ADDR    50

/* These three are written by the module owners.
   Each one checks its own limits and prints the whole JSON answer. */
void contiguous_json(int algo, const int *holes, int hole_count,
                     const int *kind, const int *pid, const int *size,
                     int op_count);
void replacement_json(int algo, int frames, const int *refs, int ref_count);
void paging_json(int page_size, const int *page_table, int table_count,
                 int tlb_size, const int *addresses, int addr_count);

/* TEMPORARY stand-ins. "weak" means: if a real function with the same name
   exists in another file, the real one is used automatically.
   Delete these two when replacement.c and paging.c have the real ones. */
__attribute__((weak)) void replacement_json(int algo, int frames,
                                            const int *refs, int ref_count)
{
    (void)algo; (void)frames; (void)refs; (void)ref_count;
    printf("{\"ok\": false, \"error\": \"Page replacement is not ready for JSON mode yet\"}\n");
}

__attribute__((weak)) void paging_json(int page_size, const int *page_table,
                                       int table_count, int tlb_size,
                                       const int *addresses, int addr_count)
{
    (void)page_size; (void)page_table; (void)table_count;
    (void)tlb_size; (void)addresses; (void)addr_count;
    printf("{\"ok\": false, \"error\": \"Paging is not ready for JSON mode yet\"}\n");
}

/* the request text and its pieces ("tokens") */
static const char *js;
static jsmntok_t tok[MAX_TOKENS];

/* ---------- errors ---------- */

static void fail(const char *message)
{
    printf("{\"ok\": false, \"error\": \"%s\"}\n", message);
}

static void fail_missing(const char *name)
{
    printf("{\"ok\": false, \"error\": \"Missing field: %s\"}\n", name);
}

static void fail_type(const char *name, const char *what)
{
    printf("{\"ok\": false, \"error\": \"%s must be %s\"}\n", name, what);
}

/* ---------- reading the request ---------- */

/* read all of stdin into buf. Returns the length, -1 if read() fails,
   -2 if the request is bigger than max_len. buf must hold max_len + 1 bytes. */
static int read_request(char *buf, int max_len)
{
    int len = 0;

    while (len <= max_len)
    {
        ssize_t n = read(STDIN_FILENO, buf + len, (size_t)(max_len + 1 - len));
        if (n < 0)
        {
            if (errno == EINTR)
                continue;
            return -1;
        }
        if (n == 0)
            break;
        len += (int)n;
    }

    if (len > max_len)
        return -2;

    buf[len] = '\0';
    return len;
}

/* ---------- walking through the tokens ---------- */

/* the index of the token that comes after token i and everything inside it */
static int skip(int i)
{
    int next = i + 1;
    for (int k = 0; k < tok[i].size; k++)
        next = skip(next);
    return next;
}

/* is token i a string with exactly this text? */
static int same_text(int i, const char *text)
{
    int len = tok[i].end - tok[i].start;
    return tok[i].type == JSMN_STRING && (int)strlen(text) == len &&
           strncmp(js + tok[i].start, text, (size_t)len) == 0;
}

/* inside object number obj, find the value that belongs to key name.
   Returns the value's token index, or -1 if the key is not there. */
static int find_key(int obj, const char *name)
{
    int i = obj + 1;

    if (tok[obj].type != JSMN_OBJECT)
        return -1;

    for (int k = 0; k < tok[obj].size; k++)
    {
        if (same_text(i, name))
            return i + 1;
        i = skip(i);            /* skips the key and its value */
    }
    return -1;
}

/* turn a number token into an int. Returns 1 if it worked. */
static int token_to_int(int i, int *out)
{
    char text[16];
    char *end;
    long value;
    int len = tok[i].end - tok[i].start;

    if (tok[i].type != JSMN_PRIMITIVE || len < 1 || len >= (int)sizeof text)
        return 0;

    memcpy(text, js + tok[i].start, (size_t)len);
    text[len] = '\0';

    errno = 0;
    value = strtol(text, &end, 10);
    if (end == text || *end != '\0' || errno == ERANGE ||
        value < INT_MIN || value > INT_MAX)
        return 0;

    *out = (int)value;
    return 1;
}

/* ---------- getting fields (each prints the error itself and returns 0) ---------- */

static int get_int(int obj, const char *name, int *out)
{
    int v = find_key(obj, name);

    if (v < 0)
    {
        fail_missing(name);
        return 0;
    }
    if (!token_to_int(v, out))
    {
        fail_type(name, "a whole number");
        return 0;
    }
    return 1;
}

/* a text field that must be one of the options. Gives the option's number. */
static int get_choice(int obj, const char *name, const char *const *options,
                      int option_count, int *out, const char *error_message)
{
    int v = find_key(obj, name);

    if (v < 0)
    {
        fail_missing(name);
        return 0;
    }
    for (int k = 0; k < option_count; k++)
        if (same_text(v, options[k]))
        {
            *out = k;
            return 1;
        }
    fail(error_message);
    return 0;
}

/* a list of whole numbers with 1 to max items */
static int get_list(int obj, const char *name, int *out, int max, int *count)
{
    int v = find_key(obj, name);

    if (v < 0)
    {
        fail_missing(name);
        return 0;
    }
    if (tok[v].type != JSMN_ARRAY)
    {
        fail_type(name, "a list of whole numbers");
        return 0;
    }
    if (tok[v].size < 1 || tok[v].size > max)
    {
        printf("{\"ok\": false, \"error\": \"%s must have 1 to %d numbers\"}\n",
               name, max);
        return 0;
    }
    for (int j = 0; j < tok[v].size; j++)
        if (!token_to_int(v + 1 + j, &out[j]))
        {
            fail_type(name, "a list of whole numbers");
            return 0;
        }
    *count = tok[v].size;
    return 1;
}

/* ---------- one function per module ---------- */

static void do_replacement(void)
{
    const char *const names[] = {"FIFO", "LRU", "OPTIMAL", "CLOCK"};
    int algo, frames, refs[LIST_REF], count;

    if (!get_choice(0, "algorithm", names, 4, &algo, "Unknown algorithm"))
        return;
    if (!get_int(0, "frames", &frames))
        return;
    if (!get_list(0, "reference", refs, LIST_REF, &count))
        return;

    replacement_json(algo, frames, refs, count);
}

static void do_paging(void)
{
    int page_size, tlb_size;
    int table[LIST_TABLE], table_count;
    int addresses[LIST_ADDR], addr_count;

    if (!get_int(0, "page_size", &page_size))
        return;
    if (!get_list(0, "page_table", table, LIST_TABLE, &table_count))
        return;
    if (!get_int(0, "tlb_size", &tlb_size))
        return;
    if (!get_list(0, "addresses", addresses, LIST_ADDR, &addr_count))
        return;

    paging_json(page_size, table, table_count, tlb_size, addresses, addr_count);
}

static void do_contiguous(void)
{
    const char *const algo_names[] = {"FIRST_FIT", "BEST_FIT", "WORST_FIT", "NEXT_FIT"};
    const char *const op_names[] = {"alloc", "free"};
    int algo, holes[LIST_HOLES], hole_count;
    int kind[LIST_OPS], pid[LIST_OPS], size[LIST_OPS];
    int ops, item;

    if (!get_choice(0, "algorithm", algo_names, 4, &algo, "Unknown algorithm"))
        return;
    if (!get_list(0, "holes", holes, LIST_HOLES, &hole_count))
        return;

    ops = find_key(0, "operations");
    if (ops < 0)
    {
        fail_missing("operations");
        return;
    }
    if (tok[ops].type != JSMN_ARRAY)
    {
        fail_type("operations", "a list");
        return;
    }
    if (tok[ops].size < 1 || tok[ops].size > LIST_OPS)
    {
        printf("{\"ok\": false, \"error\": \"operations must have 1 to %d items\"}\n",
               LIST_OPS);
        return;
    }

    item = ops + 1;
    for (int j = 0; j < tok[ops].size; j++)
    {
        if (tok[item].type != JSMN_OBJECT)
        {
            fail_type("each operation", "an object like {\\\"op\\\": ...}");
            return;
        }
        if (!get_choice(item, "op", op_names, 2, &kind[j], "op must be alloc or free"))
            return;
        if (!get_int(item, "pid", &pid[j]))
            return;
        size[j] = 0;
        if (kind[j] == 0 && !get_int(item, "size", &size[j]))
            return;
        item = skip(item);
    }

    contiguous_json(algo, holes, hole_count, kind, pid, size, tok[ops].size);
}

/* ---------- the entry point (called from main) ---------- */

/* Returns the exit code for the program. */
int run_json_mode(void)
{
    static char request[MAX_REQUEST + 1];
    jsmn_parser parser;
    int len, count, module;

    len = read_request(request, MAX_REQUEST);
    if (len == -1)
    {
        fail("Could not read the request");
        return 1;
    }
    if (len == -2)
    {
        fail("Request is too big");
        return 0;
    }

    js = request;
    jsmn_init(&parser);
    count = jsmn_parse(&parser, js, (size_t)len, tok, MAX_TOKENS);

    if (count == JSMN_ERROR_NOMEM)
    {
        fail("Request is too big");
        return 0;
    }
    if (count < 1 || tok[0].type != JSMN_OBJECT)
    {
        fail("Request is not valid JSON");
        return 0;
    }
    if (skip(0) != count)
    {
        fail("Request has extra text after the JSON");
        return 0;
    }

    module = find_key(0, "module");
    if (module < 0)
    {
        fail_missing("module");
        return 0;
    }

    if (same_text(module, "contiguous"))
        do_contiguous();
    else if (same_text(module, "replacement"))
        do_replacement();
    else if (same_text(module, "paging"))
        do_paging();
    else
        fail("Unknown module");

    return 0;
}
