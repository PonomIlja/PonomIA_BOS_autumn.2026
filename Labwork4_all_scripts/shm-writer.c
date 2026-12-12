#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/shm.h>

#define SHM_SIZE 1024

int main(void) {
    // Создаем сегмент с ключом IPC_PRIVATE и правами 0600
    int shmid = shmget(IPC_PRIVATE, SHM_SIZE, IPC_CREAT | 0600);
    if (shmid == -1) {
        perror("shmget");
        exit(EXIT_FAILURE);
    }

    // Выводим идентификатор для передачи reader'у
    printf("%d\n", shmid);

    // Подключаем сегмент
    char *shm_ptr = (char *)shmat(shmid, NULL, 0);
    if (shm_ptr == (void *)-1) {
        perror("shmat");
        exit(EXIT_FAILURE);
    }

    // Записываем строку в разделяемую память
    const char *message = "Hello from shm-writer!";
    strncpy(shm_ptr, message, SHM_SIZE - 1);
    shm_ptr[SHM_SIZE - 1] = '\0';

    // Отключаем сегмент (но не удаляем, это сделает reader)
    if (shmdt(shm_ptr) == -1) {
        perror("shmdt");
        exit(EXIT_FAILURE);
    }

    return 0;
}