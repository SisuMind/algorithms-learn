# Searching

Searching finds the position of a target value in a collection. This page covers three methods.

## Intuition first

**Linear search** is like scanning a row of books one by one until you find the right one.

**Binary search** is like using a dictionary: open the middle, decide whether the target is in the
left or right half, discard the other half, and repeat. The precondition is that **the book must
already be sorted** — that is the single most important point on this page.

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

## Exercises

1. Implement `lower_bound`: the first position whose value is ≥ the target.
2. Implement `upper_bound`: the first position whose value is > the target.
3. Search in a bitonic array (ascending then descending).
4. Use binary search on the answer: find the integer square root of n.
