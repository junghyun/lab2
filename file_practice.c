#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>      // opendir, readdir
#include <sys/stat.h>    // stat
#include <unistd.h>      // access

// 파일 정보 출력 함수
void print_file_info(const char *filename) {
    struct stat st;

    if (stat(filename, &st) == -1) {
        perror("stat");
        return;
    }

    printf("\n===== 파일 정보: %s =====\n", filename);
    printf("파일 크기: %ld bytes\n", st.st_size);
    printf("inode 번호: %ld\n", st.st_ino);
    printf("UID/GID: %d / %d\n", st.st_uid, st.st_gid);

    printf("파일 종류: ");
    if (S_ISREG(st.st_mode)) printf("일반 파일\n");
    else if (S_ISDIR(st.st_mode)) printf("디렉토리\n");
    else if (S_ISLNK(st.st_mode)) printf("심볼릭 링크\n");
    else if (S_ISCHR(st.st_mode)) printf("문자 장치 파일\n");
    else if (S_ISBLK(st.st_mode)) printf("블록 장치 파일\n");
    else printf("기타\n");
}

// 디렉토리 내 파일/디렉토리 출력
void list_directory(const char *path) {
    DIR *dp;
    struct dirent *ent;

    dp = opendir(path);
    if (dp == NULL) {
        perror("opendir");
        return;
    }

    printf("\n===== 디렉토리 목록: %s =====\n", path);

    while ((ent = readdir(dp)) != NULL) {
        printf("%s\n", ent->d_name);
    }

    closedir(dp);
}

// 파일 읽기
void read_file(const char *filename) {
    FILE *fp = fopen(filename, "r");
    char buf[256];

    if (!fp) {
        perror("fopen");
        return;
    }

    printf("\n===== %s 내용 출력 =====\n", filename);

    while (fgets(buf, sizeof(buf), fp)) {
        printf("%s", buf);
    }

    fclose(fp);
}

// 파일 쓰기
void write_file(const char *filename) {
    FILE *fp = fopen(filename, "w");

    if (!fp) {
        perror("fopen");
        return;
    }

    fprintf(fp, "Hello! 파일 쓰기 테스트입니다.\n");
    fprintf(fp, "이 문장은 file_practice.c에서 작성되었습니다.\n");

    fclose(fp);
    printf("\n'%s' 파일에 내용이 기록되었습니다.\n", filename);
}

// 파일 복사 (바이너리까지 통째로)
void copy_file(const char *src, const char *dst) {
    FILE *fs = fopen(src, "rb");
    FILE *fd = fopen(dst, "wb");
    char buf[1024];
    size_t n;

    if (!fs || !fd) {
        perror("파일 열기 실패");
        return;
    }

    while ((n = fread(buf, 1, sizeof(buf), fs)) > 0) {
        fwrite(buf, 1, n, fd);
    }

    fclose(fs);
    fclose(fd);

    printf("\n파일 복사 완료: %s -> %s\n", src, dst);
}

int main() {
    int choice;
    char fname[256], src[256], dst[256];

    while (1) {
        printf("\n========== 파일/디렉토리 실습 메뉴 ==========\n");
        printf("1. 디렉토리 목록 출력 (ls)\n");
        printf("2. 파일 정보 출력 (stat)\n");
        printf("3. 파일 읽기\n");
        printf("4. 파일 쓰기\n");
        printf("5. 파일 복사\n");
        printf("0. 종료\n");
        printf("선택: ");
        scanf("%d", &choice);
        getchar();  // 개행 제거

        switch(choice) {
            case 1:
                printf("디렉토리 경로 입력: ");
                fgets(fname, sizeof(fname), stdin);
                fname[strcspn(fname, "\n")] = '\0';
                list_directory(fname);
                break;

            case 2:
                printf("파일 이름 입력: ");
                fgets(fname, sizeof(fname), stdin);
                fname[strcspn(fname, "\n")] = '\0';
                print_file_info(fname);
                break;

            case 3:
                printf("읽을 파일 이름 입력: ");
                fgets(fname, sizeof(fname), stdin);
                fname[strcspn(fname, "\n")] = '\0';
                read_file(fname);
                break;

            case 4:
                printf("쓸 파일 이름 입력: ");
                fgets(fname, sizeof(fname), stdin);
                fname[strcspn(fname, "\n")] = '\0';
                write_file(fname);
                break;

            case 5:
                printf("원본 파일(src): ");
                fgets(src, sizeof(src), stdin);
                src[strcspn(src, "\n")] = '\0';

                printf("복사 대상(dst): ");
                fgets(dst, sizeof(dst), stdin);
                dst[strcspn(dst, "\n")] = '\0';

                copy_file(src, dst);
                break;

            case 0:
                printf("종료합니다.\n");
                return 0;

            default:
                printf("잘못된 선택\n");
        }
    }

    return 0;
}

