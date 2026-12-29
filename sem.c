#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include "mailbox.h"

/* Linux 下 semctl 的第 4 个参数需要由用户提供联合体定义 */
union semun {
    int              val;
    struct semid_ds *buf;
    unsigned short  *array;
};

int sem_create(key_t key)
{
    int semid = semget(key, 3, IPC_CREAT | IPC_EXCL | 0600);
    union semun arg;

    if (semid == -1) {
        perror("semget");
        exit(1);
    }
    arg.val = MAX_MSG;          /* 初始有 MAX_MSG 个空位 */
    semctl(semid, SEM_EMPTY, SETVAL, arg);
    arg.val = 0;                /* 初始没有邮件 */
    semctl(semid, SEM_FULL, SETVAL, arg);
    arg.val = 1;                /* 互斥量初值为 1 */
    semctl(semid, SEM_MUTEX, SETVAL, arg);
    return semid;
}

void sem_p(int semid, int idx)
{
    struct sembuf op = { idx, -1, 0 };   /* 申请一个资源 */
    if (semop(semid, &op, 1) == -1) {
        perror("semop P");
        exit(1);
    }
}

void sem_v(int semid, int idx)
{
    struct sembuf op = { idx, 1, 0 };    /* 释放一个资源 */
    if (semop(semid, &op, 1) == -1) {
        perror("semop V");
        exit(1);
    }
}

int sem_remove(int semid)
{
    return semctl(semid, 0, IPC_RMID, 0);
}
