# 排序 Sorting

排序就是把一串元素按某种顺序重新排列——本页用升序。

## 先建立直觉

三种算法对应三种完全不同的思路：

- **插入排序**：像整理一手扑克牌。左手是已经排好的牌，每次从右手拿一张插进正确位置。
- **选择排序**：每次从剩下的牌里挑最小的，放到前面。
- **归并排序**：把牌分成两半，各自排好，再把两摞有序的牌合并成一摞。

它们都能排对，但代价和承诺不一样。

## 「稳定」是什么意思

这是初学者最容易忽略的概念。**稳定排序**指：两个相等的元素，排完之后仍保持它们在输入中的先后顺序。

排序一摞数字时看不出区别——两个 5 交换了你也不知道。
但如果排的是「学生记录」，先按姓名排、再按年龄排，稳定排序会让同年龄的学生保持姓名顺序；
不稳定排序就可能把顺序打乱。

## 复杂度对比

| 算法 | 最好 | 平均 | 最坏 | 额外空间 | 稳定 |
| --- | --- | --- | --- | --- | --- |
| 插入排序 | O(n) | O(n²) | O(n²) | O(1) | 是 |
| 选择排序 | O(n²) | O(n²) | O(n²) | O(1) | 否 |
| 归并排序 | O(n log n) | O(n log n) | O(n log n) | O(n) | 是 |

插入排序在「已经基本有序」时特别快，所以常作为高级排序最后一步的收尾。
归并排序的稳定 O(n log n) 代价是 O(n) 的额外内存。

## 接口

::: tip 各语言的接口不完全一样
C 的函数接收 `(int *a, size_t n)`；C++ 提供模板版 `*_by` 以支持自定义比较；
Rust 的函数是泛型 `T: Ord`；TypeScript 和 Python 支持传入 key 函数。
:::

## 核心实现

::: code-group

<<< @/../code/python/src/algods/algo/sorting.py#core [Python]

<<< @/../code/c/src/algo/sorting.c#core{c} [C]

<<< @/../code/cpp/include/algods/algo/sorting.hpp#core{cpp} [C++]

<<< @/../code/rust/src/algo/sorting.rs#core [Rust]

<<< @/../code/ts/src/algo/sorting.ts#core [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/Sorting.cs#core [C#]

:::

## 示例

::: code-group

<<< @/../code/python/tests/test_sorting.py#usage [Python]

<<< @/../code/c/tests/test_sorting.c#usage{c} [C]

<<< @/../code/cpp/tests/test_sorting.cpp#usage{cpp} [C++]

<<< @/../code/rust/tests/sorting.rs#usage [Rust]

<<< @/../code/ts/tests/sorting.test.ts#usage [TypeScript]

<<< @/../code/csharp/tests/AlgorithmsLearn.Tests/SortingTests.cs#usage [C#]

:::

逐步执行（插入排序处理 `[5, 2, 9, 1]`）：

| 步骤 | 已排好的前缀 | 操作 |
| --- | --- | --- |
| 1 | `[5]` | 单个元素天然有序 |
| 2 | `[2, 5]` | 把 2 插到 5 前面 |
| 3 | `[2, 5, 9]` | 9 已经在正确位置 |
| 4 | `[1, 2, 5, 9]` | 1 一路插到最前面 |

::: warning 稳定性测试里的 label 不能本身有序
如果相等 key 的 label 本来就是升序，就算排序不稳定测试也会通过。
本项目的测试故意让 label 乱序（例如 key 为 2 的 label 是 30、10、50），
这样只有真正稳定的实现才能通过。
:::

## 各语言差异

| 语言 | 怎么支持自定义比较 |
| --- | --- |
| Python | `key=` 函数 |
| C | 不支持——只排 `int` |
| C++ | 模板 `*_by(a, less)` |
| Rust | 泛型 `T: Ord` |
| TypeScript | `keyOf` 函数重载 |
| C# | 泛型 `*_By<T>(a, keyOf)` |

Python 的 `merge_sort` **不修改**输入而是返回新列表；其他语言都在原数组上排序。
看示例时留意这一点。

## 常见坑

::: warning 插入排序的 `>` 写成 `>=`
相等元素就会交换位置，稳定性立刻丢失。这一个字符是稳定与不稳定的分界线。
:::

::: warning 归并时从右边先取相等元素
合并两个有序半区时，相等必须取左边——左边代表原输入中更靠前的元素。
:::

::: warning 下标用 `size_t` 时的下溢
C / C++ 里 `j - 1` 当 `j == 0` 会绕成巨大的数。必须先判断 `j > 0`。
:::

## 练习

1. 实现冒泡排序，并与插入排序比较交换次数。
2. 把归并排序改成原地版本（很难，需要复杂的元素搬移）。
3. 实现一个「几乎有序」的测试：只有 k 个元素偏离位置，测量插入排序的优势。
4. 给 C 版本加一个带比较函数的排序 API。
