# 队列 Queue

队列是**先进先出**（FIFO，First In First Out）的线性结构：从一端进，从另一端出。

## 先建立直觉

想象排队买咖啡。

- 新来的人站到**队尾**。
- 服务完的人从**队首**离开。
- 先排队的人先被服务——这就是「先进先出」。

对比上一页的栈：栈是一摞盘子，只能从顶端进出；队列是排队，从后面进、前面出。

## 本页的实现：环形缓冲区

最朴素的队列用数组实现，出队时把后面的元素全部往前挪一格。那一次操作是 O(n)——
队列越长越慢。

环形缓冲区（ring buffer）不搬数据。它只维护：

- 一块固定大小的数组
- `head`：队首元素的下标
- `size`：当前有多少个元素

出队时只把 `head` 往前推一格，并用取模运算绕回数组开头；入队时写入
`(head + size) % capacity`。数组满了就申请一块更大的，把元素按从头到尾的顺序拷过去。

| 操作 | 时间复杂度 | 说明 |
| --- | --- | --- |
| 入队 `push` | 均摊 O(1) | 满了才扩容，扩容那次是 O(n) |
| 出队 `pop` | O(1) | 只移动 `head` |
| 看队首 `front` | O(1) | |
| 判空 / 长度 | O(1) | |
| 空间 | O(n) | |

::: tip 为什么是「均摊」O(1)
不是每次入队都扩容。容量翻倍增长，所以连续 n 次入队的总拷贝量大约是 2n，
平摊到每次还是 O(1)。单次最坏情况确实是 O(n)。
:::

## 图示

```mermaid
flowchart LR
  C0["0"] --- C1["1"] --- C2["2"] --- C3["3"]
  H["head=2"] -.-> C2
  C2 -.->|"3 → 2 → 1"| C1
  C1 -.-> C0
  C0 -.->|"绕回"| C3
```

## 核心实现

::: code-group

<<< @/../code/python/src/algods/ds/queue.py#core [Python]

<<< @/../code/c/src/ds/queue.c#core{c} [C]

<<< @/../code/cpp/include/algods/ds/queue.hpp#core{cpp} [C++]

<<< @/../code/rust/src/ds/queue.rs#core [Rust]

<<< @/../code/ts/src/ds/queue.ts#core [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/Queue.cs#core [C#]

:::

## 数据布局

::: code-group

<<< @/../code/python/src/algods/ds/queue.py#type [Python]

<<< @/../code/c/include/algods/ds/queue.h#type{c} [C]

<<< @/../code/cpp/include/algods/ds/queue.hpp#type{cpp} [C++]

<<< @/../code/rust/src/ds/queue.rs#type [Rust]

<<< @/../code/ts/src/ds/queue.ts#type [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/Queue.cs#type [C#]

:::

## 示例

::: code-group

<<< @/../code/python/tests/test_queue.py#usage [Python]

<<< @/../code/c/tests/test_queue.c#usage{c} [C]

<<< @/../code/cpp/tests/test_queue.cpp#usage{cpp} [C++]

<<< @/../code/rust/tests/queue.rs#usage [Rust]

<<< @/../code/ts/tests/queue.test.ts#usage [TypeScript]

<<< @/../code/csharp/tests/AlgorithmsLearn.Tests/QueueTests.cs#usage [C#]

:::

逐步执行：

| 步骤 | 操作 | 队列内容（队首在左） | 返回值 |
| --- | --- | --- | --- |
| 1 | 入队 1 | `[1]` | |
| 2 | 入队 2 | `[1, 2]` | |
| 3 | 入队 3 | `[1, 2, 3]` | |
| 4 | 出队 | `[2, 3]` | `1` |
| 5 | 出队 | `[3]` | `2` |

出队顺序 `1, 2` 和入队顺序一致，这正是 FIFO，和栈完全相反。

## 各语言差异

| 语言 | 扩容失败 / 空队列怎么处理 |
| --- | --- |
| Python / C++ / TypeScript / C# | 抛异常 |
| Rust | 返回 `Option<T>`，空队列是 `None` |
| C | 返回 `bool`，结果通过指针参数带回 |

容器类型也各不相同：Python 用 `list`，C++ 用 `std::vector`，Rust 用 `Vec<T>`，
TypeScript 用 `T[]`，C# 用 `T[]`，C 用 `malloc` 出来的裸数组。
只有 C 需要手动 `free`；其他语言自动回收。

## 常见坑

::: warning 用数组开头当队首
`pop(0)` 会把后面所有元素往前挪一格，是 O(n)，队列会退化成 O(n²)。
环形缓冲区用 `head` 下标避免搬动数据。
:::

::: warning 扩容时忘了「展开」环形
绕回的队列里，数据可能横跨数组末尾和开头。
扩容时必须按从 `head` 开始的逻辑顺序拷贝，不能直接 `memcpy` 整块内存。
:::

::: warning 下标绕回要用取模
`head = (head + 1) % capacity`。忘记取模会让下标越界，
而且这种 bug 只有在队列跑满一圈之后才出现。
:::

## 练习

1. 给队列加一个 `back()` 查看队尾元素。
2. 实现 `clear()`，把队列恢复到初始状态但不释放数组。
3. 用两个栈实现一个队列（这是常见面试题）。
4. 用环形缓冲区实现一个固定容量的「丢弃最老元素」缓存。
