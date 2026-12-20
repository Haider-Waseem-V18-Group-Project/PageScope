# PageScope JSON format (draft v2, checked against the Sprint 1 core)

## How it works

1. The server starts the C core in machine mode: `./pagescope --json`
2. The server sends it ONE request (text in the layout below).
3. The C core prints ONE response (text in the layout below) and stops.

In this mode the core prints NOTHING else: no menu, no prompts, no sample file text. If anything else is printed, the answer breaks.

## Rules for everyone

- Every request has `"module"`: `"contiguous"`, `"paging"` or `"replacement"`.
- Every response starts with `"ok"`: `true` or `false`.
- If `"ok"` is `false`, the response has an `"error"` message a student can understand, and nothing else.
- `"ok": false` is only for a wrong REQUEST (unknown algorithm, 0 frames, a missing field, a number out of range). A normal result such as "page fault", "no space" or "invalid address" is NOT an error. It is `"ok": true`.
- `-1` means "empty" or "none" everywhere.
- All numbers are whole numbers.

Error example:

```
{"ok": false, "error": "frames must be between 1 and 50"}
```

---

## 1. Page replacement

Algorithm names: `"FIFO"`, `"LRU"`, `"OPTIMAL"`, `"CLOCK"` (one algorithm per request; to compare, send several requests)

Request:

```
{"module": "replacement", "algorithm": "FIFO", "frames": 3,
 "reference": [1,2,3,4,1,2,5,1,2,3,4,5]}
```

Response (one step for every number in "reference"; three of the 12 steps are shown here):

```
{"ok": true, "module": "replacement", "algorithm": "FIFO", "frames": 3,
 "steps": [
   {"page": 1, "frames": [1,-1,-1], "result": "fault", "replaced": -1},
   {"page": 4, "frames": [4,2,3],   "result": "fault", "replaced": 1},
   {"page": 1, "frames": [5,1,2],   "result": "hit",   "replaced": -1}
 ],
 "hits": 3, "faults": 9}
```

What each step means:

- `page`: the page being asked for.
- `frames`: what is in the frames AFTER this step (`-1` = empty frame).
- `result`: `"hit"` or `"fault"`.
- `replaced`: the page that was pushed out, or `-1` if nothing was pushed out.

The totals `"hits"` and `"faults"` come after the steps.

Clock only: every step also has `"ref_bits"` (one value per frame: 0 or 1, or `-1` for an empty frame) and `"hand"` (which frame, counting from 0, the clock hand points to after this step).

---

## 2. Contiguous allocation

Algorithm names: `"FIRST_FIT"`, `"BEST_FIT"`, `"WORST_FIT"`, `"NEXT_FIT"`

Request:

- `holes`: the sizes of the free blocks memory starts with, from left to right. One big memory is just one number, like `[1000]`.
- `operations`: what to do, in order. `op` is `"alloc"` or `"free"`. `pid` is the process number (1 or more).

```
{"module": "contiguous", "algorithm": "BEST_FIT",
 "holes": [100,500,200,300,600],
 "operations": [
   {"op": "alloc", "pid": 1, "size": 212},
   {"op": "alloc", "pid": 2, "size": 417},
   {"op": "free",  "pid": 1},
   {"op": "alloc", "pid": 3, "size": 150}
 ]}
```

Response (one step for every operation; steps 1 and 4 are shown here):

```
{"ok": true, "module": "contiguous", "algorithm": "BEST_FIT",
 "steps": [
   {"op": "alloc", "pid": 1, "size": 212, "success": true, "start": 800,
    "blocks": [ {"start": 0,    "size": 100, "pid": -1},
                {"start": 100,  "size": 500, "pid": -1},
                {"start": 600,  "size": 200, "pid": -1},
                {"start": 800,  "size": 212, "pid": 1},
                {"start": 1012, "size": 88,  "pid": -1},
                {"start": 1100, "size": 600, "pid": -1} ],
    "stats": {"free_total": 1488, "hole_count": 5, "largest_hole": 600,
              "external_fragmentation": 60}},
   {"op": "alloc", "pid": 3, "size": 150, "success": true, "start": 600,
    "blocks": [ {"start": 0,    "size": 100, "pid": -1},
                {"start": 100,  "size": 417, "pid": 2},
                {"start": 517,  "size": 83,  "pid": -1},
                {"start": 600,  "size": 150, "pid": 3},
                {"start": 750,  "size": 350, "pid": -1},
                {"start": 1100, "size": 600, "pid": -1} ],
    "stats": {"free_total": 1133, "hole_count": 4, "largest_hole": 600,
              "external_fragmentation": 47}}
 ]}
```

What each step means:

- `blocks`: the whole memory from left to right AFTER this step. `"pid": -1` means a free gap. `start` is worked out by adding up the sizes before it.
- `success`: `false` if there was no gap big enough (or the pid was wrong, see below). Then `"start"` is `-1`, `"blocks"` is unchanged, and the step has a `"message"` such as `"No space for 700"`.
- `stats`: the same numbers the core prints today. `external_fragmentation` is a whole-number percent.
- A `free` step has the same fields: `size` is the size of the block that was released and `start` is where it was (both `-1` if it failed).
- A `free` step for a pid that is not in memory, or an `alloc` for a pid that is already in memory, is also `"success": false` with a `"message"`.

---

## 3. Paging and TLB

Request:

- `page_size`: size of one page.
- `page_table`: the frame for page 0, page 1, page 2, and so on. `-1` means that page is not in memory.
- `tlb_size`: how many entries the TLB holds. When it is full, the oldest entry is replaced first (FIFO).
- `addresses`: the logical addresses to translate, one after another. The TLB keeps its entries from one address to the next.

```
{"module": "paging", "page_size": 256, "page_table": [5,2,-1,7],
 "tlb_size": 2, "addresses": [300,520,300,1000]}
```

Response:

```
{"ok": true, "module": "paging",
 "steps": [
   {"logical": 300,  "page": 1, "offset": 44,  "tlb": "miss", "valid": true,
    "frame": 2, "physical": 556,  "tlb_after": [1,-1]},
   {"logical": 520,  "page": 2, "offset": 8,   "tlb": "miss", "valid": false,
    "frame": -1, "physical": -1, "error": "page 2 is not in memory",
    "tlb_after": [1,-1]},
   {"logical": 300,  "page": 1, "offset": 44,  "tlb": "hit",  "valid": true,
    "frame": 2, "physical": 556,  "tlb_after": [1,-1]},
   {"logical": 1000, "page": 3, "offset": 232, "tlb": "miss", "valid": true,
    "frame": 7, "physical": 2024, "tlb_after": [1,3]}
 ]}
```

What each step means (the menu version calls `offset` "Position" and `physical` "Real address"):

- `tlb`: `"hit"` or `"miss"`.
- `valid`: `false` for an invalid address (page not in memory, or a page number past the end of `page_table`). Then `frame` and `physical` are `-1` and an `"error"` message explains why. This is a normal result, so the response is still `"ok": true`.
- `tlb_after`: the pages in the TLB AFTER this step (`-1` = empty slot). Only valid pages are added to the TLB.

---

## Limits

From the current core:

- Frames: 1 to 50
- Reference string: 1 to 200 numbers, each page number 0 to 1000000

Draft (to be agreed with the person who owns each file):

- Contiguous: up to 20 holes, each 1 to 100000; up to 50 operations; `size` 1 to 100000; `pid` 1 to 1000000
- Paging: `page_size` 1 to 4096; `page_table` up to 64 entries, each frame -1 or 0 to 1000; `tlb_size` 1 to 16; up to 50 addresses, each 0 to 1000000

Anything outside these limits gets an `"ok": false` response with a clear message.# PageScope JSON format (draft v2, checked against the Sprint 1 core)

## How it works

1. The server starts the C core in machine mode: `./pagescope --json`
2. The server sends it ONE request (text in the layout below).
3. The C core prints ONE response (text in the layout below) and stops.

In this mode the core prints NOTHING else: no menu, no prompts, no sample file text. If anything else is printed, the answer breaks.

## Rules for everyone

- Every request has `"module"`: `"contiguous"`, `"paging"` or `"replacement"`.
- Every response starts with `"ok"`: `true` or `false`.
- If `"ok"` is `false`, the response has an `"error"` message a student can understand, and nothing else.
- `"ok": false` is only for a wrong REQUEST (unknown algorithm, 0 frames, a missing field, a number out of range). A normal result such as "page fault", "no space" or "invalid address" is NOT an error. It is `"ok": true`.
- `-1` means "empty" or "none" everywhere.
- All numbers are whole numbers.

Error example:

```
{"ok": false, "error": "frames must be between 1 and 50"}
```

---

## 1. Page replacement

Algorithm names: `"FIFO"`, `"LRU"`, `"OPTIMAL"`, `"CLOCK"` (one algorithm per request; to compare, send several requests)

Request:

```
{"module": "replacement", "algorithm": "FIFO", "frames": 3,
 "reference": [1,2,3,4,1,2,5,1,2,3,4,5]}
```

Response (one step for every number in "reference"; three of the 12 steps are shown here):

```
{"ok": true, "module": "replacement", "algorithm": "FIFO", "frames": 3,
 "steps": [
   {"page": 1, "frames": [1,-1,-1], "result": "fault", "replaced": -1},
   {"page": 4, "frames": [4,2,3],   "result": "fault", "replaced": 1},
   {"page": 1, "frames": [5,1,2],   "result": "hit",   "replaced": -1}
 ],
 "hits": 3, "faults": 9}
```

What each step means:

- `page`: the page being asked for.
- `frames`: what is in the frames AFTER this step (`-1` = empty frame).
- `result`: `"hit"` or `"fault"`.
- `replaced`: the page that was pushed out, or `-1` if nothing was pushed out.

The totals `"hits"` and `"faults"` come after the steps.

Clock only: every step also has `"ref_bits"` (one value per frame: 0 or 1, or `-1` for an empty frame) and `"hand"` (which frame, counting from 0, the clock hand points to after this step).

---

## 2. Contiguous allocation

Algorithm names: `"FIRST_FIT"`, `"BEST_FIT"`, `"WORST_FIT"`, `"NEXT_FIT"`

Request:

- `holes`: the sizes of the free blocks memory starts with, from left to right. One big memory is just one number, like `[1000]`.
- `operations`: what to do, in order. `op` is `"alloc"` or `"free"`. `pid` is the process number (1 or more).

```
{"module": "contiguous", "algorithm": "BEST_FIT",
 "holes": [100,500,200,300,600],
 "operations": [
   {"op": "alloc", "pid": 1, "size": 212},
   {"op": "alloc", "pid": 2, "size": 417},
   {"op": "free",  "pid": 1},
   {"op": "alloc", "pid": 3, "size": 150}
 ]}
```

Response (one step for every operation; steps 1 and 4 are shown here):

```
{"ok": true, "module": "contiguous", "algorithm": "BEST_FIT",
 "steps": [
   {"op": "alloc", "pid": 1, "size": 212, "success": true, "start": 800,
    "blocks": [ {"start": 0,    "size": 100, "pid": -1},
                {"start": 100,  "size": 500, "pid": -1},
                {"start": 600,  "size": 200, "pid": -1},
                {"start": 800,  "size": 212, "pid": 1},
                {"start": 1012, "size": 88,  "pid": -1},
                {"start": 1100, "size": 600, "pid": -1} ],
    "stats": {"free_total": 1488, "hole_count": 5, "largest_hole": 600,
              "external_fragmentation": 60}},
   {"op": "alloc", "pid": 3, "size": 150, "success": true, "start": 600,
    "blocks": [ {"start": 0,    "size": 100, "pid": -1},
                {"start": 100,  "size": 417, "pid": 2},
                {"start": 517,  "size": 83,  "pid": -1},
                {"start": 600,  "size": 150, "pid": 3},
                {"start": 750,  "size": 350, "pid": -1},
                {"start": 1100, "size": 600, "pid": -1} ],
    "stats": {"free_total": 1133, "hole_count": 4, "largest_hole": 600,
              "external_fragmentation": 47}}
 ]}
```

What each step means:

- `blocks`: the whole memory from left to right AFTER this step. `"pid": -1` means a free gap. `start` is worked out by adding up the sizes before it.
- `success`: `false` if there was no gap big enough (or the pid was wrong, see below). Then `"start"` is `-1`, `"blocks"` is unchanged, and the step has a `"message"` such as `"No space for 700"`.
- `stats`: the same numbers the core prints today. `external_fragmentation` is a whole-number percent.
- A `free` step has the same fields: `size` is the size of the block that was released and `start` is where it was (both `-1` if it failed).
- A `free` step for a pid that is not in memory, or an `alloc` for a pid that is already in memory, is also `"success": false` with a `"message"`.

---

## 3. Paging and TLB

Request:

- `page_size`: size of one page.
- `page_table`: the frame for page 0, page 1, page 2, and so on. `-1` means that page is not in memory.
- `tlb_size`: how many entries the TLB holds. When it is full, the oldest entry is replaced first (FIFO).
- `addresses`: the logical addresses to translate, one after another. The TLB keeps its entries from one address to the next.

```
{"module": "paging", "page_size": 256, "page_table": [5,2,-1,7],
 "tlb_size": 2, "addresses": [300,520,300,1000]}
```

Response:

```
{"ok": true, "module": "paging",
 "steps": [
   {"logical": 300,  "page": 1, "offset": 44,  "tlb": "miss", "valid": true,
    "frame": 2, "physical": 556,  "tlb_after": [1,-1]},
   {"logical": 520,  "page": 2, "offset": 8,   "tlb": "miss", "valid": false,
    "frame": -1, "physical": -1, "error": "page 2 is not in memory",
    "tlb_after": [1,-1]},
   {"logical": 300,  "page": 1, "offset": 44,  "tlb": "hit",  "valid": true,
    "frame": 2, "physical": 556,  "tlb_after": [1,-1]},
   {"logical": 1000, "page": 3, "offset": 232, "tlb": "miss", "valid": true,
    "frame": 7, "physical": 2024, "tlb_after": [1,3]}
 ]}
```

What each step means (the menu version calls `offset` "Position" and `physical` "Real address"):

- `tlb`: `"hit"` or `"miss"`.
- `valid`: `false` for an invalid address (page not in memory, or a page number past the end of `page_table`). Then `frame` and `physical` are `-1` and an `"error"` message explains why. This is a normal result, so the response is still `"ok": true`.
- `tlb_after`: the pages in the TLB AFTER this step (`-1` = empty slot). Only valid pages are added to the TLB.

---

## Limits

From the current core:

- Frames: 1 to 50
- Reference string: 1 to 200 numbers, each page number 0 to 1000000

Draft (to be agreed with the person who owns each file):

- Contiguous: up to 20 holes, each 1 to 100000; up to 50 operations; `size` 1 to 100000; `pid` 1 to 1000000
- Paging: `page_size` 1 to 4096; `page_table` up to 64 entries, each frame -1 or 0 to 1000; `tlb_size` 1 to 16; up to 50 addresses, each 0 to 1000000

Anything outside these limits gets an `"ok": false` response with a clear message.
