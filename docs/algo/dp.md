# 动态规划 Dynamic Programming

动态规划（DP）把一个大问题拆成许多小问题，**每个小问题只算一次**，把答案存进表里，
最后从表里读出大问题的答案。

## 先建立直觉

朴素递归算 `fib(5)` 时，`fib(3)` 会被反复算很多遍。DP 的做法是：
从 `fib(0)`、`fib(1)` 开始，按顺序把每个值算出来填进表，后面直接查表。
指数级的工作量瞬间变成线性。

**适用条件有两个**：

1. **重叠子问题**：同一个小问题会被反复遇到。
2. **最优子结构**：大问题的最优解由小问题的最优解组成。

## 自底向上填表

本页三个实现都用**表格法（tabulation）**：从最小的问题开始填，
保证填某一格时它依赖的格子已经有了最终值。没有递归，也没有增长的调用栈。

## 三个问题

| 问题 | 含义 | 复杂度 |
| --- | --- | --- |
| `coin_change` | 凑出金额需要的最少硬币数，凑不出返回 -1 | O(amount × 硬币种类) |
| `longest_common_subsequence` | 两个序列的最长公共子序列长度 | O(len(a) × len(b)) |
| `knapsack_01` | 容量限制下能装的最大价值，每件物品最多一次 | O(物品数 × 容量) |

::: tip 子序列不是子串
子序列**保持顺序但可以跳过元素**。`"AC"` 是 `"ABC"` 的子序列，`"CA"` 不是。
而子串必须连续。
:::

## 接口

各语言的函数名不同，但语义一致：C 用 `bool` + 输出参数，Rust 用 `Option`，
其余语言直接返回值或抛异常。

## 核心实现

::: code-group

<<< @/../code/python/src/algods/algo/dp.py#core [Python]

<<< @/../code/c/src/algo/dp.c#core{c} [C]

<<< @/../code/cpp/include/algods/algo/dp.hpp#core{cpp} [C++]

<<< @/../code/rust/src/algo/dp.rs#core [Rust]

<<< @/../code/ts/src/algo/dp.ts#core [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/Dp.cs#core [C#]

:::

## 示例

::: code-group

<<< @/../code/python/tests/test_dp.py#usage [Python]

<<< @/../code/c/tests/test_dp.c#usage{c} [C]

<<< @/../code/cpp/tests/test_dp.cpp#usage{cpp} [C++]

<<< @/../code/rust/tests/dp.rs#usage [Rust]

<<< @/../code/ts/tests/dp.test.ts#usage [TypeScript]

<<< @/../code/csharp/tests/AlgorithmsLearn.Tests/DpTests.cs#usage [C#]

:::

### 硬币兑换：为什么贪心会错

硬币 `[1, 3, 4]`，凑 6：

| 策略 | 结果 |
| --- | --- |
| 贪心（先拿最大的） | 4 + 1 + 1 = **3 枚** |
| DP（查表） | 3 + 3 = **2 枚** |

贪心只看眼前，DP 会把所有组合都考虑到。测试里专门用了这个例子——
贪心实现无法通过。

### 最长公共子序列的表

对 `a = [1,2,3]`、`b = [1,3]`：

| | 空 | 1 | 3 |
| --- | --- | --- | --- |
| **空** | 0 | 0 | 0 |
| **1** | 0 | 1 | 1 |
| **2** | 0 | 1 | 1 |
| **3** | 0 | 1 | 2 |

- 字符相等 → 取左上角 + 1（对角移动）
- 不相等 → 取上方和左方中较大的那个

右下角的 2 就是答案。

### 0/1 背包为什么内层循环要倒着走

`dp[w]` 表示容量 w 能取得的最大价值。处理每件物品时必须**从大到小**遍历容量：
如果从小到大，`dp[w-weight]` 可能已经在这一轮里加过这件物品，
于是同一件物品被拿了多次——那变成了「完全背包」，是另一个问题。

## 各语言差异

| 语言 | 表格类型 | 无效输入 |
| --- | --- | --- |
| C | `int*` 一维数组 + `int**` 二维 | 返回 `bool` |
| C++ | `std::vector<int>` / `vector<vector<int>>` | 抛异常 |
| Rust | `Vec<i32>` / `Vec<Vec<usize>>` | 返回 `Option` |
| Python / TS / C# | 列表 / 数组 / 二维数组 | 抛异常 |

C 版每个表都必须 `malloc` 并在所有返回路径上 `free`——包括失败路径。

## 常见坑

::: warning 把 DP 写成朴素递归
不存表就会指数级爆炸。判断标准：同一个子问题是否被反复计算。
:::

::: warning 背包内层循环方向写反
从大到小是 0/1 背包，从小到大是完全背包。一个符号之差，题意完全不同。
:::

::: warning 「凑不出」不是错误
`coin_change([2], 3)` 返回 `-1`（`None`）——这是合法答案，不是函数失败。
:::

## 练习

1. 把 LCS 的空间从 O(mn) 优化到 O(min(m,n))（只用两行）。
2. 实现「爬楼梯」：每次走 1 或 2 阶，n 阶有多少种走法。
3. 实现编辑距离（Levenshtein distance）。
4. 输出 LCS 本身，不只是长度（提示：从表右下角回溯）。
