---
chapter: "第 6 章"
part: "数据结构 · 层次结构"
goal: "理解二叉最小堆的父子不变量，看懂数组下标如何表示一棵完全二叉树，以及上浮与下沉如何维护堆。"
prereqs:
  - "树"
  - "数组"
difficulty: "进阶"
readingTime: "约 15 分钟"
summary:
  - "最小堆是完全二叉树且父节点不大于孩子，因此根永远是全局最小值，peek 是 O(1)。"
  - "完全二叉树可以用数组紧凑存储：父节点 (i-1)/2，孩子 2i+1 与 2i+2，不需要指针。"
  - "插入向上调整、取出最小值后向下调整，都是沿一条高度路径走，耗时 O(log n)。"
nextHint: "树和堆擅长层次与最值；如果关系更任意、每个顶点可能有多个邻居，就需要图。下一章开始看图。"
---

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

## 为什么正确

最小堆的不变量是：对每个非根节点，其值不小于父节点的值。

**根一定是最小值**：沿任意节点到根的路径，每个父节点都不大于孩子，由传递性可知根不大于树中任何节点。因此 `peek` 直接读下标 0 就是 O(1)。

**上浮（push）**：新元素放在数组末尾以维持完全二叉树形状；若它小于父节点就交换。交换后新位置的上方不变，而下方子树中它仍不大于原来的父节点（因为新值更小），所以不变量沿路径恢复；遇到父节点不大于它时即可停止。

**下沉（pop）**：用末尾元素替换根，再反复与较小的孩子交换。选择较小孩子是因为只需修复与父节点的关系（新值 ≤ 两个孩子即可保证 ≤ 更大的那个）；终点处新值不大于两个孩子，不变量恢复。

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

## 分级练习

题目按难度分档，建议先独立完成「基础」，卡住时再展开每题的提示。

### 基础

1. 把最小堆改成最大堆。

::: details 思路提示
1. 把所有比较方向反过来，上浮比父节点大就换，下沉选较大孩子。
:::

### 进阶

1. 实现 `build_heap`：给一个无序数组，用 O(n) 而不是 O(n log n) 把它变成堆。

::: details 思路提示
1. 从最后一个非叶节点向前逐个下沉，叶节点已满足堆性质，总时间 O(n)。
:::

### 挑战

1. 实现 `top_k`：只保留最大的 k 个元素（用大小为 k 的最小堆）。
2. 用堆实现堆排序。

::: details 思路提示
1. 维护大小为 k 的最小堆；新元素大于堆顶时才替换堆顶。
2. 反复取出最小元素并把末尾元素放到根后下沉。
:::
