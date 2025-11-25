#include <stdio.h>
#include <unistd.h>
#include <string.h>

int main() {
    int p1[2]; // 부모 → 자식
    int p2[2]; // 자식 → 부모
    pipe(p1);
    pipe(p2);

    pid_t pid = fork();
    char buf[256];

    if (pid == 0) {
        /* 자식 프로세스 */
        close(p1[1]); // p1 write 닫기
        close(p2[0]); // p2 read 닫기

        while (1) {
            // 부모가 보낸 메시지 읽기
            int n = read(p1[0], buf, sizeof(buf)-1);
            if (n <= 0) break;
            buf[n] = '\0';
            printf("[부모] %s\n", buf);

            // 자식 메시지 입력 후 부모에게 전송
            printf("자식> ");
            fgets(buf, sizeof(buf), stdin);
            write(p2[1], buf, strlen(buf));
        }

        close(p1[0]);
        close(p2[1]);
    }
    else {
        /* 부모 프로세스 */
        close(p1[0]); // p1 read 닫기
        close(p2[1]); // p2 write 닫기

        while (1) {
            // 부모 메시지 입력 → 자식에게 전송
            printf("부모> ");
            fgets(buf, sizeof(buf), stdin);
            write(p1[1], buf, strlen(buf));

            // 자식이 보낸 메시지 읽기
            int n = read(p2[0], buf, sizeof(buf)-1);
            if (n <= 0) break;
            buf[n] = '\0';
            printf("[자식] %s\n", buf);
        }

        close(p1[1]);
        close(p2[0]);
    }

    return 0;
}

