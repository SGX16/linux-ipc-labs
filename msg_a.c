#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include "msgq.h"

int main(void)
{
    int qid = msgget((key_t)MSG_KEY, IPC_CREAT | 0600);
    if (qid == -1) { perror("msgget"); return 1; }
    struct lab_message msg = {0};

    /* 先发后收：把问候发给 B */
    msg.mtype = MTYPE_A2B;
    strcpy(msg.mtext, "Hello B, I am A");
    if (msgsnd(qid, &msg, strlen(msg.mtext) + 1, 0) == -1) { perror("msgsnd"); return 1; }
    printf("A: send to B -> %s\n", msg.mtext);

    /* 阻塞等待 B 的回信，只接收类型 2 的消息 */
    if (msgrcv(qid, &msg, sizeof(msg.mtext) - 1, MTYPE_B2A, 0) == -1) { perror("msgrcv"); return 1; }
    printf("A: received from B -> %s\n", msg.mtext);

    return 0;
}
