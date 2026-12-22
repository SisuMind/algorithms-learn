# 堆 Heap

这里说的是**二叉最小堆**：一个用数组表示的完全二叉树，每个父节点都不大于它的两个孩子。

## 先建立直觉

想象一堆任务，每个都有优先级。你不需要它们完全排好序，
只需要在任何时候都能**立刻拿到最紧急的那个**，并且插入新任务要快。

堆就是这个工具。它的规则比「排序」弱得多：**只保证父节点 ≤ 孩子**，
不保证兄弟之间有任何顺序。正是这个「弱保证」让它便宜。

## 数组里的树

堆不用节点对象，也不用指针。整棵树藏在一个普通数组里，位置就是隐含的结构：

| 当前下标 `i` | 位置 |
| --- | --- |
| 父节点 | `(i - 1) / 2`（整数除法） |
| 左孩子 | `2 * i + 1` |
| 右孩子 | `2 * i + 2` |

这个映射是理解堆的关键——树是「想出来的」，数组才是真的。

```mermaid
flowchart TB
  A["下标 0: 1"] --> B["下标 1: 3"]
  A --> C["下标 2: 2"]
  B --> D["下标 3: 7"]
  B --> E["下标 4: 5"]
  A -.->|"数组"| F["[1, 3, 2, 7, 5]"]
```

## 复杂度

| 操作 | 时间 | 说明 |
| --- | --- | --- |
| 插入 `push` | O(log n) | 放到末尾，然后向上调整 |
| 取出最小 `pop` | O(log n) | 用末尾元素替换根，然后向下调整 |
| 看最小 `peek` | O(1) | 根就是最小值 |
| 空间 | O(n) | 一个数组 |

## 核心实现

::: code-group

<<< @/../code/python/src/algods/ds/heap.py#core [Python]

<<< @/../code/c/src/ds/heap.c#core{c} [C]

<<< @/../code/cpp/include/algods/ds/heap.hpp#core{cpp} [C++]

<<< @/../code/rust/src/ds/heap.rs#core [Rust]

<<< @/../code/ts/src/ds/heap.ts#core [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/Heap.cs#core [C#]

:::

## 数据布局

::: code-group

<<< @/../code/python/src/algods/ds/heap.py#type [Python]

<<< @/../code/c/include/algods/ds/heap.h#type{c} [C]

<<< @/../code/cpp/include/algods/ds/heap.hpp#type{cpp} [C++]

<<< @/../code/rust/src/ds/heap.rs#type [Rust]

<<< @/../code/ts/src/ds/heap.ts#type [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/Heap.cs#type [C#]

:::

## 示例

::: code-group

<<< @/../code/python/tests/test_heap.py#usage [Python]

<<< @/../code/c/tests/test_heap.c#usage{c} [C]

<<< @/../code/cpp/tests/test_heap.cpp#usage{cpp} [C++]

<<< @/../code/rust/tests/heap.rs#usage [Rust]

<<< @/../code/ts/tests/heap.test.ts#usage [TypeScript]

<<< @/../code/csharp/tests/AlgorithmsLearn.Tests/HeapTests.cs#usage [C#]

:::

逐步执行（插入 `5, 2, 9, 1`）：

| 步骤 | 操作 | 内部数组 | 说明 |
| --- | --- | --- | --- |
| 1 | push 5 | `[5]` | 根 |
| 2 | push 2 | `[2, 5]` | 2 上浮到根 |
| 3 | push 9 | `[2, 5, 9]` | 9 比父节点大，不动 |
| 4 | push 1 | `[1, 2, 9, 5]` | 1 一路浮到根 |
| 5 | pop | 返回 `1` | 末尾 5 移到根，再下沉 |

连续 pop 会得到 `1, 2, 5, 9`——**升序**。这是验证堆性质最有力的方法：
只要结果不是升序，向下调整一定写错了。

## 各语言差异

| 语言 | 空堆怎么处理 |
| --- | --- |
| Python / C++ / TypeScript / C# | 抛异常 |
| Rust | 返回 `Option<T>` |
| C | 返回 `bool`，结果通过指针带回 |

存储也不同：Python 用 `list`，C++ 用 `std::vector`，Rust 用 `Vec<T>`，
TypeScript 用 `number[]`，C# 用 `List<int>`，C 用自己管理的动态数组。
只有 C 要手动 `free`。

## 常见坑

::: warning 把堆当成排序好的数组
堆只保证父节点 ≤ 孩子，不保证整体有序。`[1, 3, 2]` 是合法的堆但不是有序数组。
想拿到全部有序元素，要反复 pop。
:::

::: warning 向下调整时选错孩子
必须和**两个孩子中较小的那个**交换。如果和较大的交换，较小的孩子就会跑到父节点下面，
堆性质立刻被破坏。
:::

::: warning 下标越界
右孩子 `2*i+2` 可能超出范围。调整循环里必须先检查下标，否则会读到数组外。
:::

## 练习

1. 把最小堆改成最大堆。
2. 实现 `build_heap`：给一个无序数组，用 O(n) 而不是 O(n log n) 把它变成堆。
3. 实现 `top_k`：只保留最大的 k 个元素（用大小为 k 的最小堆）。
4. 用堆实现堆排序。
