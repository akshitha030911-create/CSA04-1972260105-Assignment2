# Q1 – Processes and Process States (6 marks)

## Process-state diagram
```text
             admitted              dispatch
  NEW -----------------> READY -----------------> RUNNING
                           ^   <-----------------    |
                           |       preemption        |
                           |                         | I/O or event wait
                           |                         v
                           +--------------------- WAITING
                                                     |
                                                     | I/O/event complete
                                                     +----------> READY

                         RUNNING ------------------> TERMINATED
                                      exit
```

## Process Control Block (PCB)
A PCB is the operating system's record for managing a process. Typical fields:
- Process ID (PID) and parent PID
- Process state
- Program counter
- CPU registers and stack pointer
- CPU scheduling information (priority, queue links)
- Memory-management information
- Open files and I/O status
- Accounting and security information

## Build and run
```bash
gcc -std=c11 -Wall -Wextra fork_processes.c -o fork_processes
./fork_processes
ps -o pid,ppid,state,comm -p <PID>
```
The program prints parent/child PIDs. While it runs, use another terminal to inspect it with `ps` or:
```bash
cat /proc/<PID>/status
```

## Evaluation and design decision
For 2,000 simultaneous sessions, a process-per-student design creates many independent address spaces and PCBs. It can increase memory use and context-switch/TLB costs. Sessions waiting for network or disk I/O may spend much of their time blocked rather than using the CPU. A fixed worker-process pool is a practical default for CPU-heavy or isolation-sensitive work: it bounds the number of schedulable workers and memory overhead while allowing concurrency. For mostly I/O-bound sessions, an event-driven design or a bounded thread pool can also be suitable.

A thread generally shares its process's code, data, and open files, while having its own stack, registers, and thread-local state. Threads are cheaper to create and switch than full processes, but a memory error in one thread can affect the whole process. Separate processes provide stronger fault isolation at higher resource cost.

## Evidence to add
Save a screenshot showing the program output and a separate screenshot showing `ps` or `/proc` evidence. Do not use a fabricated screenshot.
