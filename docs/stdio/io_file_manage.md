# remove, rename, tmpfile <Badge type="info" text="ISO C"/>
::: info overview
- remove: 删除由 `pathname` 所指向的字符串所标识的文件
- rename: 更改文件的文件名
- tmpfile: 创建并打开一个临时文件, 该文件以二进制更新模式打开, 相当于使用 `wb+` 模式调用 `fopen`
:::

## Header file
Defined in header `<stdio.h>`

## Syntax
```c
int remove( const char* pathname );
```
```c
int rename( const char* old_filename, const char* new_filename );
```
```c
FILE* tmpfile( void );
```

## Return value
- remove: `0` upon success or non-zero value on error.
- rename: `0` upon success or non-zero value on error.
- tmpfile: 指向与文件关联的文件流的指针, 若发生错误则返回空指针

## Remarks
- remove: 如果该文件当前正被某个进程打开, 则此函数的行为取决于具体实现,
在 POSIX 系统中, 该操作会解除文件名(目录项: directory entry)的关联, 但只要文件仍被某个进程打开,
或者该文件还存在其他硬链接, 其所占用的文件系统空间就不会被回收,
而在 Windows 系统中此类情况下不允许删除该文件
- rename: 如果 `new_filename` 已存在, 其行为由具体实现决定
- tmpfile: 该文件的文件名在文件系统内保证是唯一的, 在程序运行期间, 至少可以打开 `TMP_MAX` 个此类文件,
此限制可能与 `tmpnam` 共用, 且可能还会受到 `FOPEN_MAX` 的进一步限制
