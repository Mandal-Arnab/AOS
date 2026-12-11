#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/resource.h>

int main(void) {
    int n;
    printf("Enter number of child processes: ");
    if (scanf("%d", &n) != 1 || n < 1) {
        fprintf(stderr, "Invalid number.\n");
        return EXIT_FAILURE;
    }

    for (int i = 0; i < n; ++i) {
        pid_t pid = fork();
        if (pid == -1) {
            perror("fork");
            return EXIT_FAILURE;
        }
        if (pid == 0) {
            volatile unsigned long work = 0;
            for (unsigned long j = 0; j < 30000000UL; ++j) work += j;
            _exit((int)(work & 0));
        }
    }

    for (int i = 0; i < n; ++i) wait(NULL);

    struct rusage usage;
    if (getrusage(RUSAGE_CHILDREN, &usage) == -1) {
        perror("getrusage");
        return EXIT_FAILURE;
    }
    printf("Cumulative user CPU time: %ld.%06ld seconds\n",
           (long)usage.ru_utime.tv_sec, (long)usage.ru_utime.tv_usec);
    printf("Cumulative system CPU time: %ld.%06ld seconds\n",
           (long)usage.ru_stime.tv_sec, (long)usage.ru_stime.tv_usec);
    return EXIT_SUCCESS;
}
