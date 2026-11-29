#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <unistd.h>
#include <semaphore.h>
#include <sys/stat.h>

#define SHM_NAME "/os_co2_weather_shm"
#define SEM_NAME "/os_co2_weather_sem"
typedef struct { int value; int finished; } Shared;

int main(void) {
    shm_unlink(SHM_NAME); sem_unlink(SEM_NAME);
    int fd=shm_open(SHM_NAME,O_CREAT|O_EXCL|O_RDWR,0600);
    if(fd<0){perror("shm_open");return 1;}
    if(ftruncate(fd,sizeof(Shared))<0){perror("ftruncate");return 1;}
    Shared *s=mmap(NULL,sizeof *s,PROT_READ|PROT_WRITE,MAP_SHARED,fd,0);
    if(s==MAP_FAILED){perror("mmap");return 1;}
    sem_t *ready=sem_open(SEM_NAME,O_CREAT|O_EXCL,0600,0);
    if(ready==SEM_FAILED){perror("sem_open");return 1;}
    s->finished=0;
    pid_t pid=fork();
    if(pid<0){perror("fork");return 1;}
    if(pid==0) {
        int count=0,sum=0,max=0;
        for(;;) {
            sem_wait(ready);
            if(s->finished) break;
            int v=s->value; if(count==0||v>max)max=v; sum+=v; count++;
        }
        printf("shared-memory analyser: %d readings, average %.1f, max %d\n",
               count,count?(double)sum/count:0.0,max);
        _exit(0);
    }
    int data[]={31,33,36,34,41,38};
    for(size_t i=0;i<sizeof data/sizeof data[0];i++) {
        s->value=data[i]; sem_post(ready);
        /* Wait until child has consumed the slot before overwriting it. */
        if(i+1<sizeof data/sizeof data[0]) usleep(1000);
    }
    s->finished=1; sem_post(ready);
    waitpid(pid,NULL,0);
    sem_close(ready); sem_unlink(SEM_NAME); munmap(s,sizeof *s);
    close(fd); shm_unlink(SHM_NAME); return 0;
}
