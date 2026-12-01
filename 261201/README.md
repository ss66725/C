# 261201：函数指针、行指针与动态内存

函数指针、指向数组的指针、指针数组、`malloc` 动态内存的练习。

## 文件

| 文件 | 内容 |
|---|---|
| `function_pointer_max_min.c` | 用函数指针在 `max`/`min` 之间切换，比较两个数 |
| `row_pointer_failed_scan.c` | 二维数组行指针取一行，扫描并收集不及格（小于 6）的分数 |
| `function_pointer_switch.c` | 同一个函数指针依次指向 `max`、`min`、`sum`，做三种运算 |
| `pointer_array_traverse.c` | 指针数组加二级指针，遍历输出数组元素 |
| `malloc_dynamic_array.c` | `malloc` 申请 n 个 `int`，全部赋值为 10，输出后 `free` 并置空 |

## 知识点

### 函数指针

- 函数名在表达式里会退化成“指向函数的指针”，所以 `p = max;` 和 `p = &max;` 等价。
- `(*p)(a, b)` 和 `p(a, b)` 等价。注意不能写 `*p(a, b)`：`()` 的优先级高于 `*`，它会被解析成 `*(p(a, b))`，先把调用结果解引用，编译报错。
- 函数指针的价值：同一个调用位置，换个指向就换一种运算，不用写三份重复代码。

### 指向数组的指针（行指针）

- 形参写 `int arr[][4]` 等价于 `int (*arr)[4]`：`arr + n` 每跳一行，也就是 4 个 `int`（16 字节）。
- `int *arr[4]` 是“4 个 `int *` 的数组”，作为形参退化成 `int **`，每跳 8 字节。它和 `int (*arr)[4]` 是两种完全不同的类型，混用会让 `arr + n` 跳到错误的位置，甚至越界。
- 这组练习的核心就是分清这两个写法：`int *p[4]` 里的 4 是元素个数，`int (*p)[4]` 里的 4 是一行有多少个 `int`。

### 指针数组与二级指针

- `int *pArr[5]` 是数组，每个元素是一个 `int *`，分别指向 `a[0]` 到 `a[4]`。
- `int **p = pArr;` 指向数组首元素，`p + i` 指向第 i 个 `int *`。
- `*(p + i)` 的类型是 `int *`（地址），`**(p + i)` 才是 `int`（值）。用 `%d` 打印 `*(p + i)` 会打出地址。

### 动态内存

- `malloc` 返回 `void *`，本质是“一块连续内存的首地址”，只能用指针接住。
- `p[i]` 等价于 `*(p + i)`：只要指针指向连续内存，就能用下标访问，指针本身并不是数组。
- 申请后要判断 `p == NULL`，用完后 `free(p)`，再 `p = NULL` 置空，避免悬空指针。
- C 里 `void *` 可以隐式转成 `int *`，`(int *)malloc(...)` 的强转不是必须的；不写强转的好处是漏掉 `<stdlib.h>` 时编译器会直接报错。

## 本次改动

- 按功能重命名：`01.c` → `function_pointer_max_min.c`，`02.c` → `row_pointer_failed_scan.c`，`03.c` → `function_pointer_switch.c`，`04.c` → `pointer_array_traverse.c`，`05.c` → `malloc_dynamic_array.c`。
- 补充 5 个程序的期望输出，放在 `tests/`。

## 期望输出说明

| 程序 | 说明 |
|---|---|
| `function_pointer_max_min` | 输入两个数；相等时直接提示，否则再输入 1（max）或 2（min） |
| `row_pointer_failed_scan` | 输入行号 0–3，输出该行分数和其中的不及格项 |
| `function_pointer_switch` | 输入两个数，依次输出最大值、最小值、和 |
| `pointer_array_traverse` | 无输入，输出 `10 20 30 40 50` |
| `malloc_dynamic_array` | 输入 n，申请 n 个 `int` 并全部输出 10 |
