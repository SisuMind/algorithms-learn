# 查找 Searching

查找就是在一堆元素里找出目标值的位置。本页有三种方法。

## 先建立直觉

**线性查找**像在一排书里找一本：从第一本开始一本本看过去，直到找到或看完。

**二分查找**像查字典：翻开中间，看目标在左边还是右边，然后只看那一半，重复。
前提是**书必须按字母排好序**——这一点最重要，下文会反复强调。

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

## 练习

1. 实现 `lower_bound`：返回第一个 ≥ 目标值的位置。
2. 实现 `upper_bound`：返回第一个 > 目标值的位置。
3. 在「先升序后降序」的数组里查找（提示：先找到峰值）。
4. 用二分查找求一个单调递增函数的「答案」——比如求平方根的整数部分。
