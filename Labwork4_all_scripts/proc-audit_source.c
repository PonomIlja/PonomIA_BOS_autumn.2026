#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <limits.h>
#include <sys/stat.h>

static void read_file(const char *path, char *buf, size_t bufsz) {
    FILE *f = fopen(path, "r");
    if (!f) { snprintf(buf, bufsz, "[error: %s]", strerror(errno)); return; }
    size_t n = fread(buf, 1, bufsz - 1, f);
    buf[n] = '\0';
    /* Обрезаем trailing newline для cmdline/comm */
    while (n > 0 && (buf[n-1] == '\n' || buf[n-1] == '\0')) buf[--n] = '\0';
    fclose(f);
}

/* cmdline содержит аргументы через '\0' — заменяем на пробелы для читаемости */
static void cmdline_to_display(char *buf) {
    for (char *p = buf; *p; p++) {
        /* уже прочитано как строка до первого '\0', нужно перечитать сырые данные */
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) { fprintf(stderr, "Usage: %s <pid>\n", argv[0]); return 1; }
    pid_t pid = atoi(argv[1]);
    if (pid <= 0) { fprintf(stderr, "Invalid PID\n"); return 1; }

    char path[64], buf[4096];
    char exe_path[PATH_MAX] = "?";
    char comm[256] = "?";
    char cmdline_display[4096] = "?";

    /* 1. exe — фактический файл */
    snprintf(path, sizeof(path), "/proc/%d/exe", pid);
    ssize_t len = readlink(path, exe_path, sizeof(exe_path) - 1);
    if (len == -1) {
        if (errno == ENOENT) snprintf(exe_path, sizeof(exe_path), "[process gone]");
        else if (errno == EACCES) snprintf(exe_path, sizeof(exe_path), "[permission denied]");
        else snprintf(exe_path, sizeof(exe_path), "[error: %s]", strerror(errno));
    } else {
        exe_path[len] = '\0';
    }

    /* 2. comm — имя задачи (может быть изменено) */
    snprintf(path, sizeof(path), "/proc/%d/comm", pid);
    read_file(path, comm, sizeof(comm));

    /* 3. cmdline — аргументы (argv[0] подконтролен) */
    snprintf(path, sizeof(path), "/proc/%d/cmdline", pid);
    FILE *f = fopen(path, "rb");
    if (f) {
        size_t n = fread(buf, 1, sizeof(buf) - 1, f);
        fclose(f);
        buf[n] = '\0';
        /* Заменяем NUL-разделители на пробелы для отображения */
        for (size_t i = 0; i < n; i++) if (buf[i] == '\0') buf[i] = ' ';
        snprintf(cmdline_display, sizeof(cmdline_display), "%s", buf);
    } else {
        snprintf(cmdline_display, sizeof(cmdline_display), "[error: %s]", strerror(errno));
    }

    printf("PID %d\n", pid);
    printf("  exe    (фактический файл): %s\n", exe_path);
    printf("  comm   (имя задачи):       %s\n", comm);
    printf("  cmdline(аргументы):        %s\n", cmdline_display);

    /* Проверка согласованности */
    const char *base = strrchr(exe_path, '/');
    base = base ? base + 1 : exe_path;
    printf("\n  Вердикт: ");
    if (strcmp(comm, base) != 0 && strcmp(exe_path, "[process gone]") != 0
        && exe_path[0] != '[') {
        printf("comm не совпадает с basename(exe) — возможна маскировка\n");
    } else {
        printf("comm совпадает с basename(exe)\n");
    }

    /* Сравнение argv[0] из cmdline с basename(exe) */
    if (cmdline_display[0] != '[') {
        char argv0[512] = {0};
        sscanf(cmdline_display, "%511s", argv0);
        const char *a0base = strrchr(argv0, '/');
        a0base = a0base ? a0base + 1 : argv0;
        if (exe_path[0] != '[' && strcmp(a0base, base) != 0) {
            printf("  argv[0] ('%s') не совпадает с фактическим файлом ('%s') — "
                   "классическая маскировка через argv[0]\n", argv0, base);
        }
    }

    return 0;
}