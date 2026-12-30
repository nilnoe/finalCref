# feof, ferror, clearerr, perror <Badge type="info" text="ISO C"/>
::: info overview
- feof: 检查是否已到达给定文件流的末尾
- ferror: 检查给定流是否存在错误
- clearerr: 重置指定文件流的错误标志及 `EOF` 指示符
- perror: 将当前存储在系统变量 `errno` 中的错误代码所对应的文本描述输出至 `stderr`
:::
## Header file
Defined in header `<stdio.h>`

## Syntax
```c
int feof( FILE *stream );
```
```c
int ferror( FILE *stream );
```
```c
void clearerr( FILE *stream );
```
```c
void perror( const char *s );
```
## Return value
- feof: 若已到达流末尾, 则返回非零值, 否则返回 `0`
- ferror: 若文件流发生错误, 则返回非零值,否则返回 `0`

## Describe
系统变量 `errno` 中的错误代码所对应的文本描述由以下部分拼接而成:
- 由 `s` 所指向的以`\0`结尾的字节字符串的内容, 后跟 `": "`, 若 `s` 为空指针或 `s` 所指向的字符即为空字符则不包含此部分
- 一段由具体实现定义的错误信息字符串, 用于描述存储在 `errno` 中的错误代码, 末尾附带换行符 `'\n'`;
- 该错误信息字符串与 `strerror(errno)` 的返回值完全相同;

## Referernce
`errno` 是一个预处理宏, 它会展开为一个线程局部(C11 起)且可修改的 `int` 类型左值,
许多标准库函数通过向 `errno` 写入正整数来指示错误, 通常`errno` 会被设置为 `<errno.h>` 中定义的某个错误代码,
这些错误代码以字母“E”开头，后跟大写字母或数字,
程序启动时, `errno` 的值为 0, 尽管库函数在执行过程中, 无论是否发生错误均可向 `errno` 写入正整数,
但它们绝不会将 0 存入 `errno`, 库函数 `perror` 和 `strerror` 可用于获取与当前 `errno` 值相对应的错误状况的文本描述;
> 注: 在 C11 标准之前, C 标准中的相关规定存在矛盾: 一方面称 `errno` 是一个宏,
另一方面又指出"`errno` 究竟是宏, 还是具有外部链接(external linkage)的标识符,
这一点未作明确规定", C11 标准修正了这一问题, 明确要求将其定义为宏(另请参阅 WG14 N1338);
