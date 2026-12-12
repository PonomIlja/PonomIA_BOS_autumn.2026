#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int main(void)
{
    pid_t pid  = getpid();
    pid_t ppid = getppid();
    uid_t ruid = getuid();   /* реальный UID  */
    uid_t euid = geteuid();  /* эффективный UID */

    printf("PID  = %d\n", (int)pid);
    printf("PPID = %d\n", (int)ppid);
    printf("RUID = %d\n", (int)ruid);
    printf("EUID = %d\n", (int)euid);

    sleep(300);

    return 0;
}