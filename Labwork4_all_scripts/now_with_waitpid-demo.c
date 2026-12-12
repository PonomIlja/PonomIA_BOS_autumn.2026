#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(void) {
    pid_t pid = fork();

    if (pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        // === ДОЧЕРНИЙ ПРОЦЕСС ===
        printf("Child (PID %d) started and will exit immediately.\n", getpid());
        _exit(42);   // завершаемся с кодом 42, чтобы продемонстрировать получение статуса
    } else {
        // === РОДИТЕЛЬСКИЙ ПРОЦЕСС ===
        printf("Parent (PID %d) created child with PID %d.\n", getpid(), pid);

        // Небольшая пауза, чтобы зомби успел появиться (для наглядности)
        sleep(2);

        int status;
        pid_t wpid = waitpid(pid, &status, 0);
        if (wpid == -1) {
            perror("waitpid");
            exit(EXIT_FAILURE);
        }

        printf("waitpid() returned for child PID %d\n", wpid);
        if (WIFEXITED(status)) {
            printf("Child exited normally with code %d\n", WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
            printf("Child was killed by signal %d\n", WTERMSIG(status));
        }

        printf("Parent continues working for 15 seconds...\n");
        sleep(15);
        printf("Parent finished.\n");
    }

    return 0;
}