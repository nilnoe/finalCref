# fgetc, getchar, getc, fputc, putchar, putc, ungetc <Badge type="info" text="ISO C"/>
::: info overview
- fgetc: 从给定的输入流`stream`中读取下一个字符
- getc: 与 `fgetc` 相同, 但允许实现为宏, 有副作用不推荐
- getchar: 与`getc(stdin);`相同
- fputc: 将字符 `ch` 写入指定的输出流 `stream`
- putc: 与 `fputc` 相同, 但允许实现为宏, 有副作用不推荐
- putchar: 与 `putc(ch, stdout);`相同
- ungetc: 将一个字符退回输入流, 供下次读取
:::

## Header file
Defined in header `<stdio.h>`

## Syntax
```c
int fgetc( FILE* stream );
```
```c
int getc( FILE* stream );
```
```c
int getchar( void );
```
```c
int fputc( int ch, FILE* stream );
```
```c
int putc( int ch, FILE* stream );
```
```c
int putchar( int ch );
```
```c
int ungetc( int ch, FILE* stream ); // `ch`: 要压入输入流缓冲区中的字符
```


## Return value
- fgetc: 若操作成功则返回所读取的字符, 若操作失败则返回 `EOF`
- fputc: 若成功则返回所写入的字符, 若失败则返回 `EOF`
- ungetc: 成功时返回 `ch`, 失败时返回 `EOF` 并且给定的流保持不变

## Remarks
- ungetc: 如果 `ch` 不等于 `EOF`，则将字符 `ch` 推入与流 `stream` 关联的输入缓冲区中,
使得后续从该流进行的读取操作能够获取到该字符;

## Examples

```c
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

```

#### Run:
```console
$ ./dist/io_char
hello
word: hello
$ ./dist/io_char
67
digit: 67
```
