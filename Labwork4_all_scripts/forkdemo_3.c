#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>

#define NCHILD 3

int main(int argc, char *argv[])
{
    int use_signal = (argc > 1 && argv[1][0] == 's');
    pid_t pids[NCHILD];

    for (int i = 0; i < NCHILD; i++) {
        pid_t pid = fork();
        if (pid < 0) {
            perror("fork");
            return 1;
        }
        else if (pid == 0) {
            /* ---- Потомок ---- */
            printf("CHILD %d: pid=%d, ppid=%d\n",
                   i, (int)getpid(), (int)getppid());
            fflush(stdout);

            if (i == 2 && use_signal) {
                /* Третий потомок завершается по сигналу SIGSEGV */
                printf("CHILD %d: raising SIGSEGV\n", i);
                fflush(stdout);
                raise(SIGSEGV);
                /* сюда не дойдём */
                _exit(127);
            }
            else {
                /* Обычное завершение с разными кодами */
                int code = 10 + i;     /* 10, 11, 12 */
                printf("CHILD %d: exiting with code %d\n", i, code);
                fflush(stdout);
                _exit(code);
            }
        }
        else {
            pids[i] = pid;             /* родитель запоминает PID */
        }
    }

    /* ---- Родитель ждёт каждого потомка по его PID ---- */
    for (int i = 0; i < NCHILD; i++) {
        int status;
        pid_t w = waitpid(pids[i], &status, 0);
        if (w < 0) {
            perror("waitpid");
            continue;
        }

        if (WIFEXITED(status)) {
            printf("PARENT: child pid=%d exited normally, exit code=%d\n",
                   (int)w, WEXITSTATUS(status));
        }
        else if (WIFSIGNALED(status)) {
            printf("PARENT: child pid=%d terminated by signal %d (%s)\n",
                   (int)w, WTERMSIG(status), strsignal(WTERMSIG(status)));
        }
        else if (WIFSTOPPED(status)) {
            printf("PARENT: child pid=%d stopped by signal %d\n",
                   (int)w, WSTOPSIG(status));
        }
        else {
            printf("PARENT: child pid=%d ended with status=0x%x\n",
                   (int)w, status);
        }
    }

    return 0;
}