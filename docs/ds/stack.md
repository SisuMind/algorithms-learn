# 栈 Stack

栈是**后进先出**（LIFO，Last In First Out）的线性数据结构：只在栈顶一端插入和删除。

## 概念与复杂度

想象一摞盘子。你只能把新盘子放在最上面，也只能从最上面拿走。
最后放上去的盘子最先被拿走——这就是栈。

| 操作 | 时间复杂度 | 说明 |
| --- | --- | --- |
| 入栈 `push` | 均摊 O(1) | 动态数组偶尔需要扩容，单次最坏 O(n) |
| 出栈 `pop` | O(1) | 只动栈顶 |
| 查看栈顶 `peek` | O(1) | 不改变栈 |
| 判空 `is_empty` | O(1) | |
| 空间 | O(n) | 存 n 个元素 |

栈的典型用途：函数调用栈、括号匹配、表达式求值、深度优先搜索、回溯。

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

## 核心实现

下面六份代码是同一个栈的六种实现，都来自仓库里可编译、可测试的源文件。

::: code-group

<<< @/../code/python/src/algods/ds/stack.py#core [Python]

<<< @/../code/c/src/ds/stack.c#core{c} [C]

<<< @/../code/cpp/include/algods/ds/stack.hpp#core{cpp} [C++]

<<< @/../code/rust/src/ds/stack.rs#core [Rust]

<<< @/../code/ts/src/ds/stack.ts#core [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/Stack.cs#core [C#]

:::

## 数据布局

栈只需要一块连续内存加一个「当前长度」。注意 C 的版本把容量也显式存了下来——
因为它要自己管内存。

::: code-group

<<< @/../code/python/src/algods/ds/stack.py#type [Python]

<<< @/../code/c/include/algods/ds/stack.h#type{c} [C]

<<< @/../code/cpp/include/algods/ds/stack.hpp#type{cpp} [C++]

<<< @/../code/rust/src/ds/stack.rs#type [Rust]

<<< @/../code/ts/src/ds/stack.ts#type [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/Stack.cs#type [C#]

:::

## 用法

::: code-group

<<< @/../code/python/tests/test_stack.py#usage [Python]

<<< @/../code/c/tests/test_stack.c#usage{c} [C]

<<< @/../code/cpp/tests/test_stack.cpp#usage{cpp} [C++]

<<< @/../code/rust/tests/stack.rs#usage [Rust]

<<< @/../code/ts/tests/stack.test.ts#usage [TypeScript]

<<< @/../code/csharp/tests/AlgorithmsLearn.Tests/StackTests.cs#usage [C#]

:::

## 各语言差异

这是多语言教程真正的价值所在——同一个栈，六种语言的处理方式差别很大。

### 泛型 vs 模板 vs 单态化

| 语言 | 做法 | 代价 |
| --- | --- | --- |
| Python | 类型标注 `list[int]` | 运行时不检查，纯提示 |
| C | 无泛型，只能存 `int` | 想存别的类型得复制一份或用 `void*` |
| C++ | 模板 `Stack<T>` | 编译期为每种类型生成一份代码 |
| Rust | 泛型 `Stack<T>` | 编译期单态化，零运行时开销 |
| TypeScript | 泛型 `<T>` | 编译期擦除，运行时没有类型信息 |
| C# | 泛型 `Stack<T>` | 运行时有真实泛型类型信息 |

### 空栈怎么处理

这是六种语言分歧最大的地方：

- **Python / C++ / TypeScript / C#**：抛异常。空栈 `pop()` 是调用方的错误。
- **Rust**：返回 `Option<T>`。不 panic，把「可能没有值」写进类型里，编译器强制你处理。
- **C**：返回 `bool`，通过输出参数带回结果。C 没有异常，错误必须靠返回值传递。

```rust
// Rust：编译器不让你忽略 None
let mut s = Stack::new();
match s.pop() {
    Some(v) => println!("{v}"),
    None => println!("空栈"),
}
```

### 内存管理

- **C**：自己 `malloc` / `realloc` / `free`，忘了 `free` 就内存泄漏。
- **Rust / C++**：栈对象离开作用域自动释放（RAII / Drop）。
- **Python / TypeScript / C#**：垃圾回收，不用管。

C 版本里 `stack_grow` 用 `realloc` 扩容失败时返回 `false` 并且**保持原数据不变**——
`realloc` 失败返回 `NULL` 但不会释放原内存，这是它和 `malloc` 的关键区别。

## 常见坑

::: warning 空栈 pop
最常见的错误。实现里必须先判空，六种语言的测试都覆盖了这一条。
:::

::: warning C 的内存泄漏
`stack_init` 之后一定要配对 `stack_free`。C 没有 RAII，
编译器不会提醒你释放。
:::

::: warning 扩容时的均摊复杂度
单次 `push` 最坏是 O(n)（触发扩容要拷贝全部元素），
但连续 n 次 `push` 的总代价是 O(n)，所以均摊是 O(1)。
面试里被问到「push 是 O(1) 吗」，要答「均摊 O(1)」。
:::

## 练习

1. 用栈判断括号字符串是否匹配：`"([]){}"` 合法，`"([)]"` 不合法。
2. 用两个栈实现一个队列。
3. 用栈实现后缀表达式求值。
4. 单调栈：给定数组，求每个元素右边第一个比它大的元素。
