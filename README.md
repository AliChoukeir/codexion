_This project has been created as part of the 42 curriculum by achoukei_

# Codexion

> Master the race for resources before the deadline masters you.

## Description

Codexion is a multithreaded simulation, written in C with POSIX threads, of a team of *coders* who share a circular set of *dongles* in order to compile their code. Each coder is a thread; each dongle is a shared resource protected by a mutex. A coder must hold **two** adjacent dongles simultaneously (one on the left, one on the right) before they can start compiling; after compiling, they release both dongles and move on to a *debug* phase, then a *refactor* phase, before trying to compile again.

The simulation revolves around three pressures the implementation must balance:

- **Burnout** — if a coder does not start a new compile within `time_to_burnout` ms of their previous compile (or the start of the simulation), they burn out and the simulation stops. A separate monitor thread must detect this within 10 ms of the actual burnout.
- **Cooldown** — once a dongle is released, it is unavailable for `dongle_cooldown` ms before any coder can take it again.
- **Fair arbitration** — when several coders are waiting on the same dongle, one of two scheduling policies decides who gets it:
  - `fifo` — First-In-First-Out on the dongle's waiting queue.
  - `edf` — Earliest Deadline First on `last_compile_start + time_to_burnout`.

The simulation terminates when either every coder has compiled at least `number_of_compiles_required` times, or any coder burns out.

The goal is to demonstrate correct concurrent programming: deadlock-free dongle acquisition, starvation-free scheduling, race-free shared state, precise burnout detection, and serialized logging — all using only the small set of POSIX functions the subject permits.

## Instructions

### Build

```sh
make            # build ./codexion
make re         # full rebuild (fclean + all)
make clean      # remove .o files
make fclean     # remove .o files and the binary
```

Compilation flags: `-Wall -Wextra -Werror -pthread`.

### Run

```sh
./codexion <number_of_coders> <time_to_burnout> <time_to_compile> \
           <time_to_debug> <time_to_refactor> \
           <number_of_compiles_required> <dongle_cooldown> <scheduler>
```

All arguments are mandatory. Invalid inputs (non-integers, negative numbers, unknown scheduler) are rejected.

| Arg | Meaning |
|---|---|
| `number_of_coders` | Number of coder threads (also the number of dongles). |
| `time_to_burnout` (ms) | Maximum allowed gap between two compiles before burnout. |
| `time_to_compile` (ms) | Duration the coder holds two dongles to compile. |
| `time_to_debug` (ms) | Duration of the debug phase (no dongles held). |
| `time_to_refactor` (ms) | Duration of the refactor phase (no dongles held). |
| `number_of_compiles_required` | Successful compiles per coder before the simulation stops successfully. |
| `dongle_cooldown` (ms) | Unavailability window after a dongle is released. |
| `scheduler` | `fifo` or `edf`. |

Example:

```sh
./codexion 5 800 100 100 100 3 100 edf
```

### Output format

Each state change prints on its own line, serialized by a log mutex so messages never interleave:

```
<timestamp_ms> <coder_id> has taken a dongle
<timestamp_ms> <coder_id> is compiling
<timestamp_ms> <coder_id> is debugging
<timestamp_ms> <coder_id> is refactoring
<timestamp_ms> <coder_id> burned out
```

## Blocking cases handled

### Deadlock prevention (Coffman's conditions)

Two adjacent coders share two dongles, so the naive scheme (each coder always grabs left first, then right) creates a circular wait — Coffman's fourth condition — and the classic dining-philosophers deadlock. We break the circular wait by **asymmetric acquisition order based on coder parity**, implemented in `take_dongles`:

```c
if (coder->id % 2)
{
    first = coder->right_dongle;
    second = coder->left_dongle;
}
else
{
    first = coder->left_dongle;
    second = coder->right_dongle;
}
```

Odd-numbered coders take right then left; even-numbered coders take left then right.

### Starvation prevention

Each dongle keeps an explicit **waiting queue** (`t_dongle.queue`). A coder may take the dongle only when they are **at the head of the queue** *and* the dongle is available and the cooldown has elapsed. This eliminates the live-lock and starvation modes that a pure trylock approach allows.

- Under `fifo`, the queue preserves arrival order — every waiting coder is eventually at the head.
- Under `edf`, the queue is kept sorted by deadline (`add_to_priority_queue` + `compare`). When ties occur, insertion order acts as a deterministic tie-breaker. A coder approaching their burnout deadline migrates toward the head of every queue they sit in.

The `at_front` check in `try_to_take` is the gate that enforces both policies:

```c
at_front = ((first->queue->coder == coder)
         && (second->queue->coder == coder));
```

### Cooldown handling

`release_dongles` stamps each dongle with `cooldown = current_time_ms() + dongle_cooldown`. `try_to_take` only succeeds when `now >= first->cooldown && now >= second->cooldown`. The cooldown is checked **inside both `dongle_lock`s**, so no coder can observe a stale cooldown value.

### Precise burnout detection (≤ 10 ms)

A dedicated **monitor thread** (`monitor_routine`) runs `check_burnout` in a tight loop separated by `precise_sleep(5, sim)`. `check_burnout` reads each coder's `last_compile_time` through `get_last_compile`, which takes that coder's `compile_lock`, so the read is always consistent. As soon as the monitor sees `now - last_compile_time >= time_to_burnout`, it logs the event and calls `set_stop`. The 5 ms polling cadence plus the 1 ms granularity of `precise_sleep` keeps detection well within the required 10 ms.

### Log serialization

All log lines pass through `log_state` (or the equivalent monitor printf path), which takes `sim->log_lock` before printing. No two log lines can ever interleave on a single line. The same path also re-checks `sim_stopped` before printing, so once `set_stop` runs, no further coder-state messages leak after a terminal event ("burned out", "All coders completed their compilation!").

### Stop propagation

`sim->stop` is the single source of truth for "should we stop now?". It is read through `sim_stopped()` and written through `set_stop()`, both of which take `sim->sim_lock`. Every long-running waiter (coder threads in `precise_sleep`, the monitor between checks, the spin in `try_to_take`) re-checks `sim_stopped()` at 1 ms granularity, so once any thread sets the stop flag, all other threads exit cleanly within a few milliseconds.

## Thread synchronization mechanisms

### Primitives used

- `pthread_mutex_t`
  - `sim->sim_lock` — protects `sim->stop`.
  - `sim->log_lock` — serializes all writes to stdout.
  - `dongle->dongle_lock` (one per dongle) — protects `is_available`, `cooldown`, `queue`, `last_release_time`.
  - `coder->compile_lock` (one per coder) — protects `compiles_done`, `last_compile_time`, `deadline`.
- `pthread_cond_t`
  - `sim->stop_cond` — used by `precise_sleep` as the wait variable for `pthread_cond_timedwait`. The cond is used purely as a timed-wait primitive (no `pthread_cond_broadcast`/`signal` is issued), so the wait is interrupted only by its own timeout; stop propagation goes through the polled `sim_stopped()` check between chunks.
- `pthread_create` / `pthread_join` — used to spawn N coder threads + 1 monitor thread in `start_sim` and to join them in `wait_simulation`.

No semaphores, no `pthread_barrier_t`, no atomics, no global variables.

### Resource → lock map

| Shared resource | Protected by |
|---|---|
| `sim->stop` | `sim->sim_lock` |
| Stdout | `sim->log_lock` |
| `dongle->is_available`, `dongle->cooldown`, `dongle->queue`, `dongle->last_release_time` | the dongle's `dongle_lock` |
| `coder->compiles_done`, `coder->last_compile_time`, `coder->deadline` | the coder's `compile_lock` |

Every shared field is read and written under the **same** lock everywhere. The one place this was historically violated — `coder->deadline` was written under `compile_lock` but read under `dongle_lock` in EDF insertion — was the data race fixed in [CHANGES.md](CHANGES.md): the deadline is now snapshotted into the `t_list` queue node at insertion time (under `compile_lock` via `get_deadline`), and the live coder field is no longer accessed from the queue path.

### Lock ordering

To avoid lock-order inversions, the codebase obeys two rules:

1. When a coder holds two `dongle_lock`s at once (only ever in `try_to_take` / `start_compiling`), the order is fixed by coder parity (see *Deadlock prevention* above).
2. When `log_lock` and `sim_lock` are both acquired, it is always **`log_lock` → `sim_lock`** (never the other way). `set_stop` is always called *after* releasing `log_lock`, so the nested order never reverses.

### How race conditions are prevented

- **Dongle state** (availability, cooldown, queue position) — the entire decision in `try_to_take` (read availability, read cooldown, check queue head, set unavailable, dequeue) happens under both `dongle_lock`s held simultaneously, so the check-and-take is atomic from any other coder's point of view.
- **Compile counters** — every read/write of `coder->compiles_done` and `coder->last_compile_time` is bracketed by that coder's `compile_lock`. The monitor's `check_burnout` and `check_nb_compile` both go through these accessors.
- **Deadline values** in the EDF priority queue — taken as a snapshot under `compile_lock` at insertion time and stored in the `t_list` node, so `compare()` never touches a value that another thread might be updating.
- **Stop flag** — `sim->stop` is read/written exclusively under `sim_lock`, ensuring all threads see a single, well-defined transition from running to stopped.
- **Log output** — `log_lock` serializes every printf. `log_state` also re-checks `sim_stopped()` while holding `log_lock`, so no state messages slip out after the terminal event.

### Coder ↔ monitor communication

Thread-safe communication between the coder threads and the monitor flows entirely through shared fields and their dedicated locks:

- **Coder → monitor (progress)**: a coder writes `last_compile_time`/`deadline` under `compile_lock` (in `set_last_compile`). The monitor reads them under the same lock (in `get_last_compile`/`get_deadline`). The monitor uses these to decide burnout and to terminate the simulation.
- **Coder → monitor (compile count)**: a coder bumps `compiles_done` under `compile_lock` in `compile()`. The monitor's `check_nb_compile` reads it under the same lock and stops the simulation once every coder has met the quota.
- **Monitor → coders (stop signal)**: when the monitor decides to stop, it calls `set_stop`, which sets `sim->stop` under `sim_lock`. Every coder calls `sim_stopped()` on every loop iteration of `precise_sleep` and at the head of `try_to_take`, so the stop is observed within 1 ms.

### A note on `precise_sleep`

`precise_sleep` is the project's sleep primitive. It loops short (1 ms) calls to `pthread_cond_timedwait(&sim->stop_cond, &sim->sim_lock, &ts)`, checking `sim_stopped()` between chunks. This gives 1 ms wake-up granularity for stop propagation (well inside the 10 ms burnout requirement) while using only the subject-allowed `pthread_cond_timedwait`. It does not require a matching `broadcast`/`signal`; the timed wait simply expires and the loop iterates.

## Resources

### References used

- *Operating System Concepts*, Silberschatz, Galvin, Gagne — chapters on synchronization, deadlock, and the dining-philosophers problem.
- POSIX threads manual pages: `pthread_create(3)`, `pthread_mutex_lock(3)`, `pthread_cond_timedwait(3)`, `pthread_join(3)`, `gettimeofday(2)`.
- Edsger W. Dijkstra, *Hierarchical Ordering of Sequential Processes* (1971) — original dining-philosophers formulation and the lock-ordering deadlock-avoidance argument adapted here.
- *Valgrind/Helgrind* documentation — guidance on interpreting "associated lock is not held" warnings and the known interaction between Helgrind 3.18 and glibc 2.34's inlined cond fast path.
- *The Linux Programming Interface*, Michael Kerrisk — for the pthread cond timed-wait semantics and the `CLOCK_REALTIME` / `gettimeofday`-based absolute-deadline pattern used in `precise_sleep`.

### AI usage

AI assistance (Claude) was used for two tasks: auditing Helgrind output to localize data races and diagnosing a Helgrind false positive in the pthread_cond_broadcast path. AI was not used to write any core logic — the scheduler, queue, dongle acquisition, monitor, and argument validation were all implemented by hand.