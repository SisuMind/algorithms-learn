# Dynamic Programming

Dynamic programming (DP) breaks a big problem into smaller ones, **computes each small problem
once**, stores the answer in a table, and reads the final answer from that table.

## Intuition first

Naive recursion for `fib(5)` recomputes `fib(3)` many times. DP instead starts at `fib(0)` and
`fib(1)`, fills the table in order, and looks values up afterwards. Exponential work becomes linear.

**Two conditions make DP applicable**:

1. **Overlapping subproblems** — the same small problem is encountered repeatedly.
2. **Optimal substructure** — the best answer to the big problem is built from best answers to
   smaller ones.

## Bottom-up tabulation

All three implementations here use **tabulation**: fill the table from the smallest problem upward,
so every cell depends only on cells already finalised. No recursion, no growing call stack.

## The three problems

| Problem | Meaning | Complexity |
| --- | --- | --- |
| `coin_change` | fewest coins to make an amount, `-1` if impossible | O(amount × coin types) |
| `longest_common_subsequence` | length of the longest common subsequence | O(len(a) × len(b)) |
| `knapsack_01` | max value within capacity, each item at most once | O(items × capacity) |

::: tip A subsequence is not a substring
A subsequence **keeps order but may skip elements**. `"AC"` is a subsequence of `"ABC"`;
`"CA"` is not. A substring must be contiguous.
:::

## Signatures

Function names differ across languages but semantics match: C uses `bool` plus an out-parameter,
Rust uses `Option`, the rest return values or throw.

## Core implementation

::: code-group

<<< @/../code/python/src/algods/algo/dp.py#core [Python]

<<< @/../code/c/src/algo/dp.c#core{c} [C]

<<< @/../code/cpp/include/algods/algo/dp.hpp#core{cpp} [C++]

<<< @/../code/rust/src/algo/dp.rs#core [Rust]

<<< @/../code/ts/src/algo/dp.ts#core [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/Dp.cs#core [C#]

:::

## Sample

::: code-group

<<< @/../code/python/tests/test_dp.py#usage [Python]

<<< @/../code/c/tests/test_dp.c#usage{c} [C]

<<< @/../code/cpp/tests/test_dp.cpp#usage{cpp} [C++]

<<< @/../code/rust/tests/dp.rs#usage [Rust]

<<< @/../code/ts/tests/dp.test.ts#usage [TypeScript]

<<< @/../code/csharp/tests/AlgorithmsLearn.Tests/DpTests.cs#usage [C#]

:::

### Coin change: why greedy fails

Coins `[1, 3, 4]`, amount 6:

| Strategy | Result |
| --- | --- |
| Greedy (take the biggest first) | 4 + 1 + 1 = **3 coins** |
| DP (table lookup) | 3 + 3 = **2 coins** |

Greedy only looks at the moment; DP considers every combination. The tests use exactly this case —
a greedy implementation cannot pass.

### The LCS table

For `a = [1,2,3]`, `b = [1,3]`:

| | empty | 1 | 3 |
| --- | --- | --- | --- |
| **empty** | 0 | 0 | 0 |
| **1** | 0 | 1 | 1 |
| **2** | 0 | 1 | 1 |
| **3** | 0 | 1 | 2 |

- Matching elements → take the top-left + 1 (diagonal move)
- Otherwise → take the larger of the cell above and the cell to the left

The bottom-right 2 is the answer.

### Why the knapsack inner loop runs backwards

`dp[w]` is the best value at capacity w. Each item must be processed from **large capacity down**:
going up would let `dp[w-weight]` already include the current item in this same pass, so the item
would be taken repeatedly — that is the *unbounded* knapsack, a different problem.

## Language differences

| Language | Table type | Invalid input |
| --- | --- | --- |
| C | `int*` / `int**` | returns `bool` |
| C++ | `std::vector<int>` / nested vectors | throws |
| Rust | `Vec<i32>` / `Vec<Vec<usize>>` | returns `Option` |
| Python / TS / C# | lists / arrays / 2-D arrays | throws |

The C version must `malloc` every table and `free` it on **every** return path, including failures.

## Pitfalls

::: warning Writing DP as plain recursion
Without a table it is exponential. The tell-tale sign: the same subproblem computed repeatedly.
:::

::: warning Reversing the knapsack loop
Descending means 0/1 knapsack; ascending means unbounded knapsack. One sign changes the problem.
:::

::: warning "Impossible" is not an error
`coin_change([2], 3)` returning `-1` (`None`) is a valid answer, not a function failure.
:::

## Exercises

1. Reduce LCS space from O(mn) to O(min(m,n)) using two rows.
2. Implement climbing stairs: 1 or 2 steps at a time, how many ways to reach n?
3. Implement edit distance (Levenshtein distance).
4. Return the LCS itself, not just its length (hint: backtrack from the bottom-right cell).
