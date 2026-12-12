#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

int main(int argc, char *argv[])
{
    /* Путь к childinfo: по умолчанию "./childinfo", можно переопределить argv[1] */
    const char *path = (argc > 1) ? argv[1] : "./childinfo";

    printf("=== launcher ===\n");
    printf("PID before execve = %d\n", (int)getpid());
    fflush(stdout);

    /* Аргументы: argv[0] — имя программы, далее произвольные */
    char *new_argv[] = {
        "childinfo",          /* argv[0] — как программа себя "называет" */
        "alpha",
        "beta",
        "gamma=42",
        NULL
    };

    /* Заранее заданные НЕконфиденциальные переменные окружения */
    char *new_envp[] = {
        "MYVAR1=hello",
        "MYVAR2=world",
        "PATH=/usr/local/bin:/usr/bin:/bin",
        "HOME=/tmp",
        NULL
    };

    printf("launcher: calling execve(\"%s\", ...)\n", path);
    fflush(stdout);

    execve(path, new_argv, new_envp);

    /* Сюда попадаем ТОЛЬКО при ошибке execve */
    fprintf(stderr, "execve failed: %s (errno=%d)\n", strerror(errno), errno);
    return 1;
}