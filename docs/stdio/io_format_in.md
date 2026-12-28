# scanf, fscanf, sscanf <Badge type="info" text="ISO C"/>

## Header file
Defined in header `<stdio.h>`

## Syntax
since `c99`:
```c
int scanf( const char* restrict format, ... );
```
```c
int fscanf( FILE* restrict stream, const char* restrict format, ... );
```
```c
int sscanf( const char* restrict buffer, const char* restrict format, ... );
```