# Minix 2.0 3-Class Priority Scheduler

Implementation of a priority-based process scheduler in Minix 2.0 supporting three distinct scheduling classes (`Compute`, `Interactive`, and `I/O`) alongside a custom `SET_PRIORITY` system call.

## Scheduling Architecture & Design Rationale

Standard Minix 2.0 treats all user-space processes equally in a single Round-Robin queue (`USER_Q`). This modification splits user workloads into three priority classes (`0` = lowest, `2` = highest) to prevent CPU-bound batch jobs from degrading system responsiveness while ensuring I/O-bound tasks run immediately upon waking up:

| Class | Constant | Priority | Policy | Rationale |
| :--- | :--- | :--- | :--- | :--- |
| **0** | `CLASS_COMPUTE` | Lowest | **FIFO** (non-preemptive) | Eliminates context-switching overhead for long CPU-bound tasks; yields only when blocked or preempted by a higher-priority class (`1` or `2`). |
| **1** | `CLASS_INTERACTIVE` | Medium (Default) | **Round-Robin** (time-sliced) | Default class for shells and user apps; ensures fair CPU sharing and responsive UI/terminal interaction via timer quantum preemption. |
| **2** | `CLASS_IO` | Highest | **FIFO** (non-preemptive) | I/O-bound processes run in short bursts before blocking on I/O; giving them top priority minimizes I/O latency without starving lower classes (provided they block frequently). |

## Modified Components

### Kernel (`kernel/`)
* **`proc.h`**: Added `int class` to `struct proc` and defined `CLASS_COMPUTE` (`0`), `CLASS_INTERACTIVE` (`1`), and `CLASS_IO` (`2`).
* **`main.c`**: Initialized all process table entries to `CLASS_INTERACTIVE` at boot so existing system daemons and user shells default to Round-Robin.
* **`proc.c`**:
  * `insert_user_q()`: Replaced tail-only insertion with priority-ordered insertion (`class` descending, FIFO within the same class).
  * `sched()`: Restricted timer-based Round-Robin rotation exclusively to `CLASS_INTERACTIVE`, allowing `CLASS_COMPUTE` and `CLASS_IO` processes to run uninterrupted within their priority tier.
* **`system.c`**:
  * `do_set_priority()`: Updates `rp->class` in `O(1)` via `proc_addr()`; if the target process is currently ready/running (`p_flags == 0`), detaches it from `USER_Q`, re-inserts it in priority order, and invokes `pick_proc()` for immediate preemption if needed.
  * `do_fork()`: Propagates `rpp->class` from parent to child (`rpc->class = rpp->class`).
* **`dmp.c`**: Added a `cls` column to the `F1` process table dump for live inspection of process classes.

### Memory Manager (`mm/`)
* **`main.c`**: Implemented the `do_set_priority()` syscall handler (`SET_PRIORITY`). Validates target `PID > 0` and `class` range `[0, 2]`, rejects requests targeting system servers (`MM`/`FS`), maps PID to kernel slot index, and forwards the request to `SYSTASK` via `_taskcall()`.

### Verification (`test.c`)
* Added a standalone benchmark utility (`./test <class> <workload_type>`) capable of setting its own class via `SET_PRIORITY` and simulating CPU-bound (`0`), interactive (`1`), and I/O-bound (`2`) workloads with start/end timestamps to verify FIFO ordering, Round-Robin interleaving, I/O preemption, and CPU starvation when a compute task is misclassified as `CLASS_IO`.