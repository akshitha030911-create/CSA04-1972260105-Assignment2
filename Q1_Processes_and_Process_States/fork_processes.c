#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    enum { CHILDREN = 3 };
    pid_t children[CHILDREN];

    for (int i = 0; i < CHILDREN; ++i) {
        pid_t pid = fork();
        if (pid < 0) {
            perror("fork");
            for (int j = 0; j < i; ++j) waitpid(children[j], NULL, 0);
            return EXIT_FAILURE;
        }
        if (pid == 0) {
            printf("Child %d: PID=%ld PPID=%ld\n",
                   i + 1, (long)getpid(), (long)getppid());
            fflush(stdout);
            sleep(8); /* gives time to inspect with ps and /proc */
            _exit(EXIT_SUCCESS);
        }
        children[i] = pid;
        printf("Parent: created child PID=%ld\n", (long)pid);
    }

    printf("Parent PID=%ld. Inspect these PIDs with ps or /proc now.\n",
           (long)getpid());
    fflush(stdout);

    for (int i = 0; i < CHILDREN; ++i) {
        if (waitpid(children[i], NULL, 0) < 0) {
            perror("waitpid");
            return EXIT_FAILURE;
        }
    }
    puts("Parent: all children terminated.");
    return EXIT_SUCCESS;
}
