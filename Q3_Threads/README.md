# Q3 – Threads (6 marks)

## Shared and private resources
Threads in one process share the address space (code, global data, heap and open file descriptors). Each thread has its own program counter, register set, stack and thread-local storage.

## Thread models
- User-level threads: managed by a user-space library; switching can be fast, but a blocking system call may block the whole process in a many-to-one implementation.
- Kernel-level threads: scheduled by the operating system and can run in parallel on multiple cores, with greater kernel-management overhead.
- Many-to-one: many user threads map to one kernel thread.
- One-to-one: each user thread maps to a kernel thread.
- Many-to-many: many user threads are multiplexed over a set of kernel threads.

## Build and run
```bash
gcc -std=c11 -Wall -Wextra -pthread camera_threads.c -o camera_threads
./camera_threads
```
The program compares sequential processing with one thread per simulated camera and worker pools of 4, 8 and 16 threads. It reports elapsed wall-clock time and speed-up. Results depend on hardware and system load.

## Why speed-up stops
The workload may become limited by the number of CPU cores, memory bandwidth, scheduling overhead, lock contention or the serial portion of the program. Creating more threads than useful hardware parallelism can reduce performance.

## Processes versus threads
Separate processes have independent address spaces and stronger fault isolation, but process creation, context switching and data exchange are generally more expensive. Threads share memory and can combine results through shared variables protected by synchronisation. Processes need IPC to combine results.
