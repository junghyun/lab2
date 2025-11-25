#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

void scan(const char *path) {
    DIR *dp;
    struct dirent *ent;
    struct stat st;
    char full[512];

    printf("\n%s:\n", path);

    dp = opendir(path);
    if (dp == NULL) {
        perror("opendir");
        return;
    }

    /* 1) 현재 디렉토리 항목 출력 */
    while ((ent = readdir(dp)) != NULL) {
        if (strcmp(ent->d_name, ".") == 0 || strcmp(ent->d_name, "..") == 0)
            continue;
        printf("%s  ", ent->d_name);
    }
    rewinddir(dp);
    printf("\n");

    /* 2) 하위 디렉토리는 재귀적으로 방문 */
    while ((ent = readdir(dp)) != NULL) {
        if (strcmp(ent->d_name, ".") == 0 || strcmp(ent->d_name, "..") == 0)
            continue;

        snprintf(full, sizeof(full), "%s/%s", path, ent->d_name);

        /* 파일 정보 읽어서 디렉토리인지 확인 */
        if (stat(full, &st) == -1) continue;

        if (S_ISDIR(st.st_mode)) {
            scan(full);   // 재귀 호출
        }
    }

    closedir(dp);
}

int main(int argc, char *argv[]) {
    const char *start = ".";
    if (argc == 2)
        start = argv[1];

    scan(start);
    return 0;
}

