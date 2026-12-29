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

    /* 先收后发：收到 A 的问候后再回应 */
    if (msgrcv(qid, &msg, sizeof(msg.mtext) - 1, MTYPE_A2B, 0) == -1) { perror("msgrcv"); return 1; }
    printf("B: received from A -> %s\n", msg.mtext);

    msg.mtype = MTYPE_B2A;
    strcpy(msg.mtext, "Hello A, I am B");
    if (msgsnd(qid, &msg, strlen(msg.mtext) + 1, 0) == -1) { perror("msgsnd"); return 1; }
    printf("B: send to A -> %s\n", msg.mtext);

    return 0;
}
