#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

/* Объявляем environ, чтобы пройтись по всему окружению */
extern char **environ;

int main(int argc, char *argv[])
{
    printf("=== childinfo ===\n");
    printf("PID  = %d\n", (int)getpid());
    printf("PPID = %d\n", (int)getppid());

    printf("argc = %d\n", argc);
    for (int i = 0; i < argc; i++) {
        printf("argv[%d] = \"%s\"\n", i, argv[i]);
    }

    printf("--- environment (все переменные) ---\n");
    for (char **e = environ; *e != NULL; e++) {
        printf("  %s\n", *e);
    }

    printf("--- конкретные переменные ---\n");
    const char *keys[] = { "MYVAR1", "MYVAR2", "PATH", "HOME", NULL };
    for (int i = 0; keys[i] != NULL; i++) {
        const char *v = getenv(keys[i]);
        printf("  %s = %s\n", keys[i], v ? v : "(не задана)");
    }

    return 0;
}