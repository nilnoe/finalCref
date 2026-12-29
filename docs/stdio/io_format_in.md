# scanf, fscanf, sscanf <Badge type="info" text="ISO C"/>
::: info overview
- scan formatted: 从标准输入`stdin`读取数据
- file scan formatted: 从文件流`stream`读取数据
- string scan formatted: 从以空字符`\0`结尾的字符串缓冲区读取数据
:::
## Header file
Defined in header `<stdio.h>`

## Syntax
since `c99`:
```c
int scanf( const char* restrict format, ... );
```
```c
int fscanf( FILE* restrict stream, const char* restrict format, ... );
```
```c
int sscanf( const char* restrict buffer, const char* restrict format, ... );
```

## Parameters
| Type | Parameter | Description |
| --- | --- | --- |
| `const char *restrict` | `format` | 指向以空字符`\0`结尾的字符串的指针，用于指定读取输入的方式 |
| `FILE* restrict` | `stream` | 从中读取数据的输入文件流 |
| `char* restrict` | `buffer` | 指向以空字符`\0`结尾的字符缓冲区的指针，从中读取数据 |
||`...`|用于接收数据的参数|

## Return Value

- 返回成功赋值的接收参数个数
- 若在第一个接收参数被赋值前发生匹配失败，则该数值可能为0
- 若在第一个接收参数被赋值前发生输入失败，则返回 EOF

## Examples

```c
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

```
#### Expected output:

```
model: Gemini, name: santa, age: 5
67
127
你好
```
