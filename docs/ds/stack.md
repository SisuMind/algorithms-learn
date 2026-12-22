# 栈 Stack

栈是**后进先出**（LIFO，Last In First Out）的线性数据结构：只在栈顶这一端插入和删除。

## 先建立直觉

想象一摞盘子。

- 放盘子：只能放在**最上面**。
- 拿盘子：只能从**最上面**拿。
- 想拿最底下那个？得先把上面所有的盘子都端走。

这个「只能从一端进出」的规则，就是栈。**最后放上去的盘子最先被拿走**，所以叫「后进先出」。

栈顶（top）是唯一能操作的那一端，栈底（bottom）是最先放进去、最后才能拿到的那个元素。

## 图示

```mermaid
flowchart LR
  subgraph 栈
    direction TB
    T["3 栈顶"]
    M["2"]
    B["1 栈底"]
    T --- M
    M --- B
  end
  P["push(4)"] --> T
  T --> Q["pop() 返回 3"]
```

## 三个基本操作

| 操作 | 干什么 | 时间复杂度 |
| --- | --- | --- |
| 入栈 `push` | 把元素放到栈顶 | 均摊 O(1) |
| 出栈 `pop` | 把栈顶元素拿走并返回 | O(1) |
| 查看栈顶 `peek` | 只看栈顶，不拿走 | O(1) |
| 判空 `is_empty` | 栈里还有没有元素 | O(1) |
| 空间 | 存 n 个元素要多少内存 | O(n) |

::: tip 「O(1)」和「均摊」是什么意思
**O(1)** 表示「耗时和栈里有几个元素无关」。不管栈里有 3 个还是 300 万个元素，
`pop` 都是同样的一步操作——所以它是 O(1)。

**O(n)** 表示「耗时和元素个数成正比」。n 个元素就要走 n 步。

**均摊 O(1)** 是个稍微绕一点的概念，下面单独解释。
:::

## 为什么 push 是「均摊」O(1)

六份实现底层都用的是**动态数组**：一块连续的内存，装满了就申请一块更大的，
把老元素全部搬过去（这个动作叫**扩容**）。

- 不扩容的时候，`push` 只是在数组末尾写一个值，一步完成 → O(1)。
- 扩容的时候，要把已有的所有元素拷贝一遍 → 那一次是 O(n)。

那为什么还说它是 O(1)？因为扩容**不是每次都发生**。容量是翻倍增长的：8 → 16 → 32 → 64……
所以：

- 连续 push 8 次：前 7 次不扩容，第 8 次扩容拷 8 个。
- 连续 push 16 次：扩容拷贝总量是 8 + 16 = 24，而不是 16 × 16。
- 连续 push n 次：扩容拷贝总量大约是 n + n/2 + n/4 + … ≈ 2n。

也就是说，**n 次 push 的总代价是 O(n)，平摊到每一次还是 O(1)**。这就是「均摊」。

面试里被问「`push` 是 O(1) 吗」，标准答案是「均摊 O(1)，单次最坏 O(n)」。

## 核心实现

下面六份代码是同一个栈的六种实现，都来自仓库里可编译、可测试的源文件。
点标签切换语言——注意代码里的注释，写的都是「这一步在干什么、为什么这么写」。

::: tip 代码注释统一用英文
源码是唯一真相源，六种语言共用同一份实现，所以注释统一写英文。
中文讲解和英文讲解都在正文里，代码注释负责解释「这一行在干什么」。
:::

::: code-group

<<< @/../code/python/src/algods/ds/stack.py#core [Python]

<<< @/../code/c/src/ds/stack.c#core{c} [C]

<<< @/../code/cpp/include/algods/ds/stack.hpp#core{cpp} [C++]

<<< @/../code/rust/src/ds/stack.rs#core [Rust]

<<< @/../code/ts/src/ds/stack.ts#core [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/Stack.cs#core [C#]

:::

## 数据布局

栈只需要「一块连续内存 + 一个当前长度」。注意 C 的版本把**容量**也显式存了下来——
因为它要自己决定什么时候扩容、扩到多大；其他语言有现成的动态数组，不用自己操心。

::: code-group

<<< @/../code/python/src/algods/ds/stack.py#type [Python]

<<< @/../code/c/include/algods/ds/stack.h#type{c} [C]

<<< @/../code/cpp/include/algods/ds/stack.hpp#type{cpp} [C++]

<<< @/../code/rust/src/ds/stack.rs#type [Rust]

<<< @/../code/ts/src/ds/stack.ts#type [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/Stack.cs#type [C#]

:::

## 示例

下面每一份都是完整的用法示例（节选自各语言的测试文件，所以它们真的被 CI 跑过）。
规律很简单：**push 的顺序和 pop 的顺序正好相反**。

::: code-group

<<< @/../code/python/tests/test_stack.py#usage [Python]

<<< @/../code/c/tests/test_stack.c#usage{c} [C]

<<< @/../code/cpp/tests/test_stack.cpp#usage{cpp} [C++]

<<< @/../code/rust/tests/stack.rs#usage [Rust]

<<< @/../code/ts/tests/stack.test.ts#usage [TypeScript]

<<< @/../code/csharp/tests/AlgorithmsLearn.Tests/StackTests.cs#usage [C#]

:::

以 Python 为例，执行过程是这样的：

| 步骤 | 操作 | 栈里的内容（左边是栈底） | 返回值 |
| --- | --- | --- | --- |
| 1 | `push(1)` | `[1]` | |
| 2 | `push(2)` | `[1, 2]` | |
| 3 | `push(3)` | `[1, 2, 3]` | |
| 4 | `peek()` | `[1, 2, 3]` | `3` |
| 5 | `pop()` | `[1, 2]` | `3` |
| 6 | `pop()` | `[1]` | `2` |
| 7 | `pop()` | `[]` | `1` |

第 5～7 步拿到的 `3, 2, 1` 和 push 的 `1, 2, 3` 正好相反——这就是后进先出。

想自己跑一遍？克隆仓库后按[环境准备](/guide/setup)里的命令运行对应语言的测试。

## 各语言差异

这是多语言教程真正的价值所在——同一个栈，六种语言的处理方式差别很大。

### 怎么让栈能存任意类型

| 语言 | 做法 | 说明 |
| --- | --- | --- |
| Python | 类型标注 `list[int]` | 只是给人和工具的提示，**运行时不检查** |
| C | 无泛型，只能存 `int` | 想存别的类型得复制一份，或改用 `void*` |
| C++ | 模板 `Stack<T>` | 编译器为每种类型生成一份代码 |
| Rust | 泛型 `Stack<T>` | 编译期展开，零运行时开销 |
| TypeScript | 泛型 `<T>` | 编译期擦除，运行时没有类型信息 |
| C# | 泛型 `Stack<T>` | 运行时保留完整的泛型类型信息 |

### 空栈怎么处理

这是六种语言分歧最大的地方。**对空栈 pop 是最常见的错误**，所以每种语言都得决定怎么表达「失败了」：

- **Python / C++ / TypeScript / C#**：抛异常。空栈 `pop()` 属于调用方写错了。
- **Rust**：返回 `Option<T>`。不 panic，而是把「可能没有值」写进返回类型里，
  编译器会**强制**你处理这个可能性——想忽略都忽略不掉。
- **C**：返回 `bool`，真正的结果通过指针参数带回来。C 没有异常，错误只能靠返回值传递。

```rust
// Rust：match 必须两个分支都写，漏掉 None 编译不过
let mut s = Stack::new();
match s.pop() {
    Some(v) => println!("拿到了 {v}"),
    None => println!("栈是空的"),
}
```

### 内存谁来管

- **C**：自己 `malloc` / `realloc` / `free`。忘了 `free` 就内存泄漏，编译器不会提醒你。
- **Rust / C++**：对象离开作用域时自动释放（RAII / Drop）。
- **Python / TypeScript / C#**：垃圾回收，不用管。

C 版本里 `stack_grow` 用 `realloc` 扩容，失败时返回 `false` 并且**保持原数据不变**。
这里有个容易踩的坑：`realloc` 失败时返回 `NULL`，但**不会**释放原来的内存。
如果直接写 `s->data = realloc(s->data, ...)`，一旦失败原来的指针就被覆盖成 `NULL`，
那块内存再也找不回来了——所以必须先用临时指针接住，成功了再赋值。

## 常见坑

::: warning 空栈 pop
最常见的错误。实现里必须先判空再操作，六种语言的测试都覆盖了这一条。
:::

::: warning 忘了 free（C）
`stack_init` 之后一定要配对 `stack_free`。C 没有自动回收，
程序跑完内存才被操作系统收回，长时间运行的服务里这就是实打实的内存泄漏。
:::

::: warning 把「均摊 O(1)」说成「O(1)」
单次 `push` 最坏是 O(n)（触发扩容要拷贝全部元素），
但连续 n 次 `push` 的总代价是 O(n)，所以均摊是 O(1)。
:::

::: warning 用数组开头当栈顶
如果把栈顶放在数组开头（`insert(0, x)` / `pop(0)`），每次操作都要搬动所有元素，
复杂度变成 O(n)。栈顶应该放在数组**末尾**。
:::

## 练习

1. 用栈判断括号字符串是否匹配：`"([]){}"` 合法，`"([)]"` 不合法。
2. 用两个栈实现一个队列。
3. 用栈实现后缀表达式求值，例如 `"3 4 +"` 得到 7。
4. 单调栈：给定数组，求每个元素右边第一个比它大的元素。
