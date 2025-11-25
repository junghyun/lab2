#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <unistd.h>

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

    int qid = msgget(key, IPC_CREAT | 0666);
    if (qid == -1) {
        perror("msgget");
        return 1;
    }

    printf("DBUS 알림 서버 실행 중... (클라이언트 메시지 대기)\n");

    while (1) {
        struct msgbuf msg;
        ssize_t n = msgrcv(qid, &msg, sizeof(msg.mtext), 1, 0);
        if (n == -1) {
            perror("msgrcv");
            continue;
        }

        msg.mtext[n] = '\0';
        printf("클라이언트로부터 알림 내용 수신: %s\n", msg.mtext);

        // notify-send로 실제 알림 띄우기 (내부적으로 DBUS 사용)
        char cmd[512];
        snprintf(cmd, sizeof(cmd),
                 "notify-send 'Lab2 알림' '%s'", msg.mtext);
        system(cmd);
    }

    return 0;
}

