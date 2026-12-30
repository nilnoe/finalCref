#include <stdio.h>

int main(void) {
    printf("this print in the console\n");
    FILE *fp = freopen("./log.txt", "w+", stdout); // `freopen`常用于重定向标准输出
    for (int i = 0; i < 5; ++i) {
        printf("number: %d\n", i);
    }
    printf("this append in the log.txt\n");
    // you can't do this below:
    fclose(fp); // it closes `stdout`
    printf("nothing happens\n"); // undefined behavior
}
