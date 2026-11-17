*This project has been created as part of the 42 curriculum by nkerstin.*

# Codexion

Coders with threads and mutexes (C)

## Description

Codexion is a concurrency simulation written in C with POSIX threads. A number
of coders sit in a circle around a shared Quantum Compiler. Between every pair
of neighbouring coders lies one USB dongle, so there are exactly as many
dongles as coders (with a single coder there is only one dongle).

Every coder is a thread that loops through three phases:

1. **compile**: requires both the left and the right dongle at the same time,
2. **debug**,
3. **refactor**, after which the coder immediately tries to compile again.

A coder **burns out** if it does not *start* compiling within
`time_to_burnout` ms of its previous compile start (or of the simulation
start). The simulation ends when a coder burns out, or when every coder has
compiled at least `number_of_compiles_required` times.

The goal is to share the dongles without deadlocks, with fair arbitration
(`fifo` or `edf`), with a dongle cooldown, with precise burnout detection and
with logs that never interleave.

### Overview of the implementation

| File | Responsibility |
|------|----------------|
| `main.c` | parse, init, start, join, free |
| `parser.c` | strict argument validation (no negatives, no non-integers, no overflow) |
| `simulation.c` | `init_sim`, `start_sim`, `join_sim`, `free_sim` |
| `coder.c`, `coder_utils.c` | coder thread cycle, coder init and cleanup |
| `dongle.c`, `dongle_utils.c` | requesting, taking and releasing dongles, mutex pair locking |
| `heap.c`, `heap_utils.c` | the priority queue (binary min-heap) used for `fifo` and `edf` |
| `monitor.c` | monitor thread: burnout and completion detection |
| `logger.c` | serialized logging and the shared `stopped` flag |
| `time.c` | `gettimeofday` based clock and an interruptible `sleep_ms` |

## Instructions

### Compilation

```sh
make        # builds ./codexion with cc -Wall -Wextra -Werror -pthread
make clean  # removes obj/
make fclean # removes obj/ and the binary
make re     # fclean + all
```

### Usage

```sh
./codexion number_of_coders time_to_burnout time_to_compile time_to_debug \
           time_to_refactor number_of_compiles_required dongle_cooldown scheduler
```

| Argument | Meaning |
|----------|---------|
| `number_of_coders` | number of coders, also the number of dongles (>= 1) |
| `time_to_burnout` | ms a coder may go without starting a compile before it burns out (>= 1) |
| `time_to_compile` | ms a coder holds two dongles while compiling (>= 1) |
| `time_to_debug` | ms spent debugging (>= 1) |
| `time_to_refactor` | ms spent refactoring (>= 1) |
| `number_of_compiles_required` | the simulation stops once every coder compiled at least this often (>= 1) |
| `dongle_cooldown` | ms a released dongle stays unavailable (>= 0) |
| `scheduler` | `fifo` or `edf`, exactly |

All eight arguments are mandatory. Invalid input (wrong count, negative or
non-numeric values, values above `INT_MAX`, zero where a positive value is
required, unknown scheduler) prints an error to `stderr` and exits with status
`1` without printing anything on `stdout`.

### Example

```
$ ./codexion 2 800 200 100 100 2 0 fifo
0 1 has taken a dongle
0 1 has taken a dongle
0 1 is compiling
200 1 is debugging
200 2 has taken a dongle
200 2 has taken a dongle
200 2 is compiling
300 1 is refactoring
400 2 is debugging
400 1 has taken a dongle
...
```

```
$ ./codexion 1 400 200 100 100 2 0 fifo
0 1 has taken a dongle
400 1 burned out
```

A single coder can never get a second dongle, so it burns out after
`time_to_burnout` ms.

Log lines have the form `timestamp_in_ms X <state>`, with the states
`has taken a dongle`, `is compiling`, `is debugging`, `is refactoring` and
`burned out`.

## Blocking cases handled

### Deadlock prevention (Coffman's conditions)

A deadlock needs all four Coffman conditions. This implementation breaks two of
them:

- **Hold and wait is broken.** A coder never holds one dongle while waiting for
  the other. It locks the mutexes of *both* of its dongles, checks that both are
  available to it, and either takes both at once or takes none and unlocks.
- **Circular wait is broken.** Every request carries a key and requests are
  totally ordered by `(key, coder_id)`. A coder may only take its dongles when
  it is at the head of *both* dongle queues. The request with the smallest key
  among all pending requests is always at the head of both of its queues, so it
  can never be blocked by another waiting coder, only by a dongle that is
  currently in use or cooling down. Such a dongle is released after at most
  `time_to_compile`, so the system always makes progress. A cycle "A waits for
  B waits for C waits for A" would require `A < C < B < A`, which a total order
  rules out.

Mutual exclusion is inherent to the problem, and no preemption is used (a
compiling coder keeps its dongles until it is done).

There is also no *lock-order* deadlock between the mutexes themselves:
`lock_pair` always locks the two dongle mutexes in address order, no matter
whether a dongle is a coder's left or right one. This matters for the
wrap-around neighbour (coder `N` and coder `1`).

### Starvation prevention and fair arbitration

Each dongle owns a binary min-heap of pending requests. A coder enqueues one
request in each of its two dongle heaps (atomically, under both mutexes) before
it starts waiting:

- **`fifo`**: the key is a ticket from a global counter (protected by
  `ticket_mutex`), so requests are served strictly in arrival order. Nobody can
  be overtaken forever.
- **`edf`**: the key is the deadline `last_compile_start + time_to_burnout`. The
  coder closest to burnout wins. Ties are broken by coder id, so the order is
  always total and deterministic.

A request stays in the heap until the coder actually gets both dongles, so a
late arrival can never jump the queue.

### Dongle cooldown

`release_dongle` sets `available_at = now + dongle_cooldown` on both dongles
under their mutexes. A dongle only counts as available when it is not in use
*and* `now >= available_at`. A cooldown of `0` is valid.

### Precise burnout detection

A dedicated monitor thread wakes up every 1 ms. For every coder it reads
`last_compile_start` (under the coder's mutex) and declares a burnout as soon as
`now - last_compile_start >= time_to_burnout`. `last_compile_start` starts at the
simulation start time, so a coder that never gets to compile burns out too. The
detection delay is therefore about 1 ms, well below the required 10 ms. The
monitor also detects the "everyone compiled enough" condition and stops the
simulation.

### Log serialization and clean shutdown

All output goes through `log_state` / `log_burnout_msg`, which hold `log_mutex`
while calling `printf`, so two messages can never interleave on one line. The
`stopped` flag is guarded by the same mutex and is checked *inside* the critical
section before printing. The burnout message sets `stopped` in the same critical
section, so **no line is ever printed after `burned out`**.

Sleeping coders do not sleep in one big `usleep`. `sleep_ms` sleeps in slices of
at most 0.5 ms and re-checks `stopped`, so every thread reacts to the end of the
simulation almost immediately and can be joined and freed cleanly.

### Single coder

With one coder there is only one dongle. The coder takes it, logs it, and then
waits until the monitor reports the burnout.

### Resource cleanup

Every mutex is destroyed, every heap and array is freed, and threads are joined
on every path, including failures of `malloc`, `pthread_mutex_init` and
`pthread_create` during startup. The project is checked with Valgrind
(memcheck and helgrind) in CI and with ThreadSanitizer / AddressSanitizer.

## Thread synchronization mechanisms

Only `pthread_mutex_t` is used. No `pthread_cond_t` is used: waiting is done by
short polling (`usleep`) outside of all critical sections.

| Mutex | Protects | Used by |
|-------|----------|---------|
| `dongle.mutex` (one per dongle) | `in_use`, `available_at` and the request heap of that dongle | coder threads |
| `coder.mutex` (one per coder) | `last_compile_start`, `compiles_done` | the coder and the monitor |
| `log_mutex` | `stdout` and the `stopped` flag | every thread |
| `ticket_mutex` | the FIFO ticket counter | coder threads |

### How a coder takes its dongles

```
push_request:   build request (ticket for fifo, deadline for edf)
                lock_pair; push into left heap and right heap; unlock_pair
loop:           lock_pair
                if at head of both heaps and both free and both cooled down:
                    pop both heaps, mark both in_use, unlock_pair, log, return
                unlock_pair
                usleep(300us); stop if the simulation has stopped
```

Checking "I am at the head of both heaps and both dongles are free" and taking
them happens in **one** critical section with both mutexes held. That is what
prevents two coders from ever holding the same dongle (no duplicated dongles).
Releasing a dongle (clearing `in_use`, setting `available_at`) is also done
under that dongle's mutex.

### Race conditions and how they are prevented

- **Coder vs. monitor.** The coder writes `last_compile_start` and
  `compiles_done` under `coder.mutex`; the monitor reads them under the same
  mutex. The monitor therefore never sees a torn or stale-in-progress value.
- **Stop flag.** Every read and write of `stopped` happens under `log_mutex`.
  `is_stopped` locks, reads and unlocks; `log_burnout_msg` sets it while
  printing. A coder cannot print a state line after the burnout line, because it
  re-checks the flag under the lock it prints with.
- **Heap access.** A heap is only touched while its dongle's mutex is held. Each
  heap has capacity 2, which is exactly enough: only the two neighbours that
  share a dongle ever request it, once each.
- **Own data.** `sim->params`, `start_time` and the coder-to-dongle wiring are
  written once before any thread starts and are read-only afterwards.
- **Communication coder -> monitor** is done only through the mutex-protected
  fields above; **monitor -> coders** only through the `stopped` flag.

## Known limitations

Because a coder only proceeds when it is at the head of both of its dongle
queues, a coder that is still waiting for its second dongle also blocks later
requests on its first dongle. With many coders starting at the same time this
can reduce parallelism: for example `./codexion 5 800 200 200 200 5 0 fifo`
compiles the coders one after another, and coder 1 burns out at 800 ms. Roughly,
all coders survive when `number_of_coders * (time_to_compile + dongle_cooldown)`
is smaller than `time_to_burnout`. This is the price of strictly following the
scheduler per dongle, and it is what keeps the solution deadlock-free.

## Resources

- `man pthread_create`, `man pthread_join`, `man pthread_mutex_lock`,
  `man pthread_mutex_init`, `man gettimeofday`, `man usleep`
- R. Arpaci-Dusseau, A. Arpaci-Dusseau: *Operating Systems: Three Easy Pieces*,
  chapters on concurrency (locks, deadlock):
  <https://pages.cs.wisc.edu/~remzi/OSTEP/>
- Dining philosophers problem:
  <https://en.wikipedia.org/wiki/Dining_philosophers_problem>
- Deadlock and the Coffman conditions:
  <https://en.wikipedia.org/wiki/Deadlock_(computer_science)>
- Earliest deadline first scheduling:
  <https://en.wikipedia.org/wiki/Earliest_deadline_first_scheduling>
- Binary heap: <https://en.wikipedia.org/wiki/Binary_heap>
- Valgrind Helgrind manual: <https://valgrind.org/docs/manual/hg-manual.html>

### Use of AI

AI (Claude Code) was used in the final stage of the project to review the code
(running sanitizers and a set of test configurations, looking for scheduling
weaknesses) and to draft this README from the source code. All statements in
this README were checked against the code.