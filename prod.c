#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include "mailbox.h"

int main(void)
{
    int shmid = shmget((key_t)1234, 0, 0);   /* 取已创建的信箱 */
    int semid = semget((key_t)5678, 0, 0);   /* 取已创建的信号量 */
    mailbox_t *mb = mb_attach(shmid);
    char buf[MSG_SIZE];
    int i;

    for (i = 1; i <= 5; i++) {
        snprintf(buf, sizeof(buf), "message %d from A", i);
        mb_send(semid, mb, buf);             /* 可能因信箱满而阻塞 */
        printf("send -> %s\n", buf);
        fflush(stdout);
    }
    shmdt(mb);
    return 0;
}
