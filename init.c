#include <stdio.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include "mailbox.h"

int main(void)
{
    int shmid = mb_create((key_t)1234);    /* 创建共享内存信箱 */
    int semid = sem_create((key_t)5678);   /* 创建三个信号量 */

    printf("mailbox created: shmid=%d semid=%d\n", shmid, semid);
    return 0;
}
