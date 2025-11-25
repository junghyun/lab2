#include <stdio.h>
#include <string.h>
#include <time.h>

double now_sec() {
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    return ts.tv_sec + ts.tv_nsec / 1e9;
}

int main() {
    const char *sentences[] = {
        "hello world",
        "this is a typing test",
        "linux system programming"
    };
    int count = sizeof(sentences) / sizeof(sentences[0]);

    char input[256];
    int total_chars = 0;
    int total_errors = 0;

    printf("=== 타자 연습 프로그램 ===\n");
    printf("세 문장을 순서대로 입력하세요.\n\n");

    double start = now_sec();

    for (int i = 0; i < count; i++) {
        printf("문장 %d: %s\n", i + 1, sentences[i]);
        printf("입력: ");
        
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0';

        int len1 = strlen(sentences[i]);
        int len2 = strlen(input);
        int max = (len1 > len2) ? len1 : len2;

        for (int j = 0; j < max; j++) {
            char c1 = (j < len1) ? sentences[i][j] : '\0';
            char c2 = (j < len2) ? input[j] : '\0';

            if (c1 != c2)
                total_errors++;
        }

        total_chars += len1;
    }

    double end = now_sec();
    double sec = end - start;
    double minutes = sec / 60.0;
    double wpm = total_chars / (minutes > 0 ? minutes : 1);

    printf("\n===== 결과 =====\n");
    printf("총 입력 문자 수: %d\n", total_chars);
    printf("총 오타 수: %d\n", total_errors);
    printf("총 시간: %.2f초\n", sec);
    printf("평균 분당 타수(WPM): %.2f\n", wpm);

    return 0;
}

