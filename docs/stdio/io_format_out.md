# printf, fprintf, sprintf, snprintf <Badge type="info" text="ISO C"/>

::: info overview
- print formatted: 将输出结果写入`stdout`标准输出流.
- file print formatted: 将输出结果写入`stream`输出流.
- string print formatted: 将输出结果写入`buffer`字符串.
- string n print formatted: 与`sprintf`相同但最多写入`bufsz - 1`个字符.
:::

## Header file
Defined in header `<stdio.h>`

## Syntax
since `c99`:
```c
int printf( const char* restrict format, ... );
```
```c
int fprintf( FILE* restrict stream, const char* restrict format, ... );
```
```c
int sprintf( char* restrict buffer, const char* restrict format, ... );
```
```c
int snprintf( char* restrict buffer, size_t bufsz, const char* restrict format, ... );
```

## Parameters
| Type | Parameter | Description |
| --- | --- | --- |
| `const char *restrict` | `format` | 指向以`\0`结尾的字符串的指针，该字符串指定了如何解读数据 |
| `FILE* restrict` | `stream` | 要写入的输出文件流 |
| `char* restrict` | `buffer` | 指向待写入字符串的指针 |
| `size_t` | `bufsz` | 最多可写入 `bufsz - 1` 个字符，外加一个空终止符`\0` |
|  | `...` | 指定要打印数据所用的参数 |

## Format Specifiers
| Conversion | Parameter Type |	Output |
|---|---|---|
|`%d` `%i`	|`int`|	有符号十进制整数|
|`%u`|`unsigned int`|	无符号十进制整数|
|`%x` `%X`	|`unsigned int`	|十六进制大小写|
|`%o`|	`unsigned int`	|八进制|
|`%f` `%F`	|`double`	|十进制浮点数（默认 6 位小数）|
|`%e` `%E`	|`double`	|科学记数法|
|`%g` `%G`	|`double`	|自动选择 %e 或 %f|
|`%a` `%A`	|`double`	|十六进制浮点数（C99）|
|`%c`	|`int`	|一个字符|
|`%s`	|`char *`	|字符串|
|`%p`	|`void *`	|指针|
|`%%`	|	|字面量 `%`|

格式串语法：`%[flags][width][.precision][length]conversion`
- flags：`-` 左对齐，`+` 显示正号，`0` 左侧补零，`#`添加 `0x` 等前缀。
- width and precision：`%8d`、`%-8d`、`%.2f`、`%.3s`；`*` 表示由参数给出，例如 `printf("%*.*f", 8, 2, 3.14159)`.
- length：`%zu`（size_t）、`%ld`（long）、`%lld`（long long）、`%Lf`（long double）。
- `float` 在可变参数中提升为 `double`，所以 `%f` 对应 `double`.

## Return Value

- 成功时返回输出的字符数, 发生输出或编码错误时返回负值.
- `snprintf`返回未截断时原本会输出的字符数: 返回值 ≥ `bufsz` 表示输出被截断

## Remarks
- `restrict`代表 /*to do*/
- 编译器可以帮你检查格式: 启用 `-Wformat -Wformat -security -Wall`.
- `sprintf` 不检查缓冲区大小; 需要限制长度时改用 `snprintf`.
- `snprintf` 的返回值 ≥ `bufsz` 只表示截断, 不是错误.

## Example
```c
#include <stdio.h>

int main(void) {
    int width = 8;

    printf("整数：%d，十六进制：%#x，八进制：%#o\n", 255, 255, 255);
    printf("宽度：|%*d|，左对齐：|%-8d|\n", width, 42, 42);
    printf("浮点：%.3f，科学记数法：%.2e\n", 3.14159, 31415.9);
    printf("字符串：%.5s，字符：%c\n", "plainC docs", 'A');
    printf("百分号：100%%\n");

    int written = printf("plainC\n");
    printf("上一次的返回值：%d\n", written);
    return 0;
}
```
#### Expected output:
```
整数：255，十六进制：0xff，八进制：0377
宽度：|      42|，左对齐：|42      |
浮点：3.142，科学记数法：3.14e+04
字符串：plain，字符：A
百分号：100%
plainC
上一次的返回值：7
```

## See Also

