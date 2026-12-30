# fgets, fputs, puts <Badge type="info" text="ISO C"/>
::: info overview
- fgets: 从指定的文件流中最多读取 `count - 1` 个字符, 存储在 `str` 中
- fputs: 将以`\0`结尾的字符串 `str` 中的每个字符写入输出流 `stream`
- puts: 与`fputs`相同, 但追加一个`\n`, 并写入`stdout`
:::
## Header file
Defined in header `<stdio.h>`

## Syntax
since `c99`:
```c
char* fgets( char* restrict str, int count, FILE* restrict stream );
```
```c
int fputs( const char* restrict str, FILE* restrict stream );
```
```c
int puts( const char* str );
```
## Return value
- fgets: 成功时返回 `str`, 失败时返回空指针;
- fputs: 成功返回非负值, 失败返回 `EOF`;
## Remarks

- fgets: 当遇到换行符(此时 `str` 将包含该换行符)或到达文件末尾时,读取操作停止
如果成功读取了字符且未发生错误, 则会在 `str` 中所写入的最后一个字符之后的位置,
写入一个空字符`\0`;
- fputs: 字符串 `str` 末尾的空字符`\0`不会被写入
