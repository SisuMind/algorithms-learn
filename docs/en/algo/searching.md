---
chapter: "Chapter 11"
part: "Algorithms · Foundations"
goal: "Compare linear and binary search, and understand why sorted input is a non-negotiable precondition for binary search."
prereqs:
  - "Arrays"
  - "Recursion"
difficulty: "Beginner"
readingTime: "~12 min"
summary:
  - "Linear search needs no ordering, costs O(n) worst case, and is simplest for small arrays."
  - "Binary search halves the candidate range each round in O(log n), but only on sorted input."
  - "The iterative form uses O(1) space; the recursive form has the same time but O(log n) stack space."
nextHint: "Sorting and searching work on a flat collection. Next the structure gets more complex: DFS, walking a graph as deep as possible."
---

# Searching

Searching finds the position of a target value in a collection. This page covers three methods.

## Intuition first

**Linear search** is like scanning a row of books one by one until you find the right one.

**Binary search** is like using a dictionary: open the middle, decide whether the target is in the
left or right half, discard the other half, and repeat. The precondition is that **the book must
already be sorted** — that is the single most important point on this page.


## Diagram

```mermaid
flowchart LR
  A["[1, 3, 5, 7, 9, 11, 13] find 11"] --> B["lo=0 hi=6 mid=3 → 7 < 11"]
  B --> C["Drop left half → [9, 11, 13]"]
  C --> D["mid=4 → 9 < 11"]
  D --> E["mid=5 → found 11"]
```

## Complexity

| Method | Time | Precondition |
| --- | --- | --- |
| Linear search | O(n) | none |
| Binary search (iterative) | O(log n) | array sorted ascending |
| Binary search (recursive) | O(log n) time, O(log n) stack | same |

Why O(log n)? Each comparison halves the range. After k comparisons the range is n/2^k, so
reaching one element takes about log₂n steps.

::: warning Binary search requires sorted input
On an unsorted array binary search **does not throw** — it silently returns a wrong answer.
This is the page's biggest trap: the caller must guarantee the ordering.
:::

## Signatures

All three return the target index, or `-1` when absent; Rust uses `Option<usize>`.

## Core implementation

::: code-group

<<< @/../code/python/src/algods/algo/searching.py#core [Python]

<<< @/../code/c/src/algo/searching.c#core{c} [C]

<<< @/../code/cpp/include/algods/algo/searching.hpp#core{cpp} [C++]

<<< @/../code/rust/src/algo/searching.rs#core [Rust]

<<< @/../code/ts/src/algo/searching.ts#core [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/Searching.cs#core [C#]

:::

## Sample

::: code-group

<<< @/../code/python/tests/test_searching.py#usage [Python]

<<< @/../code/c/tests/test_searching.c#usage{c} [C]

<<< @/../code/cpp/tests/test_searching.cpp#usage{cpp} [C++]

<<< @/../code/rust/tests/searching.rs#usage [Rust]

<<< @/../code/ts/tests/searching.test.ts#usage [TypeScript]

<<< @/../code/csharp/tests/AlgorithmsLearn.Tests/SearchingTests.cs#usage [C#]

:::

Binary search for `9` in `[1, 3, 5, 7, 9, 11]`:

| Step | lo | hi | mid | a[mid] | Decision |
| --- | --- | --- | --- | --- | --- |
| 1 | 0 | 5 | 2 | 5 | 5 < 9, go right, lo=3 |
| 2 | 3 | 5 | 4 | 9 | found, return 4 |

Six elements took two comparisons; linear search would need up to six.

## Language differences

| Language | When not found |
| --- | --- |
| Python / C / C++ / TypeScript / C# | `-1` |
| Rust | `None` |

`-1` is a safe sentinel because it can never be a valid index. Rust has no negative indices, so
`Option<usize>` is the natural choice — and it forces the caller to handle "not found".

## Why it is correct

Linear search compares from index 0 upward and returns on the first hit, so it returns the **first** occurrence of the target; if the scan finishes without a match it returns -1 (None in Rust).

Binary search maintains the invariant: if the target exists in the original array, it lies in the current range `[lo, hi]`. Initially that is the whole array. If `a[mid] < target`, sorted order implies nothing in `[lo, mid]` can match, so `[mid+1, hi]` still contains the target; the greater case is symmetric. Equality returns immediately.

The range shrinks strictly each round, so the loop terminates; an empty range proves the target is absent. The entire argument rests on **sorted order** — on unsorted input binary search does not fail loudly, it quietly returns a wrong answer.

## Pitfalls

::: warning `mid = (lo + hi) / 2` can overflow
When `lo + hi` exceeds the integer range, the result wraps — a bug that survived in real standard
libraries for years. Use `mid = lo + (hi - lo) / 2`; every intermediate stays inside lo..hi.
:::

::: warning Off-by-one at the loop boundary
The invariant is "if the target exists, it is within `a[lo..hi]`". With a half-open range the loop
is `lo < hi`; with a closed range it is `lo <= hi`. Both work; mixing them does not.
:::

::: warning The recursive version is not O(1) space
It is O(log n) in time but each call frame costs stack space. Only the iterative version is O(1)
space and immune to stack overflow.
:::

## Graded exercises

Exercises are grouped by difficulty. Try Basic first, and expand a per-exercise hint only when stuck.

### Basic

1. Implement `lower_bound`: the first position whose value is ≥ the target.
2. Implement `upper_bound`: the first position whose value is > the target.

::: details Hint
1. Record mid when a[mid] >= target and shrink hi to the left.
2. Change lower_bound's condition to a[mid] > target.
:::

### Intermediate

1. Search in a bitonic array (ascending then descending).

::: details Hint
1. Find the peak first, then binary search the ascending left and descending right halves.
:::

### Challenge

1. Use binary search on the answer: find the integer square root of n.

::: details Hint
1. Use x*x <= n as the monotonic predicate and binary search the largest feasible x.
:::
