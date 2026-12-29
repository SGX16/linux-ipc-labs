#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(void) {
    int x = 5;
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork failed");
        return 1;
    } else if (pid > 0) {
        /* 父进程执行 */
        sleep(1);
        x += 30;
        printf("父进程: %d\n", x);
    } else {
        /* 子进程执行 */
        printf("子进程: %d\n", x);
    }
    printf("公用代码: %d\n", x);

    if (pid > 0) {
        wait(NULL);
    }
    return 0;
}
