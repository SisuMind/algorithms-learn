---
chapter: "第 11 章"
part: "算法 · 基础"
goal: "理解线性查找与二分查找的适用条件，尤其弄清「数组必须升序」为什么是二分查找不可省略的前提。"
prereqs:
  - "数组"
  - "递归"
difficulty: "入门"
readingTime: "约 12 分钟"
summary:
  - "线性查找不要求有序，最坏 O(n)，但实现最简单、对小数据常常够快。"
  - "二分查找每轮把候选区间减半，只需 O(log n) 次比较，但前提是数组升序。"
  - "迭代版只用 O(1) 空间；递归版时间相同，却要 O(log n) 的调用栈。"
nextHint: "排序与查找处理的是一组静态数据。接下来关系变复杂：先学会在图上一条路走到底的 DFS。"
---

# 查找 Searching

查找就是在一堆元素里找出目标值的位置。本页有三种方法。

## 先建立直觉

**线性查找**像在一排书里找一本：从第一本开始一本本看过去，直到找到或看完。

**二分查找**像查字典：翻开中间，看目标在左边还是右边，然后只看那一半，重复。
前提是**书必须按字母排好序**——这一点最重要，下文会反复强调。


## 图示

```mermaid
flowchart LR
  A["[1, 3, 5, 7, 9, 11, 13] 找 11"] --> B["lo=0 hi=6 mid=3 → 7 < 11"]
  B --> C["丢弃左半 → [9, 11, 13]"]
  C --> D["mid=4 → 9 < 11"]
  D --> E["mid=5 → 命中 11"]
```

## 复杂度

| 方法 | 时间 | 前提 |
| --- | --- | --- |
| 线性查找 | O(n) | 无 |
| 二分查找（迭代） | O(log n) | 数组必须升序 |
| 二分查找（递归） | O(log n) 时间，O(log n) 栈 | 同上 |

为什么是 O(log n)？每次比较都把范围减半。k 次比较后范围是 n/2^k，
要缩到 1 就需要 k ≈ log₂n 次。

::: warning 二分查找的前提是「已排序」
对未排序的数组，二分查找**不会报错**，它会安静地返回错误答案。
这是本页最重要的坑——调用方必须保证有序。
:::

## 接口

三种方法都返回目标下标，找不到返回 `-1`；Rust 用 `Option<usize>`。

## 核心实现

::: code-group

<<< @/../code/python/src/algods/algo/searching.py#core [Python]

<<< @/../code/c/src/algo/searching.c#core{c} [C]

<<< @/../code/cpp/include/algods/algo/searching.hpp#core{cpp} [C++]

<<< @/../code/rust/src/algo/searching.rs#core [Rust]

<<< @/../code/ts/src/algo/searching.ts#core [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/Searching.cs#core [C#]

:::

## 示例

::: code-group

<<< @/../code/python/tests/test_searching.py#usage [Python]

<<< @/../code/c/tests/test_searching.c#usage{c} [C]

<<< @/../code/cpp/tests/test_searching.cpp#usage{cpp} [C++]

<<< @/../code/rust/tests/searching.rs#usage [Rust]

<<< @/../code/ts/tests/searching.test.ts#usage [TypeScript]

<<< @/../code/csharp/tests/AlgorithmsLearn.Tests/SearchingTests.cs#usage [C#]

:::

二分查找 `[1, 3, 5, 7, 9, 11]` 里的 `9`：

| 步骤 | lo | hi | mid | a[mid] | 决策 |
| --- | --- | --- | --- | --- | --- |
| 1 | 0 | 5 | 2 | 5 | 5 < 9，去右半边，lo=3 |
| 2 | 3 | 5 | 4 | 9 | 命中，返回 4 |

6 个元素只用了 2 次比较；线性查找最坏要 6 次。

## 各语言差异

| 语言 | 找不到时 |
| --- | --- |
| Python / C / C++ / TypeScript / C# | `-1` |
| Rust | `None` |

`-1` 是安全的哨兵，因为它永远不可能是合法下标。Rust 没有负数下标，
所以 `Option<usize>` 是更自然的表达——它逼迫调用方处理「没找到」的情况。

## 为什么正确

线性查找从下标 0 依次比较，第一次命中就返回，因此返回的一定是目标**第一次**出现的位置；遍历完仍未命中则返回 -1（Rust 为 None）。

二分查找维持不变量：若目标存在于原数组，它必在当前区间 `[lo, hi]` 内。初始区间是整段数组；若 `a[mid] < target`，由升序性可知 `[lo, mid]` 都不可能是目标，新区间 `[mid+1, hi]` 仍包含目标；`a[mid] > target` 时对称。若相等则直接命中。

每次迭代区间严格缩小，必然终止；当区间为空时说明目标确实不存在。整个论证唯一依赖的性质就是**升序**——在无序数组上二分不会报错，只会安静地返回错误答案。

## 常见坑

::: warning `mid = (lo + hi) / 2` 可能溢出
`lo + hi` 超过整数范围时会溢出——这个 bug 在真实的标准库里存在了很多年。
正确写法是 `mid = lo + (hi - lo) / 2`，中间值永远落在 lo..hi 之内。
:::

::: warning 循环边界的差一错误
循环不变量是「如果目标存在，它一定在 `a[lo..hi]` 里」。
用半开区间时循环条件是 `lo < hi`，结束时 `lo == hi`；
用闭区间时是 `lo <= hi`，结束时 `lo > hi`。两种写法都对，混着写就错。
:::

::: warning 递归版不能用 O(1) 空间
递归版时间也是 O(log n)，但每层调用占一个栈帧，空间是 O(log n)。
迭代版才是 O(1) 空间，也不会栈溢出。
:::

## 分级练习

题目按难度分档，建议先独立完成「基础」，卡住时再展开每题的提示。

### 基础

1. 实现 `lower_bound`：返回第一个 ≥ 目标值的位置。
2. 实现 `upper_bound`：返回第一个 > 目标值的位置。

::: details 思路提示
1. a[mid] >= target 时记录 mid 并向左收缩。
2. 把 lower_bound 的条件改成 a[mid] > target。
:::

### 进阶

1. 在「先升序后降序」的数组里查找（提示：先找到峰值）。

::: details 思路提示
1. 先找到峰值下标，再在左升序段与右降序段分别二分。
:::

### 挑战

1. 用二分查找求一个单调递增函数的「答案」——比如求平方根的整数部分。

::: details 思路提示
1. 对候选 x 用 x*x <= n 作单调判定，二分最大的可行 x。
:::
