# Minix 2.0 `SUBTREE_WIDTH` System Call

Implementation of a custom `SUBTREE_WIDTH` (`78`) system call in Minix 2.0 that computes the maximum breadth (width) of a process hierarchy tree rooted at a given `PID`.

## Design & Algorithm Rationale

In Minix 2.0, process relationships are maintained inside the Memory Manager's `mproc` table via parent slot indices (`mp_parent`), rather than explicit child pointers. Because `mproc` is a flat array of `NR_PROCS` slots without adjacency lists, finding the widest generation of descendants requires a level-by-level traversal:

* **Level-Order BFS on `mproc`:** Starting from the slot matching `start_pid`, the syscall performs a Breadth-First Search using a fixed-size queue (`queue[NR_PROCS]`) bounded by level markers (`begin` and `level_end`).
* **Level Width Tracking:** During each iteration, all active slots (`IN_USE`) whose `mp_parent` falls within the previous generation's queue slice `[begin, level_end)` are appended to the queue, updating `max_len` whenever `end - level_end` exceeds the current maximum.
* **Cycle & Boundary Guards:** Explicitly skips self-parenting entries (`i != parent_idx`, such as `MM`) and caps queue growth at `NR_PROCS` to prevent infinite loops in corrupted parent-child graphs.
* **Error Handling:** Returns `EINVAL` for non-positive PIDs (`start_pid <= 0`) and `ESRCH` if no active process matches `start_pid`.

## Modified Components

### System Call Interface & Dispatch Tables
* **`include/minix/callnr.h`**: Defined `#define SUBTREE_WIDTH 78` and incremented `NCALLS` to `79`.
* **`mm/table.c`**: Registered `do_subtree_width` at index `78` in the Memory Manager's `call_vec` dispatch table.
* **`fs/table.c`**: Added a `no_sys` placeholder at index `78` in the File System's `call_vec` so both servers satisfy the `sizeof(call_vec) == NCALLS * sizeof(call_vec[0])` compile-time assertion.

### Memory Manager (`mm/`)
* **`proto.h`**: Added the `_PROTOTYPE( int do_subtree_width, (void) );` declaration.
* **`main.c`**: Implemented `do_subtree_width()` and the helper `is_parent_in_subqueue()` to resolve `mm_in.m1_i1` (`start_pid`) into a `root_idx` slot and compute the maximum subtree width across all generations.

### Verification (`case0.c`, `case1.c`, `case2.c`)
Added three process-spawning test topologies (each holding processes alive for 30s with `sleep(30)` so `SUBTREE_WIDTH` can inspect the live tree):
* **`case0.c`**: Linear chain (`1 -> 1 -> 1 -> 1`, expected max width: `1`).
* **`case1.c`**: Asymmetric multi-generation tree (`1 -> 1 -> 5 -> 2`, expected max width: `5`).
* **`case2.c`**: Complete binary tree of depth 3 (`1 -> 2 -> 4 -> 8`, expected max width: `8`).