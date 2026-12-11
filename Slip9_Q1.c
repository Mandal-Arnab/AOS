#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

int main(void) {
    int fd[2];
    char buffer[256];
    if (pipe(fd) == -1) {
        perror("pipe");
        return EXIT_FAILURE;
    }
    const char *message = "Parent writes this message into the unnamed pipe.";
    if (write(fd[1], message, strlen(message) + 1) == -1) {
        perror("write");
        return EXIT_FAILURE;
    }
    close(fd[1]);
    ssize_t n = read(fd[0], buffer, sizeof(buffer));
    if (n == -1) {
        perror("read");
        close(fd[0]);
        return EXIT_FAILURE;
    }
    printf("Parent read: %s\n", buffer);
    close(fd[0]);
    return EXIT_SUCCESS;
}
