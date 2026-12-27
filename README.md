# Real-Time Scheduler Lab

A C++17 educational project exploring preemptive, fixed-priority real-time scheduling and cross-checking worst-case response-time (WCRT) analysis against a discrete-time simulator.

## Features

- Rate-monotonic priority ordering (shorter periods first; stable order for ties).
- Iterative WCRT analysis with deadline checks, a bounded iteration count, and explicit analysis statuses.
- Checked integer addition, multiplication, ceiling division, and hyperperiod calculation.
- Tick-based CPU simulation, periodic releases, preemption, timeline recording, and deadline-miss detection.
- Verification report that distinguishes verified, failed, inconclusive, and error outcomes.
- 19 built-in assertion checks covering reference tasks, invalid inputs, arithmetic overflow, simulation, and bounded analysis.

## Build and run

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic scheduler.cpp -o scheduler
./scheduler
```

For an additional undefined-behavior check with GCC or Clang:

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic -fsanitize=undefined -fno-sanitize-recover=undefined scheduler.cpp -o scheduler
./scheduler
```

Do not define `NDEBUG` when running the built-in assertion checks.

## Response-time analysis

For a task with execution time C and higher-priority tasks j with periods T_j and execution times C_j, the recurrence is:

```text
R(0)   = C
R(k+1) = C + sum(ceil(R(k) / T_j) * C_j)
```

The analysis stops when the recurrence converges, exceeds the deadline, encounters an arithmetic/input error, or reaches its iteration limit. On convergence, slack is the relative deadline minus response time. On an early deadline failure or inconclusive result, the returned response-time value is an iterate, not necessarily the final WCRT.

## Reference task set

All times are in milliseconds.

| Task | Period | Execution | Deadline | WCRT | Slack |
|---|---:|---:|---:|---:|---:|
| Attitude | 10 | 1 | 10 | 1 | 9 |
| Sensor | 20 | 2 | 20 | 3 | 17 |
| Health | 100 | 5 | 100 | 8 | 92 |
| Command | 200 | 10 | 200 | 19 | 181 |
| Telemetry | 1000 | 20 | 1000 | 46 | 954 |

CPU utilization: **32%**. Hyperperiod: **1000 ms**.

```text
Attitude: R=1 slack=9
Sensor: R=3 slack=17
Health: R=8 slack=92
Command: R=19 slack=181
Telemetry: R=46 slack=954
U=32% H=1000 ms Verified=1
19 checks passed
```

## Scope and assumptions

This is a learning and verification lab, not a production or flight-certified scheduler. It models one CPU, independent synchronous periodic tasks, integer time units, constrained deadlines (0 < D <= T), and fully preemptive fixed priorities. It does not model blocking, release jitter, interrupts, context-switch overhead, shared resources, multicore execution, or hardware timing. The simulator expects valid, priority-ordered task inputs; the report entry point validates and sorts them. The default iteration cap and simulation horizon cap may produce an inconclusive outcome. Simulation is bounded to one hyperperiod and is a cross-check for this model, not a general proof of real-world timing guarantees.

## Project layout

- `scheduler.cpp` — implementation, reference example, and assertion checks.
