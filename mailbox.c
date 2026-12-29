#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include "mailbox.h"

int mb_create(key_t key)
{
    int shmid = shmget(key, sizeof(mailbox_t), IPC_CREAT | IPC_EXCL | 0600);
    mailbox_t *mb;

    if (shmid == -1) {
        perror("shmget");
        exit(1);
    }
    mb = (mailbox_t *)shmat(shmid, NULL, 0);
    if (mb == (mailbox_t *)-1) {
        perror("shmat");
        exit(1);
    }
    mb->head = mb->tail = mb->count = 0;   /* 初始化为空信箱 */
    shmdt(mb);
    return shmid;
}

mailbox_t *mb_attach(int shmid)
{
    mailbox_t *mb = (mailbox_t *)shmat(shmid, NULL, 0);
    if (mb == (mailbox_t *)-1) {
        perror("shmat");
        exit(1);
    }
    return mb;
}

/* 投递一封邮件：先申请空位，再抢占互斥量，写环形缓冲区 */
int mb_send(int semid, mailbox_t *mb, const char *text)
{
    sem_p(semid, SEM_EMPTY);        /* 信箱满则在此阻塞 */
    sem_p(semid, SEM_MUTEX);        /* 进入临界区 */

    strncpy(mb->body[mb->tail], text, MSG_SIZE - 1);
    mb->body[mb->tail][MSG_SIZE - 1] = '\0';
    mb->tail = (mb->tail + 1) % MAX_MSG;
    mb->count++;

    sem_v(semid, SEM_MUTEX);        /* 退出临界区 */
    sem_v(semid, SEM_FULL);         /* 邮件数加一，唤醒等待的收信者 */
    return 0;
}

/* 取走一封邮件：先等待有邮件，再抢占互斥量，从队头读出 */
int mb_receive(int semid, mailbox_t *mb, char *buf, int size)
{
    sem_p(semid, SEM_FULL);         /* 信箱空则在此阻塞 */
    sem_p(semid, SEM_MUTEX);

    strncpy(buf, mb->body[mb->head], size - 1);
    buf[size - 1] = '\0';
    mb->head = (mb->head + 1) % MAX_MSG;
    mb->count--;

    sem_v(semid, SEM_MUTEX);
    sem_v(semid, SEM_EMPTY);        /* 空位加一，唤醒等待的发信者 */
    return 0;
}

int mb_destroy(int shmid)
{
    return shmctl(shmid, IPC_RMID, NULL);
}
