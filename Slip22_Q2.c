#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <string.h>
#include <errno.h>

struct file_info {
    char *name;
    off_t size;
};

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file1> [file2 ...]\n", argv[0]);
        return EXIT_FAILURE;
    }
    int n = argc - 1;
    struct file_info *files = calloc((size_t)n, sizeof(*files));
    if (!files) {
        perror("calloc");
        return EXIT_FAILURE;
    }
    int valid = 0;
    for (int i = 1; i < argc; ++i) {
        struct stat st;
        if (stat(argv[i], &st) == -1) {
            fprintf(stderr, "%s: %s\n", argv[i], strerror(errno));
            continue;
        }
        files[valid].name = argv[i];
        files[valid].size = st.st_size;
        ++valid;
    }
    for (int i = 0; i < valid - 1; ++i) {
        for (int j = i + 1; j < valid; ++j) {
            if (files[i].size > files[j].size) {
                struct file_info tmp = files[i];
                files[i] = files[j];
                files[j] = tmp;
            }
        }
    }
    puts("Files in ascending order of size:");
    for (int i = 0; i < valid; ++i)
        printf("%s - %lld bytes\n", files[i].name, (long long)files[i].size);
    free(files);
    return EXIT_SUCCESS;
}
