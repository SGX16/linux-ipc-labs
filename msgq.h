#ifndef MSGQ_H
#define MSGQ_H

#include <sys/types.h>

#define MSG_KEY   4321        /* 两个进程约定的消息队列键值 */
#define MTYPE_A2B 1           /* A 发给 B 的消息类型 */
#define MTYPE_B2A 2           /* B 发给 A 的消息类型 */

struct lab_message {
    long mtype;
    char mtext[128];
};

#endif
