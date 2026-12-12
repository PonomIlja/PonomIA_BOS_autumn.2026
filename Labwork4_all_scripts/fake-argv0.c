#include <stdio.h>
#include <unistd.h>
int main(void) {
    printf("This is harmless test program. PID=%d\n", getpid());
    printf("My argv[0] was: %s\n", program_invocation_name ? program_invocation_name : "(null)");
    sleep(60);
    return 0;
}