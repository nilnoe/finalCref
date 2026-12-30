#include <stdarg.h>
#include <stdio.h>

float average(int count, ...) {
    va_list list;
    va_start(list, count);
    int sum = 0;
    for (int i = 0; i < count; ++i) {
        sum += va_arg(list, int);
    }
    float av = (float)sum / count;
    va_end(list);
    return av;
}

int main(void) {
    float av = average(8, 1, 2, 3, 4, 5, 6, 7, 8);
    printf("average: %.2f\n", av);
}
