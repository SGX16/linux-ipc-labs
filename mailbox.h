#ifndef MAILBOX_H
#define MAILBOX_H

#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>

#define MAX_MSG    8        /* 信箱容量：最多容纳 8 封未取邮件 */
#define MSG_SIZE   128      /* 每封邮件正文的最大字节数 */

#define SEM_EMPTY  0        /* 空槽位个数 */
#define SEM_FULL   1        /* 已投递邮件个数 */
#define SEM_MUTEX  2        /* 对信箱缓冲区的互斥访问 */

typedef struct {
    int  head;                       /* 取信位置（队头） */
    int  tail;                       /* 投信位置（队尾） */
    int  count;                      /* 当前邮件数 */
    char body[MAX_MSG][MSG_SIZE];    /* 环形缓冲区 */
} mailbox_t;

int        mb_create(key_t key);
mailbox_t *mb_attach(int shmid);
int        mb_send(int semid, mailbox_t *mb, const char *text);
int        mb_receive(int semid, mailbox_t *mb, char *buf, int size);
int        mb_destroy(int shmid);

int  sem_create(key_t key);
void sem_p(int semid, int idx);
void sem_v(int semid, int idx);
int  sem_remove(int semid);

#endif
