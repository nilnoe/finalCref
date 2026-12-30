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
