#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>

#define NSTR 5

int main(void)
{
    int fd[2];          /* fd[0] — читающий конец, fd[1] — пишущий конец */
    pid_t pid;

    if (pipe(fd) == -1) {
        perror("pipe");
        return 1;
    }

    pid = fork();
    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        /* ================= ПОТОМОК: ПИСАТЕЛЬ ================= */
        close(fd[0]);                 /* читающий конец не нужен — закрываем! */

        char line[128];
        for (int i = 1; i <= NSTR; i++) {
            int n = snprintf(line, sizeof(line), "message #%d from child (pid=%d)\n",
                             i, (int)getpid());
            ssize_t w = write(fd[1], line, (size_t)n);
            if (w == -1) {
                perror("child: write");
                close(fd[1]);
                _exit(1);
            }
            /* имитация работы */
            usleep(100000);           /* 0.1 c между строками */
        }

        close(fd[1]);                 /* ЗАКРЫТИЕ писателя = EOF для читателя */
        _exit(0);
    }

    /* ================= РОДИТЕЛЬ: ЧИТАТЕЛЬ ================= */
    close(fd[1]);                     /* пишущий конец не нужен — закрываем! */

    char buf[4096];
    ssize_t n;
    unsigned long total_bytes = 0;
    int lines = 0;
    char carry[4096];
    size_t carry_len = 0;

    /* Читаем, пока не получим EOF (read вернёт 0) */
    while ((n = read(fd[0], buf, sizeof(buf))) > 0) {
        total_bytes += (unsigned long)n;

        /* Считаем строки, аккуратно склеивая «хвосты» между read() */
        size_t off = 0;
        while (off < (size_t)n) {
            /* ищем '\n' в buf[off..n) */
            char *nl = memchr(buf + off, '\n', (size_t)n - off);
            if (nl) {
                size_t seg = (size_t)(nl - (buf + off));
                /* carry + seg — одна полная строка */
                printf("parent got line %d: %.*s%.*s\n",
                       ++lines, (int)carry_len, carry, (int)seg, buf + off);
                carry_len = 0;
                off += seg + 1;
            } else {
                /* хвост без '\n' — сохраняем до следующего read */
                size_t seg = (size_t)n - off;
                if (carry_len + seg <= sizeof(carry)) {
                    memcpy(carry + carry_len, buf + off, seg);
                    carry_len += seg;
                }
                off = (size_t)n;
            }
        }
    }

    if (n == -1) {
        perror("parent: read");
    }

    close(fd[0]);                     /* закрываем читающий конец */

    /* Дожидаемся потомка */
    int status;
    pid_t w = waitpid(pid, &status, 0);
    if (w == -1) {
        perror("waitpid");
        return 1;
    }

    if (WIFEXITED(status))
        printf("parent: child %d exited with code %d\n",
               (int)w, WEXITSTATUS(status));
    else if (WIFSIGNALED(status))
        printf("parent: child %d killed by signal %d\n",
               (int)w, WTERMSIG(status));

    printf("parent: EOF reached, total_bytes=%lu, lines=%d\n",
           total_bytes, lines);

    /* Если что-то осталось без '\n' — вывести отдельно */
    if (carry_len > 0)
        printf("parent: trailing partial line: %.*s\n", (int)carry_len, carry);

    return 0;
}