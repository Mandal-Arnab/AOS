#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>

int main(void) {
    DIR *dir = opendir(".");
    if (dir == NULL) {
        perror("opendir");
        return EXIT_FAILURE;
    }
    struct dirent *entry;
    int count = 0;
    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_name[0] == '.') continue;
        puts(entry->d_name);
        ++count;
    }
    if (closedir(dir) == -1) {
        perror("closedir");
        return EXIT_FAILURE;
    }
    printf("Total entries: %d\n", count);
    return EXIT_SUCCESS;
}
