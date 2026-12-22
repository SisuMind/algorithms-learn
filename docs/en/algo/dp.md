---
chapter: "Chapter 14"
part: "Algorithms · Graphs and beyond"
goal: "Understand how overlapping subproblems and optimal substructure turn exponential recursion into a table, and why 0/1 knapsack iterates capacity backwards."
prereqs:
  - "Recursion"
  - "Arrays"
  - "Searching"
difficulty: "Intermediate"
readingTime: "~18 min"
summary:
  - "Dynamic programming computes each subproblem once and stores the result; it needs overlapping subproblems and optimal substructure."
  - "coin_change fills a 1D table, LCS a 2D table, and knapsack_01 a 1D table updated in reverse."
  - "\"Impossible to make\" is a valid answer (-1 / None), not an error; reversing the knapsack loop direction turns it into a different problem."
nextHint: "You now have the full arc from intuition, structure and complexity to correctness. Return to the roadmap to pick a practice route, or revisit any chapter in all six languages."
---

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


## Diagram

```mermaid
flowchart LR
  A["Original problem"] --> B["Break into overlapping subproblems"]
  B --> C["Solve each subproblem once"]
  C --> D["Store results in a table"]
  D --> E["Fill in dependency order → read answer"]
```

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

## Complexity at a glance

| Problem | Time | Space | Note |
| --- | --- | --- | --- |
| `coin_change` | <span class="complexity">O(amount × coin types)</span> | <span class="complexity">O(amount)</span> | dp[a] = fewest coins for amount a |
| `longest_common_subsequence` | <span class="complexity">O(len(a) × len(b))</span> | <span class="complexity">O(len(a) × len(b))</span> | Can be reduced to two rows |
| `knapsack_01` | <span class="complexity">O(items × capacity)</span> | <span class="complexity">O(capacity)</span> | 1D table updated backwards |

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

## Why it is correct

Dynamic programming requires two properties: **optimal substructure** (an optimal solution is built from optimal solutions to smaller instances) and **overlapping subproblems** (the same smaller instance recurs).

**Coin change**: let `dp[a]` be the fewest coins for amount a. The last coin of any optimal solution for a is some c, and removing it leaves a solution for `a - c`. Hence `dp[a] = min(dp[a - c] + 1)`. Filling amounts in increasing order guarantees every dependency is already optimal; an unreachable amount stays marked impossible and yields -1 / None.

**Longest common subsequence**: if `a[i-1] == b[j-1]`, both can be the final matched characters, so `dp[i][j] = dp[i-1][j-1] + 1`. Otherwise at least one final character is unused, so `dp[i][j] = max(dp[i-1][j], dp[i][j-1])`. These cases are exhaustive, so the maximum is optimal.

**0/1 knapsack**: for item i, `dp[w] = max(dp[w], dp[w - weight_i] + value_i)`. Iterating w **backwards** ensures `dp[w - weight_i]` still describes the state before item i was considered, so the item is used at most once. Forward iteration would allow reusing it — the unbounded knapsack problem.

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

## Graded exercises

Exercises are grouped by difficulty. Try Basic first, and expand a per-exercise hint only when stuck.

### Basic

1. Implement climbing stairs: 1 or 2 steps at a time, how many ways to reach n?

::: details Hint
1. The last step comes from i-1 or i-2, so dp[i] = dp[i-1] + dp[i-2].
:::

### Intermediate

1. Reduce LCS space from O(mn) to O(min(m,n)) using two rows.
2. Return the LCS itself, not just its length (hint: backtrack from the bottom-right cell).

::: details Hint
1. The current row needs three cells from the previous row; save upper-left before overwriting.
2. Backtrack from the bottom-right: move diagonally on a match, otherwise toward the larger of up and left.
:::

### Challenge

1. Implement edit distance (Levenshtein distance).

::: details Hint
1. Insert, delete and substitute correspond to the left, up and upper-left cells plus 1.
:::
