#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include "mailbox.h"

int main(void)
{
    int shmid = shmget((key_t)1234, 0, 0);
    int semid = semget((key_t)5678, 0, 0);
    mailbox_t *mb = mb_attach(shmid);
    char buf[MSG_SIZE];
    int i;

    for (i = 1; i <= 5; i++) {
        mb_receive(semid, mb, buf, sizeof(buf));  /* 信箱空则阻塞等待 */
        printf("B: receive -> %s\n", buf);
        fflush(stdout);
    }
    shmdt(mb);
    return 0;
}
