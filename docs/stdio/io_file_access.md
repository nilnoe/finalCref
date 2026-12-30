# fopen, freopen, fclose, fflush, setbuf, setvbuf <Badge type="info" text="ISO C"/>
> tips: 设置流的缓冲区可以减少系统调用, 但默认缓冲区已经足够; 更推荐使用`setvbuf`
::: info overview:
- `fopen` 打开由 `filename` 指定的文件, 并返回指向与该文件关联的文件流的指针
- `freopen` 让已有的流`stream`改为指向另一个文件
- `fclose` 关闭指定的文件流
- `fflush` 将输出流缓冲区中尚未写出的数据立即写出
- `setbuf` 设置流的缓冲区或关闭缓冲
- `setvbuf` 根据参数 `mode` 指定的方式, 更改给定文件流 `stream` 的缓冲模式
:::

## Header file
Defined in header `<stdio.h>`

## Syntax
since `c99`:
```c
FILE* fopen( const char* restrict filename, const char* restrict mode );
```
```c
FILE* freopen( const char* restrict filename, const char* restrict mode, FILE* restrict stream );
```
```c
int fclose( FILE* stream );
```
```c
int fflush( FILE* stream );
```
```c
void setbuf( FILE* restrict stream, char* restrict buffer );
```
```c
int setvbuf( FILE* restrict stream, char* restrict buffer, int mode, size_t size );
```
```c
#define BUFSIZ  /* unspecified */
#define _IOFBF  /* unspecified */
#define _IOLBF  /* unspecified */
#define _IONBF  /* unspecified */
```

## Parameters
|Type|Parameter|Description|
|---|---|---|
|`const char* restrict`|`filename`|要与文件流关联的文件名|
|`const char* restrict`|`mode`|以空字符`\0`结尾的字符串, 用于确定文件访问模式|
|`FILE* restrict`|`stream`|要修改的文件流`stream`|
|`FILE*`|`stream`|fclose: 要关闭的文件流`stream` fflush: 要输出的文件流`stream`|
|`FILE* restrict`|`stream`|setbuf: 要设置缓冲区的目标文件流|
|`char* restrict`|`buffer`|指向供该文件流使用的缓冲区的指针|
|`size_t`|`size`|缓冲区的大小|

`int mode`所采用的缓冲模式可取以下值之一:
|Flags|Description|
|---|---|
|_IOFBF|全缓冲(full buffering)|
|_IOLBF|行缓冲(line buffering)|
|_IONBF|无缓冲(no buffering)|

## File access
|模式字符串|含义|说明|如果文件存在|如果文件不存在|
|---|---|---|---|---|
|"r"|read|以只读方式打开文件|从开头读取|打开失败|
|"w"|write|创建文件用于写入|清除原有内容|创建新文件|
|"a"|append|向文件追加内容|写入到末尾|创建新文件|
|"r+"|read extended|以读写方式打开文件|从开头读取|报错|
|"w+"|write extended|创建文件用于读写|清除原有内容|创建新文件|
|"a+"|append extended|以读写方式打开文件|写入到末尾|创建新文件|
- 文件访问模式标志`"b"`可选地用于以二进制模式打开文件
该标志在 POSIX 系统上无实际作用,但在 Windows 系统上,
它会禁用对 `'\n'` 和 `'\x1A'` 的特殊处理

## Return value
- fopen: 若操作成功则返回指向新文件流的指针, 若发生错误则返回空指针
- freopen: 成功时返回`stream`的副本, 失败时返回空指针
- fclose, fflush: `0` on success, `EOF` otherwise
- setvbuf: 0 on success or nonzero on failure.

## Remarks
- freopen: 首先尝试关闭与流`stream`关联的文件并忽略在此过程中可能出现的任何错误,
随后如果文件名`filename`不为`null`, 则尝试以指定的模式`mode`打开该文件,
并将该文件与流`stream`关联起来, 如果文件名是一个空指针,
则该函数会尝试重新打开当前已与`stream`关联的文件,
在此情况下,允许进行何种模式变更,取决于具体实现
- fclose: 任何尚未写入的缓冲数据都会被刷新至操作系统, 任何尚未读取的缓冲数据则会被丢弃,
无论操作是否成功, 该流都将不再与任何文件关联,
若曾通过 `setbuf` 或 `setvbuf` 分配过缓冲区, 则该缓冲区也会解除关联,
且若其为自动分配, 则会被释放, 若在 `fclose` 返回后继续使用指针 `stream`, 其行为是未定义的
- fflush: 只用于输出流, 对于输入流`stdin`则行为未定义, 传入`NULL`刷新所有输出流
- setbuf: 该缓冲区的大小至少应为 `BUFSIZ` 个字符
如果 `buffer` 不为 `NULL` 则相当于调用 `setvbuf(stream, buffer, _IOFBF, BUFSIZ);`,
如果 `buffer` 为 `NULL` 则相当于调用 `setvbuf(stream, NULL, _IONBF, 0);`, 即关闭缓冲功能
- setvbuf: 如果 `buffer` 为空指针, 则将内部缓冲区的大小调整为 `size`,
如果 `buffer` 不为空指针, 则指示该流使用由用户提供的,
起始地址为 `buffer` 且大小为 `size` 的缓冲区

## Examples
```c
// io_file_access.c
#include <stdio.h>

int main(void) {
    printf("this print in the console\n");
    FILE *fp = freopen("./log.txt", "w+", stdout); // `freopen`常用于重定向标准输出
    for (int i = 0; i < 5; ++i) {
        printf("number: %d\n", i);
    }
    printf("this append in the log.txt\n");
    // you can't do this:
    fclose(fp); // it closes `stdout`
    printf("nothing happens\n"); // undefined behavior
}

```
#### Run:
```console
$ ./io_file_access
this print in the console
$ cat log.txt
number: 0
number: 1
number: 2
number: 3
number: 4
this append in the log.txt
```
