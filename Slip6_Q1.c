#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/stat.h>
#include <time.h>

int main(void) {
    int month, year;
    printf("Enter month (1-12) and year (e.g. 2026): ");
    if (scanf("%d %d", &month, &year) != 2 || month < 1 || month > 12) {
        fprintf(stderr, "Invalid month/year.\n");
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
        if (stat(entry->d_name, &st) == -1) continue;
        struct tm *tm_info = localtime(&st.st_mtime);
        if (tm_info && tm_info->tm_mon + 1 == month &&
            tm_info->tm_year + 1900 == year) {
            puts(entry->d_name);
            ++count;
        }
    }
    closedir(dir);
    printf("Files modified in %02d/%d: %d\n", month, year, count);
    return EXIT_SUCCESS;
}
