#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>

int main(int argc, char *argv[]) {
    if (argc != 2 || argv[1][0] == '\0') {
        fprintf(stderr, "Usage: %s <prefix>\n", argv[0]);
        return EXIT_FAILURE;
    }
    DIR *dir = opendir(".");
    if (!dir) {
        perror("opendir");
        return EXIT_FAILURE;
    }
    struct dirent *entry;
    size_t length = strlen(argv[1]);
    int found = 0;
    while ((entry = readdir(dir)) != NULL) {
        if (strncmp(entry->d_name, argv[1], length) == 0) {
            puts(entry->d_name);
            found = 1;
        }
    }
    closedir(dir);
    if (!found) puts("No matching files found.");
    return EXIT_SUCCESS;
}
