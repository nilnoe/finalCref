#include <assert.h>
#include <stdio.h>
#include <locale.h>
#include <wchar.h>

int main(void) {
    const char *str = "Gemini im 5 is santa real ?";
    char model[7], name[6]; int age;
    int ret = sscanf(str, "%6s %*s %d %*s %5s %*s", model, &age, name);
    assert(ret == 3);
    printf("model: %s, name: %s, age: %d\n", model, name, age);
    /* parse as follows:
     * %6s：一个最多包含 6 个非空白字符的字符串
     * %*s：跳过不需要的字符串, 不进行存储
     * ' '：匹配所有连续的空白字符
     */
    //------------------------------------------------------------//
    const char *str1 = "6767"; int six_seven;
    sscanf(str1, "%2d", &six_seven);
    printf("%d\n", six_seven);
    const char *str2 = "1279b4sq";
    char s[4];
    sscanf(str2, "%3[0-9]", s);
    puts(s);
    /*
     * %2d：最多读两个字符
     * %3[0-9]：一个最多包含 3 个十进制数字的字符串
     */
    //------------------------------------------------------------//
    setlocale(LC_ALL, ""); // 读取中文要设置locale;
    wchar_t w[3] = {0}; // 全部初始化为0;
    const char *str3 = "你好张三";
    int r = sscanf(str3, "%2lc", w);
    assert(r == 1);
    printf("%ls\n", w);
    /*
    %2lc：读两个字符 存储为宽字符*/
}
