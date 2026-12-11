#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

static void handle_alarm(int signo) {
    (void)signo;
    const char message[] = "Alarm is fired!\n";
    write(STDOUT_FILENO, message, sizeof(message) - 1);
}

int main(void) {
    struct sigaction sa = {0};
    sa.sa_handler = handle_alarm;
    sigemptyset(&sa.sa_mask);
    if (sigaction(SIGALRM, &sa, NULL) == -1) {
        perror("sigaction");
        return EXIT_FAILURE;
    }
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        return EXIT_FAILURE;
    }
    if (pid == 0) {
        sleep(2);
        kill(getppid(), SIGALRM);
        _exit(0);
    }
    puts("Waiting for alarm...");
    int status;
    waitpid(pid, &status, 0);
    return EXIT_SUCCESS;
}
