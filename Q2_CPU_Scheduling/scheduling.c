#include <stdio.h>
#include <limits.h>

#define N 4
typedef struct {
    const char *name;
    int arrival, burst, priority;
    int remaining, first_start, completion;
} Process;

static void reset(Process p[]) {
    for (int i = 0; i < N; ++i) {
        p[i].remaining = p[i].burst;
        p[i].first_start = -1;
        p[i].completion = 0;
    }
}
static void report(Process p[]) {
    double sw = 0, st = 0, sr = 0;
    puts("\nProcess  CT  TAT  WT  RT");
    for (int i = 0; i < N; ++i) {
        int tat = p[i].completion - p[i].arrival;
        int wt = tat - p[i].burst;
        int rt = p[i].first_start - p[i].arrival;
        printf("%-7s %3d %4d %3d %3d\n", p[i].name, p[i].completion, tat, wt, rt);
        sw += wt; st += tat; sr += rt;
    }
    printf("Average TAT=%.2f WT=%.2f RT=%.2f\n", st/N, sw/N, sr/N);
}
static void fcfs(Process base[]) {
    Process p[N]; for(int i=0;i<N;i++) p[i]=base[i]; reset(p);
    int t=0;
    puts("\nFCFS Gantt:");
    for(int i=0;i<N;i++) {
        if(t<p[i].arrival) t=p[i].arrival;
        p[i].first_start=t; printf("%s(%d-%d) ",p[i].name,t,t+p[i].burst);
        t+=p[i].burst; p[i].completion=t;
    }
    report(p);
}
static void nonpreemptive(Process base[], int by_priority) {
    Process p[N]; for(int i=0;i<N;i++) p[i]=base[i]; reset(p);
    int done[N]={0}, t=0, completed=0;
    printf("\n%s Gantt:\n", by_priority ? "Priority (non-preemptive)" : "SJF");
    while(completed<N) {
        int best=-1;
        for(int i=0;i<N;i++) if(!done[i] && p[i].arrival<=t) {
            if(best<0 || (by_priority ? p[i].priority<p[best].priority :
                                      p[i].burst<p[best].burst)) best=i;
        }
        if(best<0) { t++; continue; }
        p[best].first_start=t;
        printf("%s(%d-%d) ",p[best].name,t,t+p[best].burst);
        t+=p[best].burst; p[best].completion=t; done[best]=1; completed++;
    }
    report(p);
}
static void srtf(Process base[]) {
    Process p[N]; for(int i=0;i<N;i++) p[i]=base[i]; reset(p);
    int t=0, done=0, last=-1;
    puts("\nSRTF Gantt:");
    while(done<N) {
        int best=-1;
        for(int i=0;i<N;i++) if(p[i].arrival<=t && p[i].remaining>0)
            if(best<0 || p[i].remaining<p[best].remaining) best=i;
        if(best<0) { t++; last=-1; continue; }
        if(p[best].first_start<0) p[best].first_start=t;
        if(best!=last) printf("%s starts at %d; ",p[best].name,t);
        p[best].remaining--; t++; last=best;
        if(p[best].remaining==0) p[best].completion=t, done++;
    }
    report(p);
}
static void round_robin(Process base[], int q) {
    Process p[N]; for(int i=0;i<N;i++) p[i]=base[i]; reset(p);
    int queue[256], head=0, tail=0, added[N]={0}, t=0, done=0;
    puts("\nRound Robin Gantt:");
    while(done<N) {
        for(int i=0;i<N;i++) if(!added[i] && p[i].arrival<=t) {
            queue[tail++]=i; added[i]=1;
        }
        if(head==tail) { t++; continue; }
        int k=queue[head++];
        if(p[k].first_start<0) p[k].first_start=t;
        int run = p[k].remaining<q ? p[k].remaining:q;
        printf("%s(%d-%d) ",p[k].name,t,t+run);
        t+=run; p[k].remaining-=run;
        for(int i=0;i<N;i++) if(!added[i] && p[i].arrival<=t) {
            queue[tail++]=i; added[i]=1;
        }
        if(p[k].remaining>0) queue[tail++]=k;
        else p[k].completion=t, done++;
    }
    report(p);
}
int main(void) {
    Process p[N]={{"P1",0,8,0,0,-1,0},{"P2",1,4,0,0,-1,0},
                  {"P3",2,9,0,0,-1,0},{"P4",3,5,0,0,-1,0}};
    puts("Enter priority for P1 P2 P3 P4 (smaller number = higher priority):");
    for(int i=0;i<N;i++) if(scanf("%d",&p[i].priority)!=1) return 1;
    fcfs(p); nonpreemptive(p,0); srtf(p); nonpreemptive(p,1);
    int q;
    for(;;) {
        printf("\nEnter Round Robin quantum (1, 3, 5, 20; 0 to stop): ");
        if(scanf("%d",&q)!=1 || q==0) break;
        if(q<0) { puts("Quantum must be positive."); continue; }
        round_robin(p,q);
    }
    return 0;
}
