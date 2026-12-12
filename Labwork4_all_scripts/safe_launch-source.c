#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <signal.h>
#include <fcntl.h>
#include <limits.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <sys/resource.h>

#define MAX_ARGS 64
#define MAX_ARG_LEN 4096
#define MAX_TOTAL_ARGS_LEN (128 * 1024)

/* Явный список разрешённых программ (абсолютные пути или пути-симлинки) */
static const char *allowed_programs[] = {
    "/usr/bin/echo",
    "/bin/echo",
    "/usr/bin/id",
    "/usr/bin/printenv",
    "/bin/cat",
    "/usr/bin/wc",
    "/bin/ls",
    "/usr/bin/head",
    "/bin/sleep",
    NULL
};

static char *allowed_resolved[64];
static int allowed_count = 0;

/* Канонизируем allowlist один раз при старте */
static void init_allowlist(void) {
    for (int i = 0; allowed_programs[i] && allowed_count < 63; i++) {
        char rp[PATH_MAX];
        if (realpath(allowed_programs[i], rp) != NULL) {
            allowed_resolved[allowed_count++] = strdup(rp);
        } else {
            allowed_resolved[allowed_count++] = strdup(allowed_programs[i]);
        }
    }
    allowed_resolved[allowed_count] = NULL;
}

static int is_allowed(const char *canon_path) {
    for (int i = 0; i < allowed_count; i++) {
        if (strcmp(canon_path, allowed_resolved[i]) == 0)
            return 1;
    }
    return 0;
}

/* Проверяем, что файл — ELF-бинарник, а не скрипт с shebang.
   Это исключает обход allowlist через интерпретатор из shebang. */
static int is_elf(const char *path) {
    unsigned char magic[4];
    int fd = open(path, O_RDONLY | O_CLOEXEC);
    if (fd == -1) return 0;
    ssize_t n = read(fd, magic, sizeof(magic));
    close(fd);
    if (n != (ssize_t)sizeof(magic)) return 0;
    return magic[0] == 0x7f && magic[1] == 'E' &&
           magic[2] == 'L' && magic[3] == 'F';
}

static int validate_args(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <program> [args...]\n", argv[0]);
        return -1;
    }

    const char *prog = argv[1];
    if (prog[0] != '/') {
        fprintf(stderr, "safe-launch: program must be an absolute path\n");
        return -1;
    }
    for (const char *p = prog; *p; p++) {
        unsigned char c = (unsigned char)*p;
        if ((c < 0x20 && c != '\t') || c == 0x7f) {
            fprintf(stderr, "safe-launch: program path contains control character 0x%02x\n", c);
            return -1;
        }
    }

    int nargs = argc - 2;
    if (nargs > MAX_ARGS) {
        fprintf(stderr, "safe-launch: too many arguments (max %d)\n", MAX_ARGS);
        return -1;
    }

    size_t total = 0;
    for (int i = 2; i < argc; i++) {
        size_t len = strlen(argv[i]);
        if (len > MAX_ARG_LEN) {
            fprintf(stderr, "safe-launch: argument %d too long (max %d)\n",
                    i - 1, MAX_ARG_LEN);
            return -1;
        }
        total += len;
        if (total > MAX_TOTAL_ARGS_LEN) {
            fprintf(stderr, "safe-launch: total arguments length too large (max %d)\n",
                    MAX_TOTAL_ARGS_LEN);
            return -1;
        }
        for (size_t j = 0; j < len; j++) {
            unsigned char c = (unsigned char)argv[i][j];
            if ((c < 0x20 && c != '\t') || c == 0x7f) {
                fprintf(stderr, "safe-launch: argument %d contains control character 0x%02x\n",
                        i - 1, c);
                return -1;
            }
        }
    }
    return 0;
}

/* Сбрасываем все обработчики сигналов в SIG_DFL и разблокируем все сигналы */
static void reset_signals(void) {
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = SIG_DFL;
    sigemptyset(&sa.sa_mask);
    for (int sig = 1; sig < NSIG; sig++) {
        if (sig == SIGKILL || sig == SIGSTOP) continue;
        sigaction(sig, &sa, NULL);
    }
    sigset_t empty;
    sigemptyset(&empty);
    sigprocmask(SIG_SETMASK, &empty, NULL);
}

/* Закрываем все fd >= 3, унаследованные от вызывающего процесса */
static void close_extra_fds(void) {
    struct rlimit rl;
    long maxfd = 1024;
    if (getrlimit(RLIMIT_NOFILE, &rl) == 0 && rl.rlim_cur != RLIM_INFINITY) {
        maxfd = (long)rl.rlim_cur;
    } else {
        long sc = sysconf(_SC_OPEN_MAX);
        if (sc > 0) maxfd = sc;
    }
    if (maxfd < 0) maxfd = 1024;
    if (maxfd > 65536) maxfd = 65536;
    for (int fd = 3; fd < maxfd; fd++) {
        close(fd);
    }
}

int main(int argc, char *argv[]) {
    if (validate_args(argc, argv) != 0) {
        return 1;
    }

    /* Канонизируем запрошенный путь: убираем "..", симлинки и т.п. */
    char resolved[PATH_MAX];
    if (realpath(argv[1], resolved) == NULL) {
        fprintf(stderr, "safe-launch: cannot resolve program '%s': %s\n",
                argv[1], strerror(errno));
        return 1;
    }

    init_allowlist();

    if (!is_allowed(resolved)) {
        fprintf(stderr, "safe-launch: program not allowed: %s (resolved to %s)\n",
                argv[1], resolved);
        return 1;
    }

    struct stat st;
    if (stat(resolved, &st) == -1) {
        fprintf(stderr, "safe-launch: stat '%s' failed: %s\n",
                resolved, strerror(errno));
        return 1;
    }
    if (!S_ISREG(st.st_mode)) {
        fprintf(stderr, "safe-launch: not a regular file: %s\n", resolved);
        return 1;
    }
    if (access(resolved, X_OK) != 0) {
        fprintf(stderr, "safe-launch: not executable by current user: %s: %s\n",
                resolved, strerror(errno));
        return 1;
    }
    if (st.st_mode & (S_ISUID | S_ISGID)) {
        fprintf(stderr, "safe-launch: refusing setuid/setgid binary: %s\n", resolved);
        return 1;
    }
    if (st.st_mode & (S_IWGRP | S_IWOTH)) {
        fprintf(stderr, "safe-launch: refusing group/world-writable binary: %s\n", resolved);
        return 1;
    }
    if (!is_elf(resolved)) {
        fprintf(stderr, "safe-launch: refusing non-ELF executable (script?): %s\n", resolved);
        return 1;
    }

    /* Формируем argv для дочернего процесса: argv[0] = канонический путь,
       далее — аргументы пользователя как есть. */
    char *child_argv[MAX_ARGS + 2];
    child_argv[0] = resolved;
    for (int i = 2; i < argc; i++) {
        child_argv[i - 1] = argv[i];
    }
    child_argv[argc - 1] = NULL;

    /* Минимальное фиксированное окружение: никакие переменные вызывающего
       процесса (LD_PRELOAD, IFS, EVIL_VAR и т.д.) не наследуются. */
    static char *const child_envp[] = {
        "PATH=/usr/bin:/bin",
        "LANG=C.UTF-8",
        "LC_ALL=C.UTF-8",
        "HOME=/nonexistent",
        "USER=safe-launch",
        "LOGNAME=safe-launch",
        "SHELL=/bin/false",
        NULL
    };

    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        /* === Дочерний процесс === */
        reset_signals();       /* убираем унаследованные игнорирования/маски */
        close_extra_fds();     /* закрываем всё, кроме 0,1,2 */
        execve(resolved, child_argv, child_envp);

        /* Сюда попадаем только при ошибке execve */
        fprintf(stderr, "safe-launch: execve('%s') failed: %s\n",
                resolved, strerror(errno));
        _exit(126);
    }

    /* === Родительский процесс === */
    int status;
    pid_t w;
    do {
        w = waitpid(pid, &status, 0);
    } while (w == -1 && errno == EINTR);

    if (w == -1) {
        perror("waitpid");
        return 1;
    }

    if (WIFEXITED(status)) {
        return WEXITSTATUS(status);
    } else if (WIFSIGNALED(status)) {
        fprintf(stderr, "safe-launch: child killed by signal %d (%s)\n",
                WTERMSIG(status), strsignal(WTERMSIG(status)));
        return 128 + WTERMSIG(status);
    } else {
        fprintf(stderr, "safe-launch: child ended with unexpected status 0x%x\n", status);
        return 1;
    }
}