#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/syscall.h>
#include <sys/types.h>

#define NUM_THREADS 3

/* Общая переменная, защищённая мьютексом */
static int shared_counter = 0;
static pthread_mutex_t counter_mutex = PTHREAD_MUTEX_INITIALIZER;

/* Аргумент, передаваемый в поток */
typedef struct {
    int thread_num;
} thread_arg_t;

void *thread_func(void *arg) {
    thread_arg_t *targ = (thread_arg_t *)arg;

    /* TID потока (Linux-специфичный идентификатор) */
    pid_t tid = (pid_t)syscall(SYS_gettid);

    /* PID процесса (одинаков для всех потоков) */
    pid_t pid = getpid();

    /* Увеличиваем общую переменную под мьютексом */
    pthread_mutex_lock(&counter_mutex);
    int old_value = shared_counter;
    shared_counter++;
    int new_value = shared_counter;
    pthread_mutex_unlock(&counter_mutex);

    printf("[Thread %d] PID = %d, TID = %d, shared_counter: %d -> %d\n",
           targ->thread_num, pid, tid, old_value, new_value);

    /* Небольшая пауза, чтобы потоки существовали одновременно */
    sleep(10);

    free(targ);
    return NULL;
}

int main(void) {
    pthread_t threads[NUM_THREADS];
    int i;

    printf("[Main] PID = %d, main TID = %d\n",
           getpid(), (pid_t)syscall(SYS_gettid));
    printf("[Main] Creating %d threads...\n", NUM_THREADS);

    for (i = 0; i < NUM_THREADS; i++) {
        thread_arg_t *arg = malloc(sizeof(thread_arg_t));
        if (!arg) {
            perror("malloc");
            exit(EXIT_FAILURE);
        }
        arg->thread_num = i + 1;

        int rc = pthread_create(&threads[i], NULL, thread_func, arg);
        if (rc != 0) {
            fprintf(stderr, "pthread_create failed: %d\n", rc);
            exit(EXIT_FAILURE);
        }
    }

    /* Даём время на то, чтобы все потоки стартовали, и вы
       могли посмотреть /proc/<PID>/task в другом терминале */
    printf("[Main] Sleeping 20 seconds. Check /proc/%d/task now.\n", getpid());
    sleep(20);

    /* Корректно ждём завершения всех потоков */
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("[Main] All threads joined. Final shared_counter = %d\n", shared_counter);
    pthread_mutex_destroy(&counter_mutex);

    return 0;
}