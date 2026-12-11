#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>

static void child_handler(int signo) {
    if (signo == SIGHUP) puts("Child received SIGHUP.");
    else if (signo == SIGINT) puts("Child received SIGINT.");
    else if (signo == SIGQUIT) {
        puts("My Papa has Killed me!!!");
        fflush(stdout);
        _exit(0);
    }
}

int main(void) {
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        return EXIT_FAILURE;
    }
    if (pid == 0) {
        struct sigaction sa = {0};
        sa.sa_handler = child_handler;
        sigemptyset(&sa.sa_mask);
        sigaction(SIGHUP, &sa, NULL);
        sigaction(SIGINT, &sa, NULL);
        sigaction(SIGQUIT, &sa, NULL);
        for (;;) pause();
    }

    for (int i = 0; i < 4; ++i) {
        sleep(3);
        kill(pid, (i % 2 == 0) ? SIGHUP : SIGINT);
    }
    sleep(3);
    kill(pid, SIGQUIT);
    waitpid(pid, NULL, 0);
    return EXIT_SUCCESS;
}
