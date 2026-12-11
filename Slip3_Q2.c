#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>

static volatile sig_atomic_t timed_out = 0;
static volatile sig_atomic_t child_done = 0;

static void on_alarm(int signo) {
    (void)signo;
    timed_out = 1;
}
static void on_child(int signo) {
    (void)signo;
    child_done = 1;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s command [arguments...]\n", argv[0]);
        return EXIT_FAILURE;
    }

    struct sigaction sa = {0};
    sa.sa_handler = on_alarm;
    sigemptyset(&sa.sa_mask);
    if (sigaction(SIGALRM, &sa, NULL) == -1) {
        perror("sigaction");
        return EXIT_FAILURE;
    }
    sa.sa_handler = on_child;
    if (sigaction(SIGCHLD, &sa, NULL) == -1) {
        perror("sigaction");
        return EXIT_FAILURE;
    }

    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        return EXIT_FAILURE;
    }
    if (pid == 0) {
        execvp(argv[1], &argv[1]);
        perror("execvp");
        _exit(127);
    }

    alarm(5);
    int status;
    while (!child_done && !timed_out) pause();
    if (timed_out && !child_done) {
        fprintf(stderr, "Child exceeded 5 seconds; terminating it.\n");
        kill(pid, SIGKILL);
    }
    alarm(0);
    while (waitpid(pid, &status, 0) == -1 && errno == EINTR) {}
    if (WIFEXITED(status))
        printf("Child exited with status %d\n", WEXITSTATUS(status));
    else if (WIFSIGNALED(status))
        printf("Child terminated by signal %d\n", WTERMSIG(status));
    return EXIT_SUCCESS;
}
