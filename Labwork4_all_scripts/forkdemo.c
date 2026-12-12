#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(void)
{
    int value = 42;          /* исходно одинаковое значение */
    pid_t pid;

    printf("BEFORE fork: pid=%d, &value=%p, value=%d\n",
           (int)getpid(), (void *)&value, value);
    fflush(stdout);          /* важно: сбросить буфер до fork */

    pid = fork();

    if (pid < 0) {
        perror("fork");
        return 1;
    }
    else if (pid == 0) {
        /* ---- Дочерний процесс ---- */
        printf("CHILD : pid=%d, ppid=%d, &value=%p, value=%d\n",
               (int)getpid(), (int)getppid(), (void *)&value, value);
        value = 100;         /* меняем ТОЛЬКО у потомка */
        printf("CHILD : after change, &value=%p, value=%d\n",
               (void *)&value, value);
        _exit(0);
    }
    else {
        /* ---- Родительский процесс ---- */
        printf("PARENT: pid=%d, ppid=%d, &value=%p, value=%d\n",
               (int)getpid(), (int)getppid(), (void *)&value, value);
        value = 200;         /* меняем ТОЛЬКО у родителя */
        wait(NULL);          /* дождаться потомка */
        printf("PARENT: after change, &value=%p, value=%d\n",
               (void *)&value, value);
    }

    return 0;
}