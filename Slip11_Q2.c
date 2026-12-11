#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

int main(void) {
    int fd = open("output.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }
    if (dup2(fd, STDOUT_FILENO) == -1) {
        perror("dup2");
        close(fd);
        return EXIT_FAILURE;
    }
    close(fd);
    printf("Standard output has been redirected to output.txt\n");
    printf("This line is stored in the file.\n");
    fflush(stdout);
    return EXIT_SUCCESS;
}
