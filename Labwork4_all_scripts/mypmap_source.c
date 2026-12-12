#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <ctype.h>
#include <sys/types.h>
#include <sys/stat.h>

/*
 * Формат строки /proc/<pid>/maps:
 *   start-end perms offset dev inode pathname
 * Пример:
 *   7f8e4c000000-7f8e4c021000 r-xp 00000000 08:01 1234567 /usr/lib/libc.so.6
 *   start-end perms offset dev inode [heap]
 *   start-end perms offset dev inode            (анонимная область без имени)
 */

/* Права, которые пользователь передал для фильтрации (битовая маска) */
#define P_R 0x1
#define P_W 0x2
#define P_X 0x4
#define P_S 0x8   /* 's' — shared, 'p' — private; фильтр по shared */

static int parse_perms_filter(const char *s, int *mask_out, int *exact_out) {
    int mask = 0;
    *exact_out = 0;
    if (!s || !*s) return 0;

    /* Поддерживаем префикс "=" для точного совпадения набора прав,
       например "=rw" означает ровно rw-, а не "содержит r и w". */
    if (*s == '=') { *exact_out = 1; s++; }

    for (; *s; s++) {
        switch (*s) {
            case 'r': case 'R': mask |= P_R; break;
            case 'w': case 'W': mask |= P_W; break;
            case 'x': case 'X': mask |= P_X; break;
            case 's': case 'S': mask |= P_S; break;
            case '-': break; /* допускаем "r-x" как в ps/pmap */
            default:
                fprintf(stderr, "mypmap: invalid permission char '%c' in filter\n", *s);
                return -1;
        }
    }
    *mask_out = mask;
    return 0;
}

static int perms_to_mask(const char *perms) {
    /* perms — 4 символа: r w x s/p */
    int m = 0;
    if (perms[0] == 'r') m |= P_R;
    if (perms[1] == 'w') m |= P_W;
    if (perms[2] == 'x') m |= P_X;
    if (perms[3] == 's') m |= P_S;
    return m;
}

static int mask_matches(int area_mask, int filter_mask, int exact) {
    if (filter_mask == 0) return 1;
    if (exact) return area_mask == filter_mask;
    return (area_mask & filter_mask) == filter_mask;
}

static void format_size(unsigned long long bytes, char *buf, size_t bufsz) {
    const char *units[] = {"B", "K", "M", "G", "T"};
    double v = (double)bytes;
    int u = 0;
    while (v >= 1024.0 && u < 4) { v /= 1024.0; u++; }
    if (u == 0)
        snprintf(buf, bufsz, "%llu%s", bytes, units[u]);
    else
        snprintf(buf, bufsz, "%.1f%s", v, units[u]);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <pid> [-p perms]\n", argv[0]);
        fprintf(stderr, "  perms: r, w, x, s (shared), комбинации: r-x, rw, =rw и т.п.\n");
        fprintf(stderr, "  примеры: %s 1234 -p r-x\n", argv[0]);
        fprintf(stderr, "           %s 1234 -p =rw\n", argv[0]);
        return 1;
    }

    errno = 0;
    char *endptr = NULL;
    long pid_long = strtol(argv[1], &endptr, 10);
    if (errno != 0 || endptr == argv[1] || *endptr != '\0' || pid_long <= 0) {
        fprintf(stderr, "mypmap: invalid PID '%s'\n", argv[1]);
        return 1;
    }
    pid_t pid = (pid_t)pid_long;

    /* Разбор необязательного флага -p */
    int filter_mask = 0, exact = 0;
    for (int i = 2; i < argc; i++) {
        if (strcmp(argv[i], "-p") == 0 && i + 1 < argc) {
            if (parse_perms_filter(argv[i + 1], &filter_mask, &exact) != 0)
                return 1;
            i++;
        } else {
            fprintf(stderr, "mypmap: unknown option '%s'\n", argv[i]);
            return 1;
        }
    }

    /* Проверка существования процесса */
    char proc_dir[64];
    snprintf(proc_dir, sizeof(proc_dir), "/proc/%d", (int)pid);
    struct stat st;
    if (stat(proc_dir, &st) != 0) {
        if (errno == ENOENT)
            fprintf(stderr, "mypmap: process %d does not exist\n", (int)pid);
        else if (errno == EACCES || errno == EPERM)
            fprintf(stderr, "mypmap: permission denied for /proc/%d\n", (int)pid);
        else
            fprintf(stderr, "mypmap: stat %s: %s\n", proc_dir, strerror(errno));
        return 1;
    }

    char maps_path[80];
    snprintf(maps_path, sizeof(maps_path), "/proc/%d/maps", (int)pid);

    FILE *f = fopen(maps_path, "r");
    if (!f) {
        if (errno == EACCES || errno == EPERM)
            fprintf(stderr, "mypmap: permission denied reading %s "
                    "(try as owner/root; /proc may be mounted with hidepid)\n",
                    maps_path);
        else if (errno == ENOENT)
            fprintf(stderr, "mypmap: process %d exited before maps could be opened\n",
                    (int)pid);
        else
            fprintf(stderr, "mypmap: fopen %s: %s\n", maps_path, strerror(errno));
        return 1;
    }

    printf("PID %d\n", (int)pid);
    if (filter_mask)
        printf("Filter: perms %s 0x%x (exact=%d)\n",
               argv[2] ? argv[2] : "", filter_mask, exact);

    /* Заголовок в стиле pmap */
    printf("%-17s %-17s %10s %-6s %s\n",
           "Start", "End", "Size", "Perms", "Mapping");

    unsigned long long total_bytes = 0;
    unsigned long long matched_bytes = 0;
    unsigned long long areas = 0, matched_areas = 0;

    char line[4096];
    int read_error = 0;

    while (fgets(line, sizeof(line), f)) {
        /* Ожидаем минимум: start-end perms ... ; путь опционален */
        unsigned long start = 0, end = 0;
        char perms[8] = {0};
        int n = sscanf(line, "%lx-%lx %7s", &start, &end, perms);
        if (n < 3) continue; /* неожидаемая строка — пропускаем */

        /* Имя файла: всё после 5-го поля (offset dev inode).
           Проще: найти 5-й пробел и взять остаток, обрезав '\n'. */
        char *p = line;
        int fields = 0;
        while (*p && fields < 5) {
            while (*p && *p != ' ') p++;
            if (*p == ' ') { p++; fields++; }
        }
        /* p теперь указывает на начало 6-го поля (pathname) или на '\0' */
        char *path = p;
        size_t plen = strcspn(path, "\n");
        path[plen] = '\0';
        /* Иногда путь начинается с пробелов (выравнивание) — обрежем */
        while (*path == ' ') path++;

        unsigned long long size = (unsigned long long)(end - start);
        int area_mask = perms_to_mask(perms);

        total_bytes += size;
        areas++;

        if (!mask_matches(area_mask, filter_mask, exact))
            continue;

        matched_bytes += size;
        matched_areas++;

        char size_h[32];
        format_size(size, size_h, sizeof(size_h));

        printf("%08lx-%08lx %10s %-6s %s\n",
               start, end, size_h, perms,
               *path ? path : "[anonymous]");
    }

    if (ferror(f)) {
        read_error = 1;
        fprintf(stderr, "mypmap: error while reading %s: %s\n",
                maps_path, strerror(errno));
    }
    fclose(f);

    /* Проверяем, не завершился ли процесс во время чтения */
    if (stat(proc_dir, &st) != 0 && errno == ENOENT) {
        fprintf(stderr, "mypmap: process %d exited during reading; "
                "output may be incomplete\n", (int)pid);
        read_error = 1;
    }

    char tot_h[32], mat_h[32];
    format_size(total_bytes, tot_h, sizeof(tot_h));
    format_size(matched_bytes, mat_h, sizeof(mat_h));

    printf("\n");
    if (filter_mask) {
        printf("Total: %llu areas, %llu bytes (%s)\n",
               areas, total_bytes, tot_h);
        printf("Matched: %llu areas, %llu bytes (%s)\n",
               matched_areas, matched_bytes, mat_h);
    } else {
        printf("Total: %llu areas, %llu bytes (%s)\n",
               areas, total_bytes, tot_h);
    }

    return read_error ? 2 : 0;
}