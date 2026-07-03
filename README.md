# Codexion — Real-Time Multithreaded Scheduler

Codexion is a C simulation of concurrent threads competing for a limited pool of
shared resources under a real-time scheduling policy. It is a themed take on the
classic **dining philosophers** problem: N *coders* (threads) must each acquire two
shared *dongles* (locks) to compile, without ever deadlocking, starving, or missing a
deadline ("burning out").

Its main features:

- two selectable arbitration policies when several threads contend for the same lock —
  **FIFO** (First In, First Out) and **EDF** (Earliest Deadline First);
- a per-resource **cooldown** enforced with precise timing;
- a dedicated **monitor thread** that detects a missed deadline within a 10 ms tolerance.

Written in C on top of the POSIX threads library (`pthread`), it was built as part of
the 42 curriculum.

## Build

| Command             | Effect                                     |
| ------------------- | ------------------------------------------ |
| `make` / `make all` | Compile and produce the `codexion` binary  |
| `make clean`        | Remove object files                        |
| `make fclean`       | Remove object files and the binary         |
| `make re`           | `fclean` then rebuild                      |

Built with `-Wall -Wextra -Werror -pthread`.

## Run

```
./codexion <coders> <time_to_burnout> <time_to_compile> <time_to_debug> \
           <time_to_refactor> <compiles_required> <dongle_cooldown> <scheduler>
```

All durations are in milliseconds. `scheduler` is `fifo` or `edf`.

```
./codexion 5 800 200 200 200 5 10 edf
```

Each coder repeatedly acquires two dongles, compiles, releases them, then debugs and
refactors. The run ends when every coder reaches `compiles_required`, or stops
immediately if a coder burns out (exceeds `time_to_burnout` without compiling).
Output is one event per line: `<timestamp_ms> <coder_id> <status>`.

## Scheduling policies

When several coders wait on the same dongle, the policy decides who is served next:

- **FIFO (First In, First Out)** — granted in arrival order.
- **EDF (Earliest Deadline First)** — granted to the coder with the nearest burnout
  deadline, computed as `last_compile + time_to_burnout`, so the thread closest to
  missing its deadline gets priority.

## Concurrency design

- **Deadlock avoidance** — even- and odd-numbered coders acquire their two dongles in
  opposite order, breaking the circular-wait condition. The single-coder case is handled
  separately, since one coder can never obtain a second dongle.
- **Starvation avoidance** — the FIFO/EDF queue on each dongle guarantees that a waiting
  coder is eventually served.
- **Cooldown** — a dongle stays unavailable for `dongle_cooldown` ms after release; a
  coder acquiring it early sleeps for the exact remaining time.
- **Deadline monitoring** — a separate monitor thread polls each coder's last compile
  time and reports a burnout within a 10 ms tolerance.
- **Ordered logging** — a dedicated print mutex serializes output so lines from different
  threads never interleave.

Synchronization relies on POSIX mutexes and condition variables. Waiting coders sleep on
`pthread_cond_wait` instead of busy-polling; releasing a dongle broadcasts on the condition
variable so the next coder can be woken. Shared state (the stop flag, per-coder timestamps
and compile counts) is accessed only through mutex-guarded accessors, to avoid torn reads
between the worker threads and the monitor.

## Structure

```
src/
├── main.c                         entry point, thread lifecycle, monitor thread
├── coder_routine.c                coder lifecycle: take/return dongles, compile
├── arguments_check_and_parsing.c  CLI validation and parsing
├── init_data.c                    shared state + global mutexes
├── init_coder_dongle.c            coder and dongle setup
├── mutex_func.c                   thread-safe accessors + serialized printing
├── utils_and_free.c               timing, EDF queue ordering, cleanup
└── codexion.h                     types and prototypes
```

## References

POSIX threads documentation (IBM, `man` pages) and general material on concurrency and
the dining philosophers problem.
