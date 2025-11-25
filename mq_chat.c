#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>

struct msgbuf {
    long mtype;
    char mtext[256];
};

int main() {
    key_t key = ftok(".", 1234);
    int qid = msgget(key, IPC_CREAT | 0666);
    pid_t pid = fork();

    struct msgbuf msg;

    if (pid == 0) {
        /* 자식: 부모 → 자식 (mtype=1) 읽고, 자식 → 부모 (mtype=2) 송신 */
        while (1) {
            // 부모가 보낸 메시지 받기
            msgrcv(qid, &msg, sizeof(msg.mtext), 1, 0);
            printf("[부모] %s\n", msg.mtext);

            // 자식이 보낼 메시지 입력
            printf("자식> ");
            fgets(msg.mtext, sizeof(msg.mtext), stdin);
            msg.mtype = 2;
            msgsnd(qid, &msg, strlen(msg.mtext) + 1, 0);
        }
    }
    else {
        /* 부모: 부모 → 자식 (mtype=1) 송신, 자식 → 부모 (mtype=2) 수신 */
        while (1) {
            // 부모가 보낼 메시지 입력
            printf("부모> ");
            fgets(msg.mtext, sizeof(msg.mtext), stdin);
            msg.mtype = 1;
            msgsnd(qid, &msg, strlen(msg.mtext) + 1, 0);

            // 자식이 보낸 메시지 받기
            msgrcv(qid, &msg, sizeof(msg.mtext), 2, 0);
            printf("[자식] %s\n", msg.mtext);
        }
    }

    return 0;
}

