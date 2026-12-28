# vprintf, vfprintf, vsprintf, vsnprintf <Badge type="info" text="ISO C"/>

>tips: 你可能需要的是`printf fprintf sprintf snprintf`这组函数.

::: info overview
- va_list print formatted: 将输出结果写入`stdout`标准输出流.
- va_list file print formatted: 将输出结果写入`stream`输出流.
- va_list string print formatted: 将输出结果写入`buffer`字符串.
- va_list string n print formatted: 与`vsprintf`相同但最多写入`bufsz - 1`个字符.
:::

## Header file
Defined in header `<stdio.h>`

## Syntax
since `c99`:
```c
int vprintf( const char* restrict format, va_list vlist );
```
```c
int vfprintf( FILE* restrict stream, const char* restrict format,  va_list vlist );
```
```c
int vsprintf( char* restrict buffer, const char* restrict format, va_list vlist );
```
```c
int vsnprintf( char* restrict buffer, size_t bufsz, const char* restrict format, va_list vlist );
```

## Remarks

`va_list`的用法参见 [va_args](/stdarg/var_args).

## Examples
```c
#include <assert.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>

char *format_msg(const char *restrict format, ...) {
    va_list list, copy;
    va_start(list, format);
    va_copy(copy, list);
    int len = vsnprintf(NULL, 0, format, list); //该函数调用后`list`状态改变了
    va_end(list);
    char *buf = malloc(len + 1); assert(buf);
    vsnprintf(buf, len + 1, format, copy); // 故需要使用`copy`
    va_end(copy);
    return buf;
}

int main(void) {
    const char *str = format_msg("Hello, %s!", "sailor");
    puts(str);
}
```

#### Expected output:
```
Hello, sailor!
```