#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

int main(void) {
    sigset_t set, oldset;
    sigemptyset(&set);
    sigaddset(&set, SIGINT);
    sigaddset(&set, SIGQUIT);
    if (sigprocmask(SIG_BLOCK, &set, &oldset) == -1) {
        perror("sigprocmask");
        return EXIT_FAILURE;
    }

    int fd[2];
    if (pipe(fd) == -1) {
        perror("pipe");
        return EXIT_FAILURE;
    }
    pid_t a = fork();
    if (a == -1) {
        perror("fork");
        return EXIT_FAILURE;
    }
    if (a == 0) {
        close(fd[0]);
        dup2(fd[1], STDOUT_FILENO);
        close(fd[1]);
        execlp("ls", "ls", "-l", (char *)NULL);
        perror("execlp ls");
        _exit(127);
    }
    pid_t b = fork();
    if (b == -1) {
        perror("fork");
        return EXIT_FAILURE;
    }
    if (b == 0) {
        close(fd[1]);
        dup2(fd[0], STDIN_FILENO);
        close(fd[0]);
        execlp("wc", "wc", "-l", (char *)NULL);
        perror("execlp wc");
        _exit(127);
    }
    close(fd[0]);
    close(fd[1]);
    waitpid(a, NULL, 0);
    waitpid(b, NULL, 0);
    sigprocmask(SIG_SETMASK, &oldset, NULL);
    return EXIT_SUCCESS;
}
