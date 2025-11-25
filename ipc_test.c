#include <stdio.h>
#include <unistd.h>
#include <string.h>

int main() {
    int fd[2];
    pid_t pid;
    char buf[128];

    // 파이프 생성: fd[0] = read, fd[1] = write
    if (pipe(fd) == -1) {
        perror("pipe");
        return 1;
    }

    pid = fork();

    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        /* 자식 프로세스: fd[0]에서 읽기 */
        close(fd[1]);  // 자식은 write 안 쓰므로 닫기

        int n = read(fd[0], buf, sizeof(buf)-1);
        buf[n] = '\0';

        printf("자식(PID=%d) 받은 메시지: %s\n", getpid(), buf);
        close(fd[0]);
    }
    else {
        /* 부모 프로세스: fd[1]에 쓰기 */
        close(fd[0]);  // 부모는 read 안 쓰므로 닫기

        char msg[] = "Hello Child! 부모가 보낸 메시지입니다.";
        write(fd[1], msg, strlen(msg));

        close(fd[1]);
    }

    return 0;
}

