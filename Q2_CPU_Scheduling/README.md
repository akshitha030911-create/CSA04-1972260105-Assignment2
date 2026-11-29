# Q2 – CPU Scheduling (8 marks)

## Given jobs
| Process | Arrival time | Burst time |
|---|---:|---:|
| P1 | 0 | 8 |
| P2 | 1 | 4 |
| P3 | 2 | 9 |
| P4 | 3 | 5 |

The supplied question asks for FCFS, SJF, SRTF, Priority and Round Robin. No priority values are included in the supplied text, so priority results cannot be uniquely calculated. The program below asks for priorities; a smaller number means a higher priority.

## Metric definitions
- Completion time (CT): time when the process finishes.
- Turnaround time (TAT) = CT − arrival time.
- Waiting time (WT) = TAT − burst time.
- Response time (RT) = first start time − arrival time.

## Compile and run
```bash
gcc -std=c11 -Wall -Wextra scheduling.c -o scheduling
./scheduling
```
Enter four priorities when prompted. Run Round Robin for quantum 1, 3, 5 and 20 when prompted.

## Evaluation
- FCFS is simple but a long job can delay short jobs (convoy effect).
- SJF gives low average waiting time when burst lengths are known, but long jobs may starve.
- SRTF preempts the running job when a shorter remaining job arrives; it can improve short-job response but increases preemption overhead and can starve long jobs.
- Priority scheduling can starve low-priority jobs. Ageing gradually raises the priority of jobs that wait too long.
- Round Robin gives each ready process a time slice. A very small quantum increases context switches; a very large quantum approaches FCFS.
- A multilevel feedback queue can begin new jobs with a short quantum and promote/demote jobs based on observed CPU use. It balances responsiveness and throughput, but requires careful tuning to avoid starvation.

## Design recommendation
For a mixed video-encoding service, use a multilevel feedback queue or separate latency-sensitive short-job and throughput-oriented long-job queues. The short-job queue improves thumbnail responsiveness; long jobs still receive CPU time through lower queues and ageing. Support the recommendation with your measured results on your machine.
