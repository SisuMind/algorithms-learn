---
chapter: "第 8 章"
part: "算法 · 基础"
goal: "理解递归的基线条件与递推关系、调用栈如何工作，以及记忆化为什么能把指数级计算压成线性。"
prereqs:
  - "栈"
  - "函数与条件分支"
difficulty: "入门"
readingTime: "约 16 分钟"
summary:
  - "递归 = 基线条件 + 把问题化小；每次调用占用一个栈帧，所以递归空间与最大深度成正比。"
  - "朴素 fibonacci 重复计算同一个子问题，耗时 O(2ⁿ)；记忆化让每个子问题只算一次，降到 O(n)。"
  - "快速幂每次把指数减半，只需 O(log exp) 次乘法。"
nextHint: "掌握「把问题化小」之后，就可以系统地把一组数据排好序。下一章先比较三种思路不同的排序算法。"
---

# 递归 Recursion

递归就是**函数调用自己**。听起来像循环论证，但只要设计正确，它是表达某些问题最自然的方式。

## 先建立直觉

想想俄罗斯套娃：打开一个，里面是一个更小的同样的娃娃，直到最后一个打不开为止。
递归函数也是如此：

- **基线条件**（base case）：能直接回答的最小情况，不再递归。
- **递归步骤**：把问题变小，然后调用自己。

两个都必须有。缺基线条件就永远停不下来，调用栈一路增长直到**栈溢出**。

## 调用栈是什么

每次函数调用都会创建一个「栈帧」，保存参数和返回地址。
递归时栈帧层层叠上去，到达基线条件后再逐层返回、逐层弹出。

```mermaid
flowchart TB
  A["factorial(3)"] --> B["factorial(2)"]
  B --> C["factorial(1)"]
  C --> D["factorial(0) = 1"]
  D -.->|"返回 1"| C
  C -.->|"返回 2"| B
  B -.->|"返回 6"| A
```

画一次调用栈，是理解递归最快的方法。

## 本页的五个函数

| 函数 | 作用 | 复杂度 |
| --- | --- | --- |
| `factorial(n)` | n!，0! = 1 | O(n) |
| `fibonacci(n)` | 朴素递归，fib(0)=0, fib(1)=1 | O(2ⁿ) |
| `fibonacci_memo(n)` | 同上，但记忆化 | O(n) |
| `power(base, exp)` | 快速幂（反复平方） | O(log exp) |
| `sum_list(values)` | 递归求和，空列表为 0 | O(n) |

## 接口

负数输入必须被拒绝，不能递归进无限 downward 链。各语言的拒绝方式不同：
Python / C++ / TypeScript / C# 抛异常，Rust 返回 `Option`，C 返回 `bool` 加输出参数。

## 复杂度速查

| 函数 | 时间复杂度 | 额外空间 | 说明 |
| --- | --- | --- | --- |
| `factorial(n)` | <span class="complexity">O(n)</span> | <span class="complexity">O(n)</span> | 深度为 n 的调用栈 |
| `fibonacci(n)` | <span class="complexity">O(2ⁿ)</span> | <span class="complexity">O(n)</span> | 子问题被反复重算 |
| `fibonacci_memo(n)` | <span class="complexity">O(n)</span> | <span class="complexity">O(n)</span> | 每个 n 只算一次 |
| `power(base, exp)` | <span class="complexity">O(log exp)</span> | <span class="complexity">O(1)</span> | 本页用循环反复平方 |
| `sum_list(values)` | <span class="complexity">O(n)</span> | <span class="complexity">O(n)</span> | 每个元素一次调用 |

## 核心实现

::: code-group

<<< @/../code/python/src/algods/algo/recursion.py#core [Python]

<<< @/../code/c/src/algo/recursion.c#core{c} [C]

<<< @/../code/cpp/include/algods/algo/recursion.hpp#core{cpp} [C++]

<<< @/../code/rust/src/algo/recursion.rs#core [Rust]

<<< @/../code/ts/src/algo/recursion.ts#core [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/Recursion.cs#core [C#]

:::

## 示例

::: code-group

<<< @/../code/python/tests/test_recursion.py#usage [Python]

<<< @/../code/c/tests/test_recursion.c#usage{c} [C]

<<< @/../code/cpp/tests/test_recursion.cpp#usage{cpp} [C++]

<<< @/../code/rust/tests/recursion.rs#usage [Rust]

<<< @/../code/ts/tests/recursion.test.ts#usage [TypeScript]

<<< @/../code/csharp/tests/AlgorithmsLearn.Tests/RecursionTests.cs#usage [C#]

:::

逐步执行 `factorial(3)`：

| 步骤 | 调用 | 是否基线 | 结果 |
| --- | --- | --- | --- |
| 1 | factorial(3) | 否 | 3 × factorial(2) |
| 2 | factorial(2) | 否 | 2 × factorial(1) |
| 3 | factorial(1) | 否 | 1 × factorial(0) |
| 4 | factorial(0) | **是** | 1 |
| 5 | 逐层返回 | | 1 → 2 → 6 |

## 各语言差异

| 语言 | 无效输入 | 备注 |
| --- | --- | --- |
| C | `bool` + 输出参数 | 结果用 `long`，20! 以内安全 |
| C++ | 抛 `invalid_argument` | 用 `long long` |
| Rust | 返回 `Option<i64>` | 不 panic |
| Python | 抛 `ValueError` | 默认递归上限约 1000 |
| TypeScript | 抛 `RangeError` | |
| C# | 抛 `ArgumentOutOfRangeException` | |

## 为什么正确

递归证明的标准工具是**数学归纳法**：先证基线条件正确，再假设对更小的输入正确，推出当前输入也正确。

以 `factorial` 为例：基线 `0! = 1` 正确；归纳步骤假设 `factorial(n-1) = (n-1)!`，则 `n * factorial(n-1) = n!`，成立。每次调用参数减一，必然触达基线，因此必定终止。

`power` 快速幂用「指数减半」递推：exp 为偶数时 `base^exp = (base*base)^(exp/2)`；为奇数时先提出一个 base，再递归处理偶数指数。指数每轮至少减半，所以只需 O(log exp) 轮。

`fibonacci_memo` 在首次算出 `fib(k)` 后把结果存起来，之后直接查表。k 从 0 到 n 共 n+1 个子问题，每个只计算一次，于是从 O(2ⁿ) 降为 O(n)。这正是动态规划的核心思想。

## 常见坑

::: warning 0! 是 1，不是 0
0 个因子相乘是「空积」，数学上定义为 1。写成 0 会让所有阶乘结果变成 0。
:::

::: warning 朴素 fibonacci 是 O(2ⁿ)
画 `fib(5)` 的调用树，会看到 `fib(3)`、`fib(2)` 反复出现。
记忆化把每个子问题只算一次，直接降到 O(n)。这就是动态规划的入口。
:::

::: warning 不要把递归当免费循环
每层调用占一个栈帧。Python 有默认递归上限（约 1000），
Rust 和 C 在深递归下会直接栈溢出。能写成循环时就写循环。
:::

## 分级练习

题目按难度分档，建议先独立完成「基础」，卡住时再展开每题的提示。

### 基础

1. 用递归实现二分查找，并和迭代版比较空间占用。

::: details 思路提示
1. 把 lo、hi 传进递归参数；注意 O(log n) 的调用栈开销。
:::

### 进阶

1. 实现汉诺塔，打印每一步。
2. 把 `power` 改成递归形式（而不是本页的循环形式）。

::: details 思路提示
1. 先移上面 n-1 个到辅助柱，再移最大盘到目标柱，最后移回 n-1 个。
2. exp 为偶数递归 (base*base, exp/2)，奇数先提取一个 base。
:::

### 挑战

1. 测量 `fibonacci(35)` 和 `fibonacci_memo(35)` 的耗时差。

::: details 思路提示
1. 先断言两个版本结果一致，再计时；朴素版调用次数是数千万级。
:::
