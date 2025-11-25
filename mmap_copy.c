#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("사용법: %s <원본파일> <복사본>\n", argv[0]);
        return 1;
    }

    const char *src = argv[1];
    const char *dst = argv[2];

    /* 1) 원본 파일 열기 */
    int fd_src = open(src, O_RDONLY);
    if (fd_src < 0) {
        perror("open src");
        return 1;
    }

    /* 2) 원본 파일 크기 얻기 */
    struct stat st;
    if (fstat(fd_src, &st) < 0) {
        perror("fstat");
        return 1;
    }
    size_t size = st.st_size;

    /* 3) 원본 파일을 mmap으로 메모리에 매핑 (읽기 전용) */
    void *src_map = mmap(NULL, size, PROT_READ, MAP_PRIVATE, fd_src, 0);
    if (src_map == MAP_FAILED) {
        perror("mmap src");
        return 1;
    }

    /* 4) 새 파일 생성 + 크기 지정 */
    int fd_dst = open(dst, O_RDWR | O_CREAT | O_TRUNC, 0644);
    if (fd_dst < 0) {
        perror("open dst");
        return 1;
    }

    if (ftruncate(fd_dst, size) < 0) {
        perror("ftruncate");
        return 1;
    }

    /* 5) 대상 파일 mmap 매핑 (읽기/쓰기 가능) */
    void *dst_map = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd_dst, 0);
    if (dst_map == MAP_FAILED) {
        perror("mmap dst");
        return 1;
    }

    /* 6) memcpy로 메모리→메모리 복사 */
    memcpy(dst_map, src_map, size);

    /* 7) mmap 해제 + 파일 닫기 */
    munmap(src_map, size);
    munmap(dst_map, size);
    close(fd_src);
    close(fd_dst);

    printf("복사 완료: %s → %s (크기: %ld bytes)\n", src, dst, size);

    return 0;
}

