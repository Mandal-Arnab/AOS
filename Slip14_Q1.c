#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/stat.h>

int main(void) {
    long long n;
    printf("Enter minimum size in bytes: ");
    if (scanf("%lld", &n) != 1 || n < 0) {
        fprintf(stderr, "Invalid size.\n");
        return EXIT_FAILURE;
    }
    DIR *dir = opendir(".");
    if (!dir) {
        perror("opendir");
        return EXIT_FAILURE;
    }
    struct dirent *entry;
    int count = 0;
    while ((entry = readdir(dir)) != NULL) {
        struct stat st;
        if (entry->d_name[0] == '.') continue;
        if (stat(entry->d_name, &st) == 0 && S_ISREG(st.st_mode) &&
            (long long)st.st_size > n) {
            printf("%s (%lld bytes)\n", entry->d_name, (long long)st.st_size);
            ++count;
        }
    }
    closedir(dir);
    printf("Total matching files: %d\n", count);
    return EXIT_SUCCESS;
}
