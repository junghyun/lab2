#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <stdlib.h>

/* 시그널 핸들러 */
void handler(int signo) {
    printf("자식 프로세스(PID=%d): 시그널 %d 받음 → 종료합니다.\n", getpid(), signo);
    exit(0);
}

int main() {
    signal(SIGTERM, handler);   // SIGTERM 처리 함수 설정

    pid_t pid = fork();

    if (pid < 0) {
        perror("fork 실패");
        return 1;
    }

    if (pid == 0) {
        /* 자식 프로세스 */
        while (1) {
            printf("자식(PID=%d): 실행 중...\n", getpid());
            sleep(1);
        }
    } else {
        /* 부모 프로세스 */
        printf("부모(PID=%d): 자식(PID=%d) 생성\n", getpid(), pid);

        sleep(5);  // 5초 동안 자식이 출력하도록 둠

        printf("부모: 자식에게 SIGTERM 보냄\n");
        kill(pid, SIGTERM);   // 자식 종료

        sleep(1);
        printf("부모 종료\n");
    }

    return 0;
}

