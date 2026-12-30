#include <stdio.h>

int main(void) {
    int c = getchar(); // 获取第一个字符用于判断
    ungetc(c, stdin); // 再把该字符还回 `stdin`
    if (c >= '0' && c <= '9') {
        int n;
        if (scanf("%d", &n) == 1) {
            printf("digit: %d\n", n);
        }
    } else {
        char word[32];
        if (scanf("%31s", word) == 1) {
            printf("word: %s\n", word);
        }
    }
}
