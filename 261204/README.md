# 261204：结构体指针、动态链表与学生成绩管理

把结构体、动态链表串了一遍，最后用它们写了课程作业——一个带文件持久化的学生成绩管理系统。

## 文件

| 文件 | 内容 |
|---|---|
| `struct_pointer_basic.c` | 结构体指针的两种访问写法：`(*p).age` 与 `p->gender` |
| `linked_list_tail_insert.c` | 读 3 个名字，尾插建动态链表，遍历后逐个 `free` |
| `student_manager.c` | 课程作业：学生成绩管理，菜单驱动，6 个功能加文件读写 |
| `student.text` | 作业示例数据，30 个学生，一行一人 |

## 知识点

### 结构体与指针

- `struct student` 是标签，`s` 是 `typedef` 起的类型别名。`struct s s1;` 编译不过，因为 `struct` 后面必须跟标签，而标签是 `student`。
- `(*p).age` 和 `p->age` 完全等价，`->` 只是语法糖。`(*p).age` 的括号不能省：`.` 的优先级高于 `*`，`*p.age` 会被解析成 `*(p.age)`。
- 字符串成员要用 `strcpy(目标, 源)`。参数顺序写反会往字符串常量所在的内存里写，属于未定义行为。

### 动态链表

- 尾插三行：`if(head == NULL) head = p; else tail->next = p; tail = p;`
- 遍历条件是 `p != NULL`。写成 `p->next != NULL` 会漏掉最后一个节点。
- 释放时先记住 `next` 再 `free`：`free` 之后那块内存不能再读，`p->next` 已经失效。
- 每个 `malloc` 都要判 `NULL`。释放循环用 `while(head != NULL)`，不要用 `head != tail` 这类写法，容易漏掉最后一个。

### 文件读写

- 写：`fopen(..., "w")` → `fprintf(fp, "%d %s ...\n", ...)` → `fclose(fp)`。`"w"` 会先清空原文件。
- 读：`fscanf` 的返回值是成功读到的项数，`== 7` 表示这一行完整读到；读到文件末尾返回 `EOF`。
- `fopen` 失败返回 `NULL`。第一次运行时文件还不存在属于正常情况，直接返回即可。
- `fprintf` 每行末尾必须带 `\n`，否则下一行会和上一行粘连（`420` 加 `2` 变成 `4202`），读回来全部错位。

### 排序而不破坏原始数据

- 4、5、6 三个功能要求只读输出，所以先把数据复制到 `s list1[MAX]`，对副本冒泡排序，原数组 `list` 保持不动。
- 冒泡边界：外层 `i < n-1`（n 个数只需 n-1 趟），内层 `j < n-1-i`（比较的是 `j` 和 `j+1`，`j` 最多到 `n-2`）。

### 作业里踩过的坑

- 不要拿全局 `count` 当临时变量：`scanf("%d", &count)` 会把"已有几个学生"覆盖掉，数据从 `list[0]` 开始被冲掉。
- 复制粘贴函数后，`list1`/`list2`/`list3` 和 `count`/`fit` 要逐个检查。混用会读到没初始化的空槽，屏幕上多出几行 0。
- 删除是"后面往前挪一格，然后 `count--`"。结构体可以整体赋值：`list[i] = list[i+1];`，不用逐字段复制。
- 变长数组 `s list1[count];` 在 `count` 为 0 时是未定义行为，写成 `MAX` 更稳。

## 本次改动

- 按功能重命名：`01.c` → `struct_pointer_basic.c`，`02.c` → `linked_list_tail_insert.c`，`03.c` → `student_manager.c`。
- 修正 `struct_pointer_basic.c` 里 `printf` 漏掉换行和 `gender` 标签的问题（原输出为 `age:9genhelicopter`）。
- 新增作业示例数据 `student.text`（30 人）。
- 补充两个小程序的期望输出，放在 `tests/`。

## 期望输出说明

| 程序 | 说明 |
|---|---|
| `struct_pointer_basic` | 无输入，输出结构体指针两次写入的结果 |
| `linked_list_tail_insert` | 输入 3 个名字（空格分隔），按输入顺序逐个输出后释放 |
| `student_manager` | 交互式菜单，未收录自动测试：它读取同目录的 `student.text`，且每一步都等键盘输入，无法用固定输入输出比对。手工验收：`1` 录入 3 人 → `4` 看总分排序 → `5`/`6` 看语文筛选 → `2` 改一个 → `3` 删一个 → `0` 退出后重启，数据仍在 |

## 运行

```bash
gcc -std=c11 -Wall -Wextra student_manager.c -o student_manager.exe -lm
./student_manager.exe
```

`student.text` 要和 `.exe` 放在同一个目录。