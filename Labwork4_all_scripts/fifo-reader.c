#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/stat.h>

#define FIFO_PATH "/tmp/demo.fifo"

int main(void)
{
    /* Проверим, что FIFO вообще существует (его создаёт писатель).
     * Если нет — подскажем пользователю. */
    struct stat st;
    if (stat(FIFO_PATH, &st) == -1) {
        perror("reader: stat (FIFO не создан? запустите fifo-writer)");
        return 1;
    }
    if (!S_ISFIFO(st.st_mode)) {
        fprintf(stderr, "reader: %s exists but is not a FIFO\n", FIFO_PATH);
        return 1;
    }

    printf("reader: opening %s for reading (may block until writer appears)...\n",
           FIFO_PATH);
    fflush(stdout);

    /* open() на чтение БЛОКИРУЕТСЯ, пока не появится писатель. */
    int fd = open(FIFO_PATH, O_RDONLY);
    if (fd == -1) {
        perror("reader: open");
        return 1;
    }

    printf("reader: writer connected, fd=%d\n", fd);
    fflush(stdout);

    char buf[4096];
    char carry[4096];
    size_t carry_len = 0;
    ssize_t n;
    unsigned long total = 0;
    int lines = 0;
    int read_error = 0;

    /* read() == 0 → EOF (все писатели закрыли канал). */
    while ((n = read(fd, buf, sizeof(buf))) > 0) {
        total += (unsigned long)n;

        /* Режем поток на строки, склеивая «хвосты» между read(). */
        size_t off = 0;
        while (off < (size_t)n) {
            char *nl = memchr(buf + off, '\n', (size_t)n - off);
            if (nl) {
                size_t seg = (size_t)(nl - (buf + off));
                printf("reader: line %d: %.*s%.*s\n",
                       ++lines, (int)carry_len, carry, (int)seg, buf + off);
                carry_len = 0;
                off += seg + 1;
            } else {
                size_t seg = (size_t)n - off;
                if (carry_len + seg <= sizeof(carry)) {
                    memcpy(carry + carry_len, buf + off, seg);
                    carry_len += seg;
                } else {
                    fprintf(stderr, "reader: carry buffer overflow, dropping data\n");
                    carry_len = 0;
                }
                off = (size_t)n;
            }
        }
    }

    if (n == -1) {
        perror("reader: read");
        read_error = 1;
    } else {
        printf("reader: EOF reached (read returned 0)\n");
    }

    if (carry_len > 0)
        printf("reader: trailing partial line: %.*s\n", (int)carry_len, carry);

    printf("reader: total_bytes=%lu, lines=%d\n", total, lines);

    if (close(fd) == -1) {
        perror("reader: close");
        return 1;
    }

    return read_error ? 1 : 0;
}