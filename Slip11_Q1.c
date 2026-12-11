#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <sys/resource.h>

static void show_limit(int resource, const char *name) {
    struct rlimit limit;
    if (getrlimit(resource, &limit) == -1) {
        perror("getrlimit");
        return;
    }
    printf("%s: soft=", name);
    if (limit.rlim_cur == RLIM_INFINITY) printf("infinity");
    else printf("%llu", (unsigned long long)limit.rlim_cur);
    printf(", hard=");
    if (limit.rlim_max == RLIM_INFINITY) printf("infinity\n");
    else printf("%llu\n", (unsigned long long)limit.rlim_max);
}

int main(void) {
    show_limit(RLIMIT_NOFILE, "Open files");
    show_limit(RLIMIT_AS, "Address space (memory)");

    struct rlimit limit;
    if (getrlimit(RLIMIT_NOFILE, &limit) == -1) {
        perror("getrlimit");
        return EXIT_FAILURE;
    }
    if (limit.rlim_cur < limit.rlim_max) {
        rlim_t new_soft = limit.rlim_cur + 1;
        if (new_soft > limit.rlim_max) new_soft = limit.rlim_max;
        limit.rlim_cur = new_soft;
        if (setrlimit(RLIMIT_NOFILE, &limit) == -1)
            perror("setrlimit");
        else
            puts("Open-file soft limit increased by one.");
    } else {
        puts("Open-file soft limit is already at the hard limit.");
    }
    show_limit(RLIMIT_NOFILE, "Open files after setrlimit");
    return EXIT_SUCCESS;
}
