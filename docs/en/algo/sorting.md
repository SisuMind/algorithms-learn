---
chapter: "Chapter 9"
part: "Algorithms · Foundations"
goal: "Compare insertion sort, selection sort and merge sort, and understand how stability and extra space guide the choice."
prereqs:
  - "Arrays"
  - "Recursion"
difficulty: "Beginner"
readingTime: "~16 min"
summary:
  - "Insertion sort inserts each item into a sorted prefix: nearly O(n) on nearly sorted input, stable and in-place."
  - "Selection sort picks the minimum each round: few swaps, unstable, always O(n²)."
  - "Merge sort uses divide and conquer for stable O(n log n) at the cost of O(n) extra space."
nextHint: "Merge sort always splits in half. Splitting around one pivot value instead gives one of the fastest general-purpose sorts: quicksort."
---

# Sorting

Sorting rearranges a collection into a chosen order — ascending on this page.

## Intuition first

The three algorithms come from three different ideas:

- **Insertion sort**: like organising a hand of cards. The left hand holds sorted cards; each new
  card from the right is slid into its place.
- **Selection sort**: repeatedly pick the smallest remaining item and move it to the front.
- **Merge sort**: split into halves, sort each half, then merge two sorted piles into one.

All three produce the same answer. Their costs and promises differ.


## Diagram

```mermaid
flowchart TD
  A["Input [5, 2, 4, 6, 1, 3]"] --> B["Split in half"]
  B --> C["[5, 2, 4]"] --> D["[6, 1, 3]"]
  C --> E["Split down to single items"]
  D --> E
  E --> F["Merge pairs into sorted runs"]
  F --> G["[2, 4, 5] and [1, 3, 6]"]
  G --> H["Merge → [1, 2, 3, 4, 5, 6]"]
```

## What "stable" means

This is the concept beginners most often miss. A **stable** sort keeps equal elements in their
original relative order.

You cannot see it when sorting bare numbers — swapping two 5s changes nothing. But sort records
by name and then by age: a stable sort keeps same-age records in name order; an unstable sort may
shuffle them.

## Complexity

| Algorithm | Best | Average | Worst | Extra space | Stable |
| --- | --- | --- | --- | --- | --- |
| Insertion | O(n) | O(n²) | O(n²) | O(1) | yes |
| Selection | O(n²) | O(n²) | O(n²) | O(1) | no |
| Merge | O(n log n) | O(n log n) | O(n log n) | O(n) | yes |

Insertion sort is very fast on nearly-sorted input, which is why it is used as the finishing pass
inside faster sorts. Merge sort buys stable O(n log n) at the cost of O(n) extra memory.

## Signatures

::: tip Interfaces differ slightly
C takes `(int *a, size_t n)`. C++ offers `*_by` templates for custom comparators. Rust is generic
over `T: Ord`. TypeScript and Python accept a key function.
:::

## Core implementation

::: code-group

<<< @/../code/python/src/algods/algo/sorting.py#core [Python]

<<< @/../code/c/src/algo/sorting.c#core{c} [C]

<<< @/../code/cpp/include/algods/algo/sorting.hpp#core{cpp} [C++]

<<< @/../code/rust/src/algo/sorting.rs#core [Rust]

<<< @/../code/ts/src/algo/sorting.ts#core [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/Sorting.cs#core [C#]

:::

## Sample

::: code-group

<<< @/../code/python/tests/test_sorting.py#usage [Python]

<<< @/../code/c/tests/test_sorting.c#usage{c} [C]

<<< @/../code/cpp/tests/test_sorting.cpp#usage{cpp} [C++]

<<< @/../code/rust/tests/sorting.rs#usage [Rust]

<<< @/../code/ts/tests/sorting.test.ts#usage [TypeScript]

<<< @/../code/csharp/tests/AlgorithmsLearn.Tests/SortingTests.cs#usage [C#]

:::

Step by step (insertion sort on `[5, 2, 9, 1]`):

| Step | Sorted prefix | Action |
| --- | --- | --- |
| 1 | `[5]` | a single element is sorted |
| 2 | `[2, 5]` | insert 2 before 5 |
| 3 | `[2, 5, 9]` | 9 is already in place |
| 4 | `[1, 2, 5, 9]` | insert 1 at the front |

::: warning Labels in the stability test must not already be sorted
If labels are ascending within each equal-key group, an unstable sort still passes the test.
The tests here deliberately use scrambled labels (e.g. keys of 2 carrying labels 30, 10, 50)
so only a genuinely stable implementation passes.
:::

## Language differences

| Language | Custom comparison |
| --- | --- |
| Python | `key=` function |
| C | none — sorts `int` only |
| C++ | `*_by(a, less)` templates |
| Rust | generic over `T: Ord` |
| TypeScript | `keyOf` function overloads |
| C# | generic `*_By<T>(a, keyOf)` |

Python's `merge_sort` **does not mutate** its input — it returns a new list. The other languages
sort in place. Note this when reading the samples.

## Why it is correct

**Insertion sort** invariant: at the start of the outer loop, prefix `[0, i)` is sorted and holds the first i elements of the input. The inner loop shifts elements right while they are strictly greater than `key`, opening the exact slot where `key` belongs. Equal elements are never passed, which also proves stability.

**Selection sort** finds the minimum of the unsorted suffix and swaps it into position i, so `[0, i]` holds the i+1 smallest elements in order. After n rounds the whole array is sorted.

**Merge sort** is inductive: a one-element array is sorted; merging two sorted arrays by repeatedly taking the smaller head (taking from the left on ties) produces a sorted array containing every element. Taking from the left on ties preserves stability.

## Pitfalls

::: warning Using `>=` in insertion sort
Equal elements then swap past each other and stability is lost. That one character is the whole
difference between a stable and unstable sort.
:::

::: warning Taking from the right half on a tie during merge
On equal keys the LEFT element must win — it came earlier in the input.
:::

::: warning Underflow with `size_t` indices in C / C++
`j - 1` with `j == 0` wraps to a huge number. Check `j > 0` first.
:::

## Graded exercises

Exercises are grouped by difficulty. Try Basic first, and expand a per-exercise hint only when stuck.

### Basic

1. Implement bubble sort and compare its swap count with insertion sort.

::: details Hint
1. Compare and swap adjacent pairs, then compare the swap counter with insertion sort.
:::

### Intermediate

1. Build a "nearly sorted" benchmark: only k elements out of place, and measure insertion sort's edge.

::: details Hint
1. With only k displaced items, insertion sort shifts at most k+1 steps each, about O(n·k).
:::

### Challenge

1. Make merge sort in place (hard — requires careful element shifting).
2. Add a comparator-based sorting API to the C version.

::: details Hint
1. In-place merge can use three reversals to combine two runs; avoid overwriting unread elements.
2. Add a function pointer / delegate / closure parameter to compare two elements.
:::
