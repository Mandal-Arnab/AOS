#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file1> [file2 ...]\n", argv[0]);
        return EXIT_FAILURE;
    }
    for (int i = 1; i < argc; ++i) {
        if (access(argv[i], F_OK) == 0)
            printf("%s exists in the current directory.\n", argv[i]);
        else
            printf("%s does not exist in the current directory.\n", argv[i]);
    }
    return EXIT_SUCCESS;
}
