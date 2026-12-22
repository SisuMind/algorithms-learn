---
chapter: "第 10 章"
part: "算法 · 基础"
goal: "掌握 partition 如何把数组按基准值一分为二，并理解为什么快排平均 O(n log n) 却可能退化到 O(n²)。"
prereqs:
  - "递归"
  - "排序"
difficulty: "进阶"
readingTime: "约 15 分钟"
summary:
  - "partition 把小于等于 pivot 的元素放左边、大于 pivot 的放右边，并返回 pivot 的最终下标。"
  - "若每次划分较均衡，快排是 O(n log n) 且几乎原地；若每次都取到最值作 pivot，则退化成 O(n²)。"
  - "有序输入触发最坏情况的根源是固定选取末尾元素作 pivot，实践中靠随机化或三数取中化解。"
nextHint: "排好序之后，查找就快得多了。下一章看线性查找与二分查找，以及「有序」这个前提有多重要。"
---

# 快速排序 Quicksort

快速排序用**分治**：选一个基准值（pivot），把数组分成「比它小」和「比它大」两半，
然后递归地排这两半。

## 先建立直觉

想象整理一堆被打乱的试卷。你抽出一张作为标准（比如分数 75），
把比它低的放左边、比它高的放右边，然后分别在两堆里重复同样的操作。
几轮之后每堆都只剩一张，整体就有序了。

## 核心：partition

本页用 **Lomuto 划分法**：pivot 固定取当前区间的最后一个元素。

两个游标：

- `boundary`：小于等于 pivot 的区域到哪里结束
- `i`：正在扫描的位置

扫描过程中，遇到比 pivot 小的就把它换到 boundary 区域，boundary 前进一格。
扫描结束后把 pivot 换到 boundary 位置——这时它就在**最终的正确位置**上了。

```mermaid
flowchart LR
  A["小于 pivot 区"] --> B["大于 pivot 区"]
  B --> C["pivot（末尾）"]
  C -.->|"partition 之后"| D["pivot 落到最终位置"]
```

## 复杂度

| 情况 | 时间 | 原因 |
| --- | --- | --- |
| 平均 | O(n log n) | 每次大致对半分 |
| 最坏 | O(n²) | 每次都极不平衡——见下方警告 |
| 空间 | O(log n) | 递归栈；最坏 O(n) |
| 稳定性 | **不稳定** | 长距离交换会打乱相等元素 |

::: warning 最坏情况很容易触发
pivot 取最后一个元素时，对**已经有序**或**逆序**的输入，每次划分都只排除一个元素，
递归深度 n，复杂度 O(n²)。真实实现会随机选 pivot 或用三数取中——本页把它留作练习。
:::

## 接口

`partition(a, lo, hi)` 返回 pivot 最终的下标；`quicksort(a)` 排整个数组。
C 版本接收 `(int *a, size_t lo, size_t hi)`。

## 核心实现

::: code-group

<<< @/../code/python/src/algods/algo/quicksort.py#core [Python]

<<< @/../code/c/src/algo/quicksort.c#core{c} [C]

<<< @/../code/cpp/include/algods/algo/quicksort.hpp#core{cpp} [C++]

<<< @/../code/rust/src/algo/quicksort.rs#core [Rust]

<<< @/../code/ts/src/algo/quicksort.ts#core [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/Quicksort.cs#core [C#]

:::

## 示例

::: code-group

<<< @/../code/python/tests/test_quicksort.py#usage [Python]

<<< @/../code/c/tests/test_quicksort.c#usage{c} [C]

<<< @/../code/cpp/tests/test_quicksort.cpp#usage{cpp} [C++]

<<< @/../code/rust/tests/quicksort.rs#usage [Rust]

<<< @/../code/ts/tests/quicksort.test.ts#usage [TypeScript]

<<< @/../code/csharp/tests/AlgorithmsLearn.Tests/QuicksortTests.cs#usage [C#]

:::

逐步执行（对 `[3, 1, 2]` 做 partition，pivot 是 2）：

| 步骤 | 扫描到 | 操作 | 数组状态 |
| --- | --- | --- | --- |
| 1 | 3 | 3 > 2，不动 | `[3, 1, 2]` |
| 2 | 1 | 1 < 2，交换到左侧 | `[1, 3, 2]` |
| 3 | 结束 | pivot 换到 boundary=1 | `[1, 2, 3]` |

pivot `2` 现在位于下标 1，也就是它在最终有序数组中的位置——这就是 partition 的承诺。

## 各语言差异

| 语言 | 递归方式 | 错误约定 |
| --- | --- | --- |
| C | 显式 `lo`/`hi` 参数 | 无错误（数组操作） |
| C++ | 模板 + 显式区间 | 无错误 |
| Rust | 切片递归 | 下标用 `usize`，要小心下溢 |
| Python / TS / C# | 函数递归 | 越界参数抛出异常 |

C 和 Rust 用无符号下标时，`hi - 1` 在 `hi == 0` 会下溢。Rust 的测试里专门有一个用例
演示「先算出 hi 再借出可变引用」，否则借用检查器会拒绝。

## 为什么正确

`partition` 的不变量是：扫描过程中 `[lo, i]` 里的元素都 ≤ pivot，`(i, j)` 里的元素都 > pivot，`(j, hi)` 是尚未检查的区域。每遇到一个 ≤ pivot 的元素就把它换到 i+1 处，不变量得以保持。

扫描结束后把 pivot 换到 i+1，于是 pivot 左侧全 ≤ 它、右侧全 > 它，且返回的下标正是 pivot 的最终位置。

由归纳法，若 `quicksort` 对左右两段都能正确排序，那么「左段有序 + pivot + 右段有序」拼接起来整体有序；两段长度都严格小于原段，递归必然终止。

## 常见坑

::: warning 已经有序的输入会退化成 O(n²)
这是 Lomuto + 末尾 pivot 的固有弱点。测试里包含有序和逆序输入，就是为了触发这个分支。
:::

::: warning 相等元素全部堆到一边
全相等的数组也是最坏情况。Hoare 划分法对这种情况表现更好，但实现更复杂。
:::

::: warning 递归栈溢出
最坏情况递归 n 层。生产实现会先递归较小的一半，较大那半用循环处理，把深度压到 O(log n)。
:::

## 分级练习

题目按难度分档，建议先独立完成「基础」，卡住时再展开每题的提示。

### 基础

1. 改成 Hoare 划分法，比较交换次数。

::: details 思路提示
1. 两端向中间扫描，各自跳过不该交换的元素；注意返回下标的约定不同。
:::

### 进阶

1. 实现随机 pivot：先把它换到末尾，再调用现有 partition。
2. 实现三数取中选 pivot。

::: details 思路提示
1. 在 [lo, hi] 随机选下标 r，交换 a[r] 与 a[hi] 后复用现有 partition。
2. 取 lo、mid、hi 三处值的中位数，换到末尾再分区。
:::

### 挑战

1. 改写成尾递归形式，把栈深度限制在 O(log n)。

::: details 思路提示
1. 先递归较短的一半，较长的一半用 while 循环继续处理，栈深度 O(log n)。
:::
