# Q5 – Synchronisation: Critical Sections, Semaphores and Monitors (11 marks)

## Critical-section requirements
1. Mutual exclusion: at most one process/thread enters the critical section for a shared resource at a time.
2. Progress: if no one is in the critical section, choosing the next entrant cannot be postponed indefinitely.
3. Bounded waiting: a requester has a bound on how many times others may enter before it gets a turn.

## Peterson's solution
For two processes, Peterson's algorithm uses `flag[2]` to show interest and `turn` to break ties. Under the sequentially consistent memory model, it provides mutual exclusion, progress and bounded waiting. Plain unsynchronised reads/writes may be reordered or cached by modern compilers/CPUs; use appropriate atomic operations and memory ordering for a correct modern implementation.

## Semaphores
A binary semaphore can protect a single critical section. A counting semaphore represents multiple identical available resources. `wait` decrements or blocks when unavailable; `post` increments and may wake a waiter.

## Classic problems
- Bounded buffer: `empty` counts free slots, `full` counts occupied slots, and a mutex protects buffer indices/data.
- Readers–writers: a reader count and locks coordinate concurrent readers with exclusive writers; fairness policy is needed to prevent starvation.
- Dining philosophers: resource ordering or a waiter/arbitrator can prevent circular wait and deadlock.
- Monitors: encapsulate shared state and operations; condition variables let threads wait for predicates and be signalled when state changes.

## Build and run
```bash
gcc -std=c11 -Wall -Wextra -pthread producer_consumer.c -o producer_consumer
./producer_consumer
```

The program starts one producer and one consumer and verifies the expected sum (1+...+20 = 210). For the requested 1/4 producer-consumer test, extend the worker counts and distribute unique item IDs among producers; preserve the total item count. Repeat the run 100 times and record the observed result. Throughput comparison of global/train/coach locks requires a separate workload benchmark on your machine.

## Locking decision
A single global lock is simple but serialises unrelated bookings. A per-train lock permits independent trains to be booked concurrently and is a reasonable starting point. Per-coach locks can increase parallelism further, but require careful handling when a booking spans coaches or updates train-wide inventory. Choose the finest lock granularity that preserves invariants without introducing complicated multi-lock deadlocks.
