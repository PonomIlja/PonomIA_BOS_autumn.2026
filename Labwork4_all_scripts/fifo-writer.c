#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <signal.h>
#include <sys/stat.h>

#define FIFO_PATH "/tmp/demo.fifo"
#define NMSG      5

int main(void)
{
    /* Игнорируем SIGPIPE: если читатель уйдёт, write() вернёт EPIPE,
     * а не убьёт процесс сигналом. */
    signal(SIGPIPE, SIG_IGN);

    /* Создаём FIFO с правами 0600 (rw-------): только владелец.
     * Если FIFO уже существует — mkfifo вернёт EEXIST, это нормально. */
    if (mkfifo(FIFO_PATH, 0600) == -1 && errno != EEXIST) {
        perror("mkfifo");
        return 1;
    }

    /* На случай, если FIFO уже был создан с другими правами, —
     * явно выставим 0600. */
    if (chmod(FIFO_PATH, 0600) == -1) {
        perror("chmod");
        return 1;
    }

    printf("writer: opening %s for writing (may block until reader appears)...\n",
           FIFO_PATH);
    fflush(stdout);

    /* open() на запись БЛОКИРУЕТСЯ, пока не появится читатель.
     * O_WRONLY — только запись. */
    int fd = open(FIFO_PATH, O_WRONLY);
    if (fd == -1) {
        perror("writer: open");
        return 1;
    }

    printf("writer: reader connected, fd=%d\n", fd);
    fflush(stdout);

    char line[128];
    for (int i = 1; i <= NMSG; i++) {
        int n = snprintf(line, sizeof(line), "message #%d\n", i);

        /* write() может записать меньше, чем просили — дозаписываем в цикле. */
        ssize_t written = 0;
        while (written < n) {
            ssize_t w = write(fd, line + written, (size_t)(n - written));
            if (w == -1) {
                if (errno == EINTR) continue;          /* прервано сигналом — повтор */
                perror("writer: write");
                close(fd);
                return 1;
            }
            if (w == 0) {                              /* маловероятно для FIFO */
                fprintf(stderr, "writer: write returned 0\n");
                close(fd);
                return 1;
            }
            written += w;
        }
        printf("writer: sent: %.*s", (int)(n - 1), line);   /* без '\n' — добавим свой */
        fflush(stdout);
        usleep(200000);
    }

    /* Закрытие писателя = EOF для читателя. */
    if (close(fd) == -1) {
        perror("writer: close");
        return 1;
    }
    printf("writer: done, closed. EOF sent.\n");
    return 0;
}