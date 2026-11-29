# Q4 – Inter-Process Communication (6 marks)

## Pipe implementation
A pipe is a byte stream. The writer closes its write end when it has no more data. When all write descriptors are closed and buffered data has been read, `read()` returns 0 (EOF). Forgetting to close the parent's write end keeps the pipe open, so the child waits indefinitely for more data.

## Message passing versus shared memory
- Pipe/message passing: data passes through a kernel-managed communication channel; the kernel buffers/copies data between processes.
- Shared memory: both processes map the same memory region, avoiding repeated transfer through a pipe buffer. It requires explicit synchronisation (for example, semaphores) to prevent races and coordinate producer/consumer access.

## Build and run
```bash
gcc -std=c11 -Wall -Wextra pipe_ipc.c -o pipe_ipc
./pipe_ipc
gcc -std=c11 -Wall -Wextra shm_ipc.c -o shm_ipc
./shm_ipc
```

The shared-memory example uses POSIX shared memory and a named semaphore. It is a simple single-producer/single-consumer demonstration. For performance evidence, extend the examples to transfer 1 MB, 10 MB and 100 MB, run multiple trials, and record average elapsed time on your own machine. Do not copy invented timing values into the report.
