#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

int main(void) {
    pid_t pid = fork();

    if (pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        // === ДОЧЕРНИЙ ПРОЦЕСС ===
        // Немедленно завершается
        printf("Child (PID %d) started and will exit immediately.\n", getpid());
        _exit(0);   // используем _exit, чтобы не сбрасывать буферы stdio дважды
    } else {
        // === РОДИТЕЛЬСКИЙ ПРОЦЕСС ===
        printf("Parent (PID %d) created child with PID %d.\n", getpid(), pid);
        printf("Parent is sleeping 15 seconds WITHOUT calling wait()/waitpid().\n");
        printf("Check the child's state in another terminal, e.g.:\n");
        printf("  ps -o pid,ppid,state,cmd -p %d\n", pid);
        printf("  cat /proc/%d/status | grep -E 'State|PPid'\n", pid);

        // Ждём 15 секунд, не вызывая wait()
        sleep(15);

        printf("Parent finished sleeping and exits.\n");
        // Родитель завершился — теперь init (PID 1) подберёт зомби и «усыновит» его
        // (в современных системах с systemd — PID 1 или subreaper).
    }

    return 0;
}