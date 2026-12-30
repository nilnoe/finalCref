# fseek, ftell, rewind <Badge type="info" text="ISO C"/>
::: info overview
- fseek: 将文件流 `stream` 的文件位置指示器设置为由 `offset` 指定的值
- ftell: 返回文件流 `stream` 的文件位置指示器
- rewind: 将文件位置指示器移动到给定文件流的开头, 等效于 `fseek(stream, 0, SEEK_SET);`区别在于它会清除文件结束符和错误指示器
:::

## Header file
Defined in header `<stdio.h>`

## Syntax
```c
int fseek( FILE* stream, long offset, int origin );
```
```c
long ftell( FILE* stream );
```
```c
void rewind( FILE *stream );
```
```c
#define SEEK_SET    /* unspecified */
#define SEEK_CUR    /* unspecified */
#define SEEK_END    /* unspecified */
```
## Parameters
| Type | Parameter | Description |
| --- | --- | --- |
|`FILE*`|`stream`|要修改的文件流|
|`long`|`offset`|相对于起始位置`origin`偏移的字符数|
|`int`|`origin`|作为偏移基准的位置, 其取值可为: `SEEK_SET` `SEEK_CUR` `SEEK_END`|

## Return value
- fseek: `0` upon success, nonzero value otherwise.
- ftell: 成功时返回文件位置指示符, 若发生错误, 则返回 `-1L`;

## Mode
如果流以二进制模式打开, 则新位置的确定方式如下:
- 若 `origin` 为 `SEEK_SET`则从文件开头起偏移 `offset` 字节
- 若 `origin` 为 `SEEK_CUR`则从当前文件位置起偏移 `offset` 字节
- 若 `origin` 为 `SEEK_END`则从文件末尾起偏移 `offset` 字节
> 二进制流不一定支持 `SEEK_END` 特别是在涉及额外输出空字节的情况下

如果流以文本模式打开, 则 `offset` 仅支持以下取值:
- `0`, 适用于任何 `origin`
- 由先前对关联同一文件的流调用 `ftell` 所返回的值, 此时 `origin` 必须为 `SEEK_SET`

如果流是宽字符导向（wide-oriented）的, 则:
- 同时适用文本流和二进制流的限制, 允许使用 `ftell` 的返回值配合 `SEEK_SET`
- 允许偏移量为零, 配合 `SEEK_SET` 或 `SEEK_CUR` 使用, 但不允许配合 `SEEK_END` 使用

## Remarks
- fseek: 除了改变文件位置指示器外, `fseek` 还会撤销 `ungetc` 的影响, 并在适用时清除文件结束`EOF`状态
如果发生读写错误, 流的错误指示器(可通过 `ferror` 检测)会被置位, 且文件位置保持不变
- ftell: 如果该流是以二进制模式打开的, 则此函数所获取的值即为从文件起始处算起的字节数;
如果该流是以文本模式打开的, 则此函数返回的值未作明确定义, 仅在作为 `fseek()` 的输入参数时才有意义;
- rewind: 该函数会清除之前调用 `ungetc` 函数的所有影响
