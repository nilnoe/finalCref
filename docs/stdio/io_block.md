# fread, fwrite <Badge type="info" text="ISO C"/>
::: info overview
- fread: 从给定的输入流 `stream` 中读取 `count` 个对象到`buffer`中
- fwrite: 将`buffer`中的数据写入输出流 `stream`
:::
## Header file
Defined in header `<stdio.h>`

## Syntax

since `c99`:

```c
size_t fread( void* restrict buffer, size_t size, size_t count, FILE* restrict stream );
```
```c
size_t fwrite( const void* restrict buffer, size_t size, size_t count, FILE* restrict stream );
```

## Parameters

| Type | Parameter | Description |
| --- | --- | --- |
|`void* restrict`|`buffer`|存储从`stream`读取的数据的缓冲区|
|`size_t`|`size`|每个对象的大小, 以字节为单位|
|`size_t`|`count`|要读取的对象数量|
|`FILE* restrict`|`stream`|要从中读取数据的流|

> fwrite 的参数略;

## Return value
- fread: 成功则返回读取的对象数量, 如果发生错误或到达文件末尾, 该数量可能小于 `count`,
如果 `size` 或 `count` 为零, `fread` 将返回零, 且不执行任何其他操作;
- fwrite: 成功则返回写入的对象数量, 仅当发生错误时, 该数值才会小于 `count`,
如果 `size` 或 `count` 为零, `fwrite` 将返回零, 且不执行任何其他操作;

## Remarks
- `fread` 不区分到达文件末尾和发生错误这两种情况;
调用者必须使用 `feof` 和 `ferror` 来确定具体发生了哪种情况

## Examples
```c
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

```

#### Run:
```console
$ ./io_block
len: 11, ret: 11
len: 11, ret: 11
$ cat foo.txt
six seven!
$ cat bar.txt
six seven!
```
