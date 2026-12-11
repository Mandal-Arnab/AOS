#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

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
        close(fd[1]);
        char buffer[256];
        ssize_t n;
        while ((n = read(fd[0], buffer, sizeof(buffer) - 1)) > 0) {
            buffer[n] = '\0';
            printf("Child received: %s", buffer);
            fflush(stdout);
        }
        close(fd[0]);
        _exit(0);
    }
    close(fd[0]);
    const char *message = "Hello from parent through unnamed pipe.\n";
    if (write(fd[1], message, strlen(message)) == -1)
        perror("write");
    close(fd[1]);
    waitpid(pid, NULL, 0);
    return EXIT_SUCCESS;
}
