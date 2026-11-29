#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

static int read_full(int fd, void *buf, size_t n) {
    size_t got=0; char *p=buf;
    while(got<n) { ssize_t r=read(fd,p+got,n-got); if(r==0) return got==0?0:-1;
        if(r<0) return -1; got+=(size_t)r; }
    return 1;
}
static int write_full(int fd, const void *buf, size_t n) {
    size_t sent=0; const char *p=buf;
    while(sent<n) { ssize_t w=write(fd,p+sent,n-sent); if(w<=0) return -1; sent+=(size_t)w; }
    return 0;
}
int main(void) {
    int fd[2]; if(pipe(fd)<0){perror("pipe");return 1;}
    pid_t pid=fork(); if(pid<0){perror("fork");return 1;}
    if(pid==0) {
        close(fd[1]); int value,count=0,sum=0,max=0, status;
        while((status=read_full(fd[0],&value,sizeof value))>0) {
            if(count==0 || value>max) max=value;
            sum+=value; count++;
        }
        if(status<0) perror("read");
        printf("analyser: %d readings, average %.1f, max %d\n",
               count,count?(double)sum/count:0.0,max);
        close(fd[0]); fflush(stdout); _exit(status<0?1:0);
    }
    close(fd[0]);
    int readings[]={31,33,36,34,41,38};
    for(size_t i=0;i<sizeof readings/sizeof readings[0];i++)
        if(write_full(fd[1],&readings[i],sizeof readings[i])<0) perror("write");
    close(fd[1]); /* EOF reaches child only after every write end is closed */
    waitpid(pid,NULL,0); puts("reader: done"); return 0;
}
