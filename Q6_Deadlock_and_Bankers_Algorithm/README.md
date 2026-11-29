# Q6 – Deadlock Handling and the Banker's Algorithm (13 marks)

## Four necessary conditions for deadlock
1. Mutual exclusion: at least one resource is non-shareable.
2. Hold and wait: a process holds resources while requesting more.
3. No preemption: resources cannot be forcibly taken away.
4. Circular wait: a circular chain exists in which each process waits for a resource held by the next.

A resource-allocation graph uses process nodes and resource nodes. A request edge is process → resource; an assignment edge is resource → process. A cycle is necessary for deadlock in the single-instance resource case; with multiple instances, a cycle alone is not sufficient.

## Banker's algorithm
`Need = Max − Allocation`. The safety algorithm repeatedly finds an unfinished process whose Need is no greater than Work, then assumes it finishes and releases its Allocation to Work. If all processes can finish, the state is safe and the selected order is a safe sequence.

## Build and run
```bash
gcc -std=c11 -Wall -Wextra bankers.c -o bankers
./bankers
```

Expected result for the supplied state:
```text
initial state safe: P1 P3 P4 P0 P2
P1 request: granted, safe sequence P1 P3 P4 P0 P2
P4 request: must wait (not available)
P0 request: denied (unsafe)
```

## Why P0's request is unsafe
After P0 requests (0,2,0), the tentative allocation leaves Available = (3,1,2). P0's remaining Need becomes (7,1,3), which still exceeds Work in the third resource. The other unfinished processes also cannot all be satisfied in a way that completes every process; the safety check therefore fails and the request is rolled back.

## Complexity prediction
For n processes and m resource types, the standard safety check may examine up to n processes for each of n completion rounds, comparing up to m resource types each time: O(m × n²). The request check includes this safety test after tentative allocation. Measure on your machine for 10, 100 and 1,000 processes and record compiler, machine and elapsed time.

## Strategy comparison and recommendation
- Prevention: structurally deny at least one necessary condition; may reduce resource utilisation or flexibility.
- Avoidance: grant requests only when the resulting state is safe; Banker’s algorithm needs declared maximum demands.
- Detection and recovery: allow allocation, periodically detect cycles/unsafe wait patterns, then recover by preemption or aborting jobs; recovery can waste completed work.
- Ignore (ostrich approach): acceptable only when deadlocks are sufficiently rare and recovery cost is low.

For a research cluster with valuable long-running jobs and known resource maxima, avoidance is attractive for critical resource pools. If maximum demands are not knowable, combine admission control, timeouts and detection/recovery. The final decision should account for the cost of checking safety on every request.
