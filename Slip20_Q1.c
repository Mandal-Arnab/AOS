#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

int main(void) {
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        return EXIT_FAILURE;
    }
    if (pid == 0) {
        for (;;) {
            puts("Child process is running...");
            fflush(stdout);
            sleep(1);
        }
    }

    sleep(3);
    puts("Parent: suspending child with SIGSTOP.");
    kill(pid, SIGSTOP);
    sleep(3);
    puts("Parent: resuming child with SIGCONT.");
    kill(pid, SIGCONT);
    sleep(3);
    puts("Parent: terminating child.");
    kill(pid, SIGTERM);
    waitpid(pid, NULL, 0);
    return EXIT_SUCCESS;
}
