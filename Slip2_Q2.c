#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

static volatile sig_atomic_t count = 0;

static void handle_sigint(int signo) {
    (void)signo;
    if (count == 0) {
        const char msg[] = "\nCtrl-C caught. Press Ctrl-C again to exit.\n";
        write(STDOUT_FILENO, msg, sizeof(msg) - 1);
        count = 1;
    } else {
        const char msg[] = "\nSecond Ctrl-C received. Exiting.\n";
        write(STDOUT_FILENO, msg, sizeof(msg) - 1);
        _exit(0);
    }
}

int main(void) {
    struct sigaction sa = {0};
    sa.sa_handler = handle_sigint;
    sigemptyset(&sa.sa_mask);
    if (sigaction(SIGINT, &sa, NULL) == -1) {
        perror("sigaction");
        return EXIT_FAILURE;
    }
    puts("Press Ctrl-C twice to terminate.");
    for (;;) pause();
}
