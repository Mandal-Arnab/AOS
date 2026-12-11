#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>

int main(void) {
    int fd[2];
    if (pipe(fd) == -1) {
        perror("pipe");
        return EXIT_FAILURE;
    }
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        return EXIT_FAILURE;
    }
    if (pid == 0) {
        close(fd[0]);
        const char *messages[] = {"Hello World", "Hello SPPU", "Linux is Funny"};
        for (size_t i = 0; i < 3; ++i) {
            if (write(fd[1], messages[i], strlen(messages[i]) + 1) == -1) {
                perror("write");
                _exit(1);
            }
        }
        close(fd[1]);
        _exit(0);
    }

    close(fd[1]);
    char message[100];
    ssize_t n;
    while ((n = read(fd[0], message, sizeof(message))) > 0) {
        size_t pos = 0;
        while (pos < (size_t)n) {
            size_t len = strnlen(message + pos, (size_t)n - pos);
            printf("%s\n", message + pos);
            pos += len + 1;
        }
    }
    if (n == -1) perror("read");
    close(fd[0]);
    waitpid(pid, NULL, 0);
    return EXIT_SUCCESS;
}
