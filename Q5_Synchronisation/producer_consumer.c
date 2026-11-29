#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>

#define SIZE 5
#define ITEMS 20
static int buffer[SIZE], in=0, out=0;
static sem_t empty_slots, full_slots;
static pthread_mutex_t lock=PTHREAD_MUTEX_INITIALIZER;
static long consumed_sum=0;
static int consumed_count=0;

static void *producer(void *arg) {
    (void)arg;
    for(int item=1;item<=ITEMS;item++) {
        sem_wait(&empty_slots);
        pthread_mutex_lock(&lock);
        buffer[in]=item; in=(in+1)%SIZE;
        pthread_mutex_unlock(&lock);
        sem_post(&full_slots);
    }
    return NULL;
}
static void *consumer(void *arg) {
    (void)arg;
    for(int k=0;k<ITEMS;k++) {
        sem_wait(&full_slots);
        pthread_mutex_lock(&lock);
        int item=buffer[out]; out=(out+1)%SIZE;
        pthread_mutex_unlock(&lock);
        sem_post(&empty_slots);
        pthread_mutex_lock(&lock);
        consumed_sum+=item; consumed_count++;
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}
int main(void) {
    pthread_t p,c;
    if(sem_init(&empty_slots,0,SIZE)||sem_init(&full_slots,0,0)) {
        perror("sem_init"); return 1;
    }
    if(pthread_create(&p,NULL,producer,NULL)||pthread_create(&c,NULL,consumer,NULL)) {
        fprintf(stderr,"pthread_create failed\n"); return 1;
    }
    pthread_join(p,NULL); pthread_join(c,NULL);
    printf("items consumed: %d, sum = %ld (expected %d)\n",
           consumed_count,consumed_sum,ITEMS*(ITEMS+1)/2);
    sem_destroy(&empty_slots); sem_destroy(&full_slots);
    pthread_mutex_destroy(&lock);
    return consumed_count==ITEMS && consumed_sum==ITEMS*(ITEMS+1)/2 ? 0:1;
}
