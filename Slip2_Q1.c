#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <time.h>
#include <string.h>
#include <errno.h>

int main(int argc, char *argv[]) {
    struct stat st;
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }
    if (stat(argv[1], &st) == -1) {
        fprintf(stderr, "stat: %s\n", strerror(errno));
        return EXIT_FAILURE;
    }

    printf("File: %s\n", argv[1]);
    printf("Inode number: %llu\n", (unsigned long long)st.st_ino);
    printf("Hard links: %llu\n", (unsigned long long)st.st_nlink);
    printf("Permissions: %04o\n", (unsigned int)(st.st_mode & 07777));
    printf("File size: %lld bytes\n", (long long)st.st_size);
    printf("Last access: %s", ctime(&st.st_atime));
    printf("Last modification: %s", ctime(&st.st_mtime));
    printf("Last status change: %s", ctime(&st.st_ctime));
    return EXIT_SUCCESS;
}
