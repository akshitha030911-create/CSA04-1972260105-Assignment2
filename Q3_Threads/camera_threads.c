#define _POSIX_C_SOURCE 200809L
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CAMERAS 64
#define FRAMES 120000
static volatile unsigned long long sink;
static int next_camera;
static pthread_mutex_t index_lock = PTHREAD_MUTEX_INITIALIZER;

static double now_sec(void) {
    struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec / 1e9;
}
static unsigned long long work(int camera) {
    unsigned long long x=(unsigned long long)camera+1;
    for(int i=0;i<FRAMES;i++) x=(x*1664525ULL+1013904223ULL) ^ (unsigned)i;
    return x;
}
static void *one_camera(void *arg) {
    int c=*(int *)arg; sink ^= work(c); return NULL;
}
static void *pool_worker(void *arg) {
    (void)arg;
    for(;;) {
        pthread_mutex_lock(&index_lock);
        int c=next_camera++;
        pthread_mutex_unlock(&index_lock);
        if(c>=CAMERAS) break;
        sink ^= work(c);
    }
    return NULL;
}
int main(void) {
    double start=now_sec();
    unsigned long long serial=0;
    for(int c=0;c<CAMERAS;c++) serial ^= work(c);
    double sequential=now_sec()-start;
    printf("Sequential: %.6f seconds (checksum %llu)\n",sequential,serial);

    pthread_t th[CAMERAS]; int ids[CAMERAS];
    start=now_sec();
    for(int c=0;c<CAMERAS;c++){ ids[c]=c; if(pthread_create(&th[c],NULL,one_camera,&ids[c])) return 1; }
    for(int c=0;c<CAMERAS;c++) pthread_join(th[c],NULL);
    double one=now_sec()-start;
    printf("64 threads: %.6f seconds, speed-up %.2fx\n",one,sequential/one);

    int sizes[]={4,8,16};
    for(int s=0;s<3;s++) {
        pthread_t workers[16]; next_camera=0; sink=0; start=now_sec();
        for(int i=0;i<sizes[s];i++) if(pthread_create(&workers[i],NULL,pool_worker,NULL)) return 1;
        for(int i=0;i<sizes[s];i++) pthread_join(workers[i],NULL);
        double elapsed=now_sec()-start;
        printf("%d-thread pool: %.6f seconds, speed-up %.2fx\n",
               sizes[s],elapsed,sequential/elapsed);
    }
    pthread_mutex_destroy(&index_lock);
    return 0;
}
