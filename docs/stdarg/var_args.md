# va_list, va_arg, va_start, va_end, va_copy <Badge type="info" text="ISO C"/>
> `va_list` 是类型 `va_arg va_start va_end va_copy` 为宏函数
::: info overview
- `va_list` 是一种完整的对象类型，适用于存储 `va_start` `va_copy` `va_arg` `va_end` 等宏所需的信息。
- `va_arg` 宏会展开为一个类型为 `T` 的表达式，该表达式对应于 `va_list ap` 中的下一个参数。
- `va_start` 初始化一个 `va_list` 实例, 以供访问具名参数 `parmN`之后的可变参数。
- `va_end` 宏用于对通过调用 `va_start` 或 `va_copy` 所初始化的 `ap` 对象执行清理操作。
- `va_copy` 宏将 `src` 复制到 `dest`。
:::

## Header file
Defined in header `<stdarg.h>`

## Syntax
```c
/* unspecified */ va_list;
```
```c
T va_arg( va_list ap, T );
```
```c
void va_end( va_list ap );
```
until `c23`:
```c
void va_start( va_list ap, parmN );
```
since `c23`:
```c
void va_start( va_list ap, ... );
```
since `c99`:
```c
void va_copy( va_list dest, va_list src );
```

## Parameters
| Type | Parameter | Description |
| --- | --- | --- |
|`va_list`| `ap`| `va_list`类型的一个实例`instance`|
||`T`|`ap`中下一个参数的类型|
||`parmN`|位于第一个可变参数之前的具名参数|
||`dest`|待初始化的 `va_list` 类型实例|
||`src`|用于初始化 `dest` 的源 `va_list`|

## Remarks
- 如果创建了一个 `va_list` 实例，将其传递给另一个函数，并在该函数内通过 `va_arg` 对其进行了使用，那么在调用函数中后续再次使用该实例之前，必须先调用 `va_end`。
- 在调用 `va_arg` 之前，必须通过调用 `va_start` 或 `va_copy` 来初始化 `ap`，中间不调用 `va_end`。每次调用 `va_arg` 宏都会修改 `ap` 以指向下一个变量参数。

## Examples
```c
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

```
#### Expected output:
```
average: 4.50
```