#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <dirent.h>
#include <ctype.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/stat.h>

/*
 * Проверяет, что строка состоит только из цифр (имя каталога в /proc = PID).
 */
static int is_numeric(const char *s) {
    if (*s == '\0') return 0;
    for (const char *p = s; *p; p++) {
        if (!isdigit((unsigned char)*p)) return 0;
    }
    return 1;
}

/*
 * Читает /proc/<pid>/status и извлекает нужные поля.
 * Возвращает 0 при успехе, -1 если запись недоступна/уже исчезла.
 */
static int read_process_info(pid_t pid,
                             pid_t *ppid_out,
                             char *state_out, size_t state_sz,
                             char *name_out, size_t name_sz,
                             uid_t *uid_out) {
    char path[64];
    snprintf(path, sizeof(path), "/proc/%d/status", (int)pid);

    FILE *f = fopen(path, "r");
    if (!f) {
        /* Процесс мог завершиться между readdir() и fopen(),
           либо нет прав доступа (EACCES/EPERM). */
        return -1;
    }

    char line[512];
    int have_ppid = 0, have_state = 0, have_name = 0, have_uid = 0;

    while (fgets(line, sizeof(line), f)) {
        if (strncmp(line, "Name:", 5) == 0) {
            char *p = line + 5;
            while (*p == ' ' || *p == '\t') p++;
            size_t len = strcspn(p, "\n");
            if (len >= name_sz) len = name_sz - 1;
            memcpy(name_out, p, len);
            name_out[len] = '\0';
            have_name = 1;
        } else if (strncmp(line, "State:", 6) == 0) {
            char *p = line + 6;
            while (*p == ' ' || *p == '\t') p++;
            /* State: R (running)  — берём только букву состояния */
            if (*p) {
                state_out[0] = *p;
                state_out[1] = '\0';
            } else {
                state_out[0] = '?';
                state_out[1] = '\0';
            }
            have_state = 1;
        } else if (strncmp(line, "PPid:", 5) == 0) {
            *ppid_out = (pid_t)atoi(line + 5);
            have_ppid = 1;
        } else if (strncmp(line, "Uid:", 4) == 0) {
            /* Uid: real effective saved fs */
            unsigned int ruid = 0;
            if (sscanf(line + 4, "%u", &ruid) == 1) {
                *uid_out = (uid_t)ruid;
                have_uid = 1;
            }
        }

        if (have_name && have_state && have_ppid && have_uid) break;
    }

    /* Проверяем, не завершился ли процесс, пока мы читали:
       если после чтения /proc/<pid> уже не существует — пропускаем. */
    int rc = 0;
    if (!(have_name && have_state && have_ppid && have_uid)) {
        rc = -1;
    } else {
        /* Дополнительная проверка: каталог всё ещё существует? */
        struct stat st;
        char dir_path[32];
        snprintf(dir_path, sizeof(dir_path), "/proc/%d", (int)pid);
        if (stat(dir_path, &st) != 0) {
            rc = -1; /* процесс исчез */
        }
    }

    fclose(f);
    return rc;
}

int main(void) {
    uid_t my_uid = getuid();

    DIR *proc = opendir("/proc");
    if (!proc) {
        perror("opendir /proc");
        exit(EXIT_FAILURE);
    }

    /* Заголовок в стиле ps */
    printf("%7s %7s %5s %s\n", "PID", "PPID", "STAT", "CMD");

    struct dirent *de;
    while ((de = readdir(proc)) != NULL) {
        if (!is_numeric(de->d_name)) continue;

        pid_t pid = (pid_t)atoi(de->d_name);
        pid_t ppid = 0;
        char state[4] = "?";
        char name[256] = "?";
        uid_t uid = (uid_t)-1;

        if (read_process_info(pid, &ppid, state, sizeof(state),
                              name, sizeof(name), &uid) != 0) {
            /* Процесс завершился между readdir и чтением,
               либо нет доступа — молча пропускаем. */
            continue;
        }

        /* Отбираем только процессы текущего пользователя (real UID) */
        if (uid != my_uid) continue;

        printf("%7d %7d %5s %s\n", (int)pid, (int)ppid, state, name);
    }

    closedir(proc);
    return 0;
}