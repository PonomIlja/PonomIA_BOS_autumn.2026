#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>
#include <errno.h>

/* Флаги, изменяемые ТОЛЬКО в обработчиках.
 * volatile — чтобы компилятор не кэшировал значение в регистре,
 * sig_atomic_t — гарантирует атомарность чтения/записи относительно сигнала. */
static volatile sig_atomic_t got_usr1  = 0;   /* счётчик SIGUSR1 (накопительный) */
static volatile sig_atomic_t got_term  = 0;   /* флаг SIGTERM: пора завершаться */

static void on_sigusr1(int signo)
{
    (void)signo;
    got_usr1 = 1;      /* только выставляем флаг — никакого printf! */
}

static void on_sigterm(int signo)
{
    (void)signo;
    got_term = 1;      /* только выставляем флаг */
}

int main(void)
{
    struct sigaction sa;

    /* --- SIGUSR1: обработчик, SA_RESTART чтобы прерванные вызовы перезапускались --- */
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = on_sigusr1;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART;
    if (sigaction(SIGUSR1, &sa, NULL) == -1) {
        perror("sigaction SIGUSR1");
        return 1;
    }

    /* --- SIGTERM: обработчик, SA_RESTART --- */
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = on_sigterm;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART;
    if (sigaction(SIGTERM, &sa, NULL) == -1) {
        perror("sigaction SIGTERM");
        return 1;
    }

    printf("signalwatch: pid=%d, waiting for SIGUSR1/SIGTERM\n", (int)getpid());
    fflush(stdout);

    unsigned long usr1_count = 0;

    /* --- Главный цикл: вся "тяжёлая" работа — здесь, вне обработчиков --- */
    while (!got_term) {
        if (got_usr1) {
            got_usr1 = 0;                 /* сброс флага */
            usr1_count++;
            printf("signalwatch: got SIGUSR1 (total=%lu)\n", usr1_count);
            fflush(stdout);
        }
        pause();   /* спим до следующего сигнала; SA_RESTART не мешает pause() */
    }

    /* --- Корректное завершение: освобождение ресурсов ВНЕ обработчика --- */
    printf("signalwatch: got SIGTERM, cleaning up...\n");
    fflush(stdout);

    /* ... здесь закрыли бы файлы, сокеты, сняли блокировки, дописали логи ... */
    sleep(1);   /* имитация «освобождения ресурсов» */

    printf("signalwatch: bye (SIGUSR1 received %lu times)\n", usr1_count);
    return 0;
}