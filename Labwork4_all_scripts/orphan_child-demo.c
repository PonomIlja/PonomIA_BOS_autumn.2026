#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(void) {
    int pipe_fd[2];
    if (pipe(pipe_fd) == -1) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        /* ===== Дочерний процесс ===== */
        close(pipe_fd[1]); // закрываем конец для записи

        // Ждём сигнала от родителя: синхронизация гарантирует, что сначала выполнится getppid
        char buf;
        read(pipe_fd[0], &buf, 1);
        close(pipe_fd[0]);

        pid_t ppid_before = getppid();
        printf("[Child] PID = %d, PPID before parent exit = %d\n", getpid(), ppid_before);

        // Ждём достаточное время, чтобы родитель завершился и произошло переназначение
        sleep(3);

        pid_t ppid_after = getppid();
        printf("[Child] PPID after parent exit = %d\n", ppid_after);

        if (ppid_before != ppid_after) {
            printf("[Child] Parent was reparented (orphaned).\n");
        } else {
            printf("[Child] PPID unchanged.\n");
        }

        // Проверяем, не является ли новый родитель процессом 1 (или systemd)
        if (ppid_after == 1) {
            printf("[Child] New parent is init/systemd (PID 1).\n");
        }

        _exit(EXIT_SUCCESS);
    } else {
        /* ===== Родительский процесс ===== */
        close(pipe_fd[0]); // закрываем конец для чтения

        printf("[Parent] PID = %d, child PID = %d\n", getpid(), pid);

        // Отправляем сигнал дочернему процессу: он может продолжать работу
        write(pipe_fd[1], "x", 1);
        close(pipe_fd[1]);

        // Родитель немедленно завершается, не вызывая wait()
        printf("[Parent] Exiting now. Child will be orphaned.\n");
        _exit(EXIT_SUCCESS);
    }
}