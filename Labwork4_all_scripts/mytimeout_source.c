#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <signal.h>
#include <time.h>
#include <sys/types.h>
#include <sys/wait.h>

/* Дополнительная пауза после SIGTERM перед SIGKILL, секунды */
#define KILL_GRACE_SEC 3

/*
 * Возвращает текущее значение монотонных часов в секундах (double).
 * CLOCK_MONOTONIC не подвержен изменениям системного времени
 * (NTP, ручная корректировка), поэтому подходит для измерения интервалов.
 */
static double monotonic_now(void) {
    struct timespec ts;
    if (clock_gettime(CLOCK_MONOTONIC, &ts) != 0) {
        perror("clock_gettime");
        exit(EXIT_FAILURE);
    }
    return (double)ts.tv_sec + (double)ts.tv_nsec / 1e9;
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <seconds> <program> [args...]\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    /* Разбор предельного времени: целое или дробное число секунд */
    errno = 0;
    char *endptr = NULL;
    double timeout_sec = strtod(argv[1], &endptr);
    if (errno != 0 || endptr == argv[1] || *endptr != '\0' || timeout_sec <= 0) {
        fprintf(stderr, "mytimeout: invalid timeout '%s' (must be > 0)\n", argv[1]);
        exit(EXIT_FAILURE);
    }

    double start = monotonic_now();

    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        /* ===== Дочерний процесс ===== */
        /* Сбрасываем маску сигналов, унаследованную от родителя,
           чтобы SIGTERM/SIGKILL гарантированно доставлялись. */
        sigset_t empty;
        sigemptyset(&empty);
        sigprocmask(SIG_SETMASK, &empty, NULL);

        execvp(argv[2], &argv[2]);

        /* Сюда попадаем только при ошибке execvp() */
        fprintf(stderr, "mytimeout: cannot execute '%s': %s\n",
                argv[2], strerror(errno));
        _exit(127);
    }

    /* ===== Родительский процесс ===== */
    printf("mytimeout: started child with PID %d (timeout %.3f s)\n",
           (int)pid, timeout_sec);

    int status;
    int timed_out = 0;
    int killed_by_kill = 0;

    for (;;) {
        /* Сколько осталось до истечения срока (может быть <= 0) */
        double elapsed = monotonic_now() - start;
        double remaining = timeout_sec - elapsed;

        if (!timed_out) {
            if (remaining <= 0) {
                /* Срок истёк — посылаем SIGTERM */
                timed_out = 1;
                printf("mytimeout: timeout reached (%.3f s), sending SIGTERM to %d\n",
                       elapsed, (int)pid);
                if (kill(pid, SIGTERM) == -1 && errno != ESRCH) {
                    perror("kill SIGTERM");
                }
                /* Дальше ждём с коротким шагом, пока не истечёт grace-период */
                continue;
            } else {
                /* Ждём завершения не дольше, чем осталось до срока.
                   waitpid с WNOHANG + nanosleep даёт точный контроль
                   по монотонным часам. */
                pid_t w = waitpid(pid, &status, WNOHANG);
                if (w == pid) {
                    break; /* потомок завершился сам */
                } else if (w == -1) {
                    if (errno == EINTR) continue;
                    perror("waitpid");
                    exit(EXIT_FAILURE);
                }
                /* w == 0: потомок ещё работает. Спим min(remaining, 100ms),
                   но не меньше 1 мс, чтобы не крутить цикл вхолостую. */
                double sleep_sec = remaining < 0.1 ? remaining : 0.1;
                if (sleep_sec < 0.001) sleep_sec = 0.001;
                struct timespec req;
                req.tv_sec = (time_t)sleep_sec;
                req.tv_nsec = (long)((sleep_sec - (double)req.tv_sec) * 1e9);
                nanosleep(&req, NULL);
                continue;
            }
        }

        /* --- Фаза после SIGTERM: ждём завершения в течение grace-периода --- */
        double since_term = elapsed - timeout_sec;
        if (since_term >= KILL_GRACE_SEC) {
            /* Процесс не отреагировал на SIGTERM — SIGKILL */
            killed_by_kill = 1;
            printf("mytimeout: child %d did not terminate after SIGTERM, "
                   "sending SIGKILL\n", (int)pid);
            if (kill(pid, SIGKILL) == -1 && errno != ESRCH) {
                perror("kill SIGKILL");
            }
        }

        pid_t w = waitpid(pid, &status, WNOHANG);
        if (w == pid) {
            break; /* потомок завершился (после SIGTERM или SIGKILL) */
        } else if (w == -1) {
            if (errno == EINTR) continue;
            perror("waitpid");
            exit(EXIT_FAILURE);
        }
        /* w == 0: ещё жив — спим коротко и проверяем снова */
        struct timespec req = { .tv_sec = 0, .tv_nsec = 50 * 1000 * 1000 }; /* 50 ms */
        nanosleep(&req, NULL);
    }

    double total = monotonic_now() - start;

    /* ===== Разбор причины завершения ===== */
    if (WIFEXITED(status)) {
        int code = WEXITSTATUS(status);
        if (timed_out) {
            printf("mytimeout: TIMEOUT — child %d exited with code %d "
                   "after %.3f s\n", (int)pid, code, total);
        } else {
            printf("mytimeout: child %d finished normally with code %d "
                   "in %.3f s\n", (int)pid, code, total);
        }
        return timed_out ? 124 : code; /* 124 — соглашение timeout(1) */
    } else if (WIFSIGNALED(status)) {
        int sig = WTERMSIG(status);
        if (timed_out) {
            printf("mytimeout: TIMEOUT — child %d terminated by signal %d (%s)%s "
                   "after %.3f s\n",
                   (int)pid, sig, strsignal(sig),
                   killed_by_kill ? " [SIGKILL]" : " [SIGTERM]",
                   total);
            return 124;
        } else {
            printf("mytimeout: child %d killed by signal %d (%s) after %.3f s\n",
                   (int)pid, sig, strsignal(sig), total);
            return 128 + sig;
        }
    } else if (WIFSTOPPED(status)) {
        printf("mytimeout: child %d stopped by signal %d (%s)\n",
               (int)pid, WSTOPSIG(status), strsignal(WSTOPSIG(status)));
        return EXIT_FAILURE;
    } else {
        printf("mytimeout: child %d ended with unknown status 0x%x\n",
               (int)pid, status);
        return EXIT_FAILURE;
    }
}