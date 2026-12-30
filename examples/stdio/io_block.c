#include <stdio.h>
#include <string.h>

int main(void) {
    FILE *fp = fopen("./foo.txt", "w+");
    const char *data = "six seven!\n";
    size_t ret = fwrite(data, sizeof(char), strlen(data), fp);
    printf("len: %zu, ret: %zu\n", strlen(data), ret);
    freopen("./bar.txt", "w+", fp);
    ret = fwrite(data, sizeof(char), strlen(data), fp);
    printf("len: %zu, ret: %zu\n", strlen(data), ret);
}
