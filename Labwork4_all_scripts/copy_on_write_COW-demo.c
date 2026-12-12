#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define ALLOC_SIZE (8 * 1024 * 1024) // 8 MB

int main(void) {
    // 1. Выделяем память (анонимное отображение)
    char *buffer = malloc(ALLOC_SIZE);
    if (!buffer) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    // Заполняем данные, чтобы страницы были реально выделены (resident)
    memset(buffer, 'A', ALLOC_SIZE);

    printf("Parent PID: %d\n", getpid());
    printf("Buffer address in parent: %p\n", (void*)buffer);
    printf("Parent buffer[0] = %c\n\n", buffer[0]);

    // 2. Создаём дочерний процесс
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        // === ДОЧЕРНИЙ ПРОЦЕСС ===
        printf("Child  PID: %d\n", getpid());
        printf("Buffer address in child:  %p\n", (void*)buffer);

        // 3. Изменяем данные ТОЛЬКО в дочернем процессе
        // Это вызовет срабатывание COW: ядро скопирует страницу
        buffer[0] = 'B';
        printf("Child modified buffer[0] to: %c\n", buffer[0]);

        // Даём время пользователю посмотреть smaps
        printf("Child sleeping for 10 seconds (check /proc/%d/smaps_rollup)...\n", getpid());
        sleep(40);
        _exit(EXIT_SUCCESS);
    } else {
        // === РОДИТЕЛЬСКИЙ ПРОЦЕСС ===
        // Даём дочернему процессу время на изменение и засыпание
        sleep(2);

        // 4. Проверяем данные в родителе
        printf("\nParent checking buffer[0] after child modified it: %c\n", buffer[0]);
        if (buffer[0] == 'A') {
            printf("Parent's data is INTACT (COW worked correctly).\n");
        } else {
            printf("Parent's data was CHANGED (this should not happen!).\n");
        }

        printf("Parent sleeping for 10 seconds (check /proc/%d/smaps_rollup)...\n", getpid());
        sleep(40);

        wait(NULL);
        free(buffer);
    }

    return 0;
}