#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(void) {
    int fd[2];
    if (pipe(fd) == -1) {
        perror("pipe");
        return EXIT_FAILURE;
    }
    pid_t first = fork();
    if (first == -1) {
        perror("fork");
        return EXIT_FAILURE;
    }
    if (first == 0) {
        close(fd[0]);
        dup2(fd[1], STDOUT_FILENO);
        close(fd[1]);
        execlp("ls", "ls", "-l", (char *)NULL);
        perror("execlp ls");
        _exit(127);
    }

    pid_t second = fork();
    if (second == -1) {
        perror("fork");
        return EXIT_FAILURE;
    }
    if (second == 0) {
        close(fd[1]);
        dup2(fd[0], STDIN_FILENO);
        close(fd[0]);
        execlp("wc", "wc", "-l", (char *)NULL);
        perror("execlp wc");
        _exit(127);
    }

    close(fd[0]);
    close(fd[1]);
    waitpid(first, NULL, 0);
    waitpid(second, NULL, 0);
    return EXIT_SUCCESS;
}
