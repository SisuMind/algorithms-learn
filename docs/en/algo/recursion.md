---
chapter: "Chapter 8"
part: "Algorithms · Foundations"
goal: "Understand base cases, recurrences and the call stack, and see why memoisation turns exponential work into linear work."
prereqs:
  - "Stack"
  - "Functions and conditionals"
difficulty: "Beginner"
readingTime: "~16 min"
summary:
  - "Recursion = a base case plus a rule that shrinks the problem; each call costs a stack frame, so space scales with maximum depth."
  - "Naive fibonacci recomputes the same subproblems in O(2ⁿ); memoisation computes each once in O(n)."
  - "Exponentiation by squaring halves the exponent each round, needing only O(log exp) multiplications."
nextHint: "Once you can break a problem into smaller ones, you can sort a whole collection. Next: three sorting algorithms with very different ideas."
---

# Recursion

Recursion means **a function calling itself**. It sounds circular, but with the right design it is
the most natural way to express some problems.

## Intuition first

Think of Russian dolls: open one and there is a smaller identical doll inside, until the last one
cannot be opened. A recursive function works the same way:

- **Base case**: the smallest case you can answer directly, with no further recursion.
- **Recursive step**: shrink the problem and call yourself.

You need both. Without a base case the calls never stop and the stack grows until it overflows.

## What the call stack does

Every function call creates a **stack frame** holding its parameters and return address.
Recursive calls stack frames on top of each other; once the base case returns, the frames unwind.

```mermaid
flowchart TB
  A["factorial(3)"] --> B["factorial(2)"]
  B --> C["factorial(1)"]
  C --> D["factorial(0) = 1"]
  D -.->|"returns 1"| C
  C -.->|"returns 2"| B
  B -.->|"returns 6"| A
```

Drawing the stack once is the fastest way to understand recursion.

## The five functions on this page

| Function | Purpose | Complexity |
| --- | --- | --- |
| `factorial(n)` | n!, with 0! = 1 | O(n) |
| `fibonacci(n)` | naive recursion, fib(0)=0, fib(1)=1 | O(2ⁿ) |
| `fibonacci_memo(n)` | same values, memoised | O(n) |
| `power(base, exp)` | exponentiation by squaring | O(log exp) |
| `sum_list(values)` | recursive sum; empty is 0 | O(n) |

## Signatures

Negative input must be rejected — never allowed to recurse downwards forever. Each language has
its own convention: Python / C++ / TypeScript / C# throw, Rust returns `Option`, C returns `bool`
plus an out-parameter.

## Complexity at a glance

| Function | Time | Extra space | Note |
| --- | --- | --- | --- |
| `factorial(n)` | <span class="complexity">O(n)</span> | <span class="complexity">O(n)</span> | Call stack of depth n |
| `fibonacci(n)` | <span class="complexity">O(2ⁿ)</span> | <span class="complexity">O(n)</span> | Subproblems recomputed |
| `fibonacci_memo(n)` | <span class="complexity">O(n)</span> | <span class="complexity">O(n)</span> | Each n computed once |
| `power(base, exp)` | <span class="complexity">O(log exp)</span> | <span class="complexity">O(1)</span> | Iterative squaring here |
| `sum_list(values)` | <span class="complexity">O(n)</span> | <span class="complexity">O(n)</span> | One call per element |

## Core implementation

::: code-group

<<< @/../code/python/src/algods/algo/recursion.py#core [Python]

<<< @/../code/c/src/algo/recursion.c#core{c} [C]

<<< @/../code/cpp/include/algods/algo/recursion.hpp#core{cpp} [C++]

<<< @/../code/rust/src/algo/recursion.rs#core [Rust]

<<< @/../code/ts/src/algo/recursion.ts#core [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/Recursion.cs#core [C#]

:::

## Sample

::: code-group

<<< @/../code/python/tests/test_recursion.py#usage [Python]

<<< @/../code/c/tests/test_recursion.c#usage{c} [C]

<<< @/../code/cpp/tests/test_recursion.cpp#usage{cpp} [C++]

<<< @/../code/rust/tests/recursion.rs#usage [Rust]

<<< @/../code/ts/tests/recursion.test.ts#usage [TypeScript]

<<< @/../code/csharp/tests/AlgorithmsLearn.Tests/RecursionTests.cs#usage [C#]

:::

Step by step for `factorial(3)`:

| Step | Call | Base case? | Result |
| --- | --- | --- | --- |
| 1 | factorial(3) | no | 3 × factorial(2) |
| 2 | factorial(2) | no | 2 × factorial(1) |
| 3 | factorial(1) | no | 1 × factorial(0) |
| 4 | factorial(0) | **yes** | 1 |
| 5 | unwind | | 1 → 2 → 6 |

## Language differences

| Language | Invalid input | Notes |
| --- | --- | --- |
| C | `bool` + out-parameter | result in `long`; safe up to 20! |
| C++ | throws `invalid_argument` | uses `long long` |
| Rust | returns `Option<i64>` | no panic |
| Python | raises `ValueError` | default recursion limit ~1000 |
| TypeScript | throws `RangeError` | |
| C# | throws `ArgumentOutOfRangeException` | |

## Why it is correct

The standard proof tool for recursion is **mathematical induction**: prove the base case, then assume correctness for smaller inputs and deduce correctness for the current one.

For `factorial`: the base `0! = 1` is correct; for the inductive step, if `factorial(n-1) = (n-1)!` then `n * factorial(n-1) = n!`. The argument decreases by one each call, so the base case is always reached and the recursion terminates.

`power` uses a halving recurrence: for even `exp`, `base^exp = (base*base)^(exp/2)`; for odd `exp`, factor out one `base` first and then halve. The exponent at least halves each round, giving O(log exp) rounds.

`fibonacci_memo` stores each `fib(k)` on first computation and looks it up thereafter. There are only n+1 distinct subproblems for k = 0..n, each solved once — reducing O(2ⁿ) to O(n). This is the central idea of dynamic programming.

## Pitfalls

::: warning 0! is 1, not 0
The product of no factors is the empty product, defined as 1. Writing 0 zeroes every factorial.
:::

::: warning Naive fibonacci is O(2ⁿ)
Draw the call tree for `fib(5)`: `fib(3)` and `fib(2)` appear repeatedly.
Memoisation computes each subproblem once, dropping it to O(n). This is the gateway to dynamic
programming.
:::

::: warning Recursion is not a free loop
Each call costs a stack frame. Python has a default recursion limit (~1000); Rust and C overflow
on deep recursion. Use a loop when you can.
:::

## Graded exercises

Exercises are grouped by difficulty. Try Basic first, and expand a per-exercise hint only when stuck.

### Basic

1. Implement recursive binary search and compare its space use with the iterative version.

::: details Hint
1. Pass lo and hi as parameters; note the O(log n) call-stack cost.
:::

### Intermediate

1. Implement the Tower of Hanoi, printing each move.
2. Rewrite `power` recursively (the page's version uses a loop).

::: details Hint
1. Move n-1 to the auxiliary peg, move the largest to the target, then move n-1 onto it.
2. For even exp recurse on (base*base, exp/2); for odd exp factor out one base first.
:::

### Challenge

1. Time `fibonacci(35)` against `fibonacci_memo(35)`.

::: details Hint
1. Assert equal results first, then time both; the naive version makes tens of millions of calls.
:::
