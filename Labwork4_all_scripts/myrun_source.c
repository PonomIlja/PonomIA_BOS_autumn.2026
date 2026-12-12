#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <program> [args...]\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        /* ===== Дочерний процесс ===== */
        /* execvp ищет программу в PATH, если имя не содержит '/'.
           Аргументы передаются как есть: argv[1] — имя программы,
           argv[1..] — её аргументы (argv[0] для новой программы = argv[1]). */
        execvp(argv[1], &argv[1]);

        /* Сюда попадаем ТОЛЬКО если execvp() завершился ошибкой */
        fprintf(stderr, "myrun: cannot execute '%s': %s\n",
                argv[1], strerror(errno));
        /* Используем _exit, чтобы не сбрасывать буферы stdio дважды
           (они уже могли быть унаследованы от родителя). */
        _exit(127); /* 127 — стандартный код "команда не найдена" */
    }

    /* ===== Родительский процесс ===== */
    printf("myrun: started child with PID %d\n", (int)pid);

    int status;
    pid_t wpid;
    do {
        wpid = waitpid(pid, &status, 0);
    } while (wpid == -1 && errno == EINTR);

    if (wpid == -1) {
        perror("waitpid");
        exit(EXIT_FAILURE);
    }

    printf("myrun: child %d finished: ", (int)wpid);

    if (WIFEXITED(status)) {
        int code = WEXITSTATUS(status);
        printf("exited normally with code %d\n", code);
        return code; /* пробрасываем код возврата потомка */
    } else if (WIFSIGNALED(status)) {
        int sig = WTERMSIG(status);
        printf("killed by signal %d (%s)\n", sig, strsignal(sig));
#ifdef WCOREDUMP
        if (WCOREDUMP(status)) {
            printf("myrun: (core dumped)\n");
        }
#endif
        return 128 + sig; /* общепринятое соглашение: 128 + номер сигнала */
    } else if (WIFSTOPPED(status)) {
        printf("stopped by signal %d (%s)\n",
               WSTOPSIG(status), strsignal(WSTOPSIG(status)));
        return EXIT_FAILURE;
    } else {
        printf("ended with unknown status 0x%x\n", status);
        return EXIT_FAILURE;
    }
}