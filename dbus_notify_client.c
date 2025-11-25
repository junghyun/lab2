#include <stdio.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>

struct msgbuf {
    long mtype;
    char mtext[256];
};

int main() {
    key_t key = ftok(".", 5678);
    if (key == -1) {
        perror("ftok");
        return 1;
    }

    int qid = msgget(key, 0666);
    if (qid == -1) {
        perror("msgget");
        return 1;
    }

    struct msgbuf msg;
    msg.mtype = 1;

    printf("보낼 알림 내용 입력: ");
    if (!fgets(msg.mtext, sizeof(msg.mtext), stdin)) {
        printf("입력 오류\n");
        return 1;
    }
    msg.mtext[strcspn(msg.mtext, "\n")] = '\0';

    if (msgsnd(qid, &msg, strlen(msg.mtext), 0) == -1) {
        perror("msgsnd");
        return 1;
    }

    printf("알림 내용 전송 완료.\n");

    return 0;
}

