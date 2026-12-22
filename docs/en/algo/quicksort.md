# Quicksort

Quicksort uses **divide and conquer**: pick a pivot, split the array into "less than" and
"greater than" halves, then recursively sort each half.

## Intuition first

Picture sorting a shuffled stack of exam papers. You pull out one paper as a reference (say score
75), put everything below it on the left and everything above on the right, then repeat within
each pile. Once every pile has one paper, the whole stack is ordered.

## The core: partition

This page uses the **Lomuto scheme**: the pivot is the last element of the current range.

Two cursors:

- `boundary` — where the "≤ pivot" region ends
- `i` — the element currently being scanned

Whenever the scan finds something smaller than the pivot, it is swapped into the boundary region
and boundary advances. At the end the pivot is swapped into the boundary slot — at which point it
sits at its **final sorted position**.

```mermaid
flowchart LR
  A["≤ pivot region"] --> B["pivot"]
  B --> C["> pivot region"]
  C -.->|"after partition"| D["pivot in final position"]
```

## Complexity

| Case | Time | Why |
| --- | --- | --- |
| Average | O(n log n) | splits roughly in half |
| Worst | O(n²) | maximally unbalanced every time — see warning |
| Space | O(log n) | call stack; O(n) worst case |
| Stability | **not stable** | long-distance swaps shuffle equal elements |

::: warning The worst case is easy to hit
With a last-element pivot, already-sorted and reverse-sorted inputs split off only one element at
a time, giving depth n and O(n²). Real implementations use a random pivot or median-of-three —
implemented here as an exercise.
:::

## Signatures

`partition(a, lo, hi)` returns the pivot's final index; `quicksort(a)` sorts the whole array.
The C version takes `(int *a, size_t lo, size_t hi)`.

## Core implementation

::: code-group

<<< @/../code/python/src/algods/algo/quicksort.py#core [Python]

<<< @/../code/c/src/algo/quicksort.c#core{c} [C]

<<< @/../code/cpp/include/algods/algo/quicksort.hpp#core{cpp} [C++]

<<< @/../code/rust/src/algo/quicksort.rs#core [Rust]

<<< @/../code/ts/src/algo/quicksort.ts#core [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/Quicksort.cs#core [C#]

:::

## Sample

::: code-group

<<< @/../code/python/tests/test_quicksort.py#usage [Python]

<<< @/../code/c/tests/test_quicksort.c#usage{c} [C]

<<< @/../code/cpp/tests/test_quicksort.cpp#usage{cpp} [C++]

<<< @/../code/rust/tests/quicksort.rs#usage [Rust]

<<< @/../code/ts/tests/quicksort.test.ts#usage [TypeScript]

<<< @/../code/csharp/tests/AlgorithmsLearn.Tests/QuicksortTests.cs#usage [C#]

:::

Step by step (partition of `[3, 1, 2]`, pivot is 2):

| Step | Scanning | Action | Array |
| --- | --- | --- | --- |
| 1 | 3 | greater than 2, leave it | `[3, 1, 2]` |
| 2 | 1 | less than 2, swap into left region | `[1, 3, 2]` |
| 3 | end | swap pivot into boundary=1 | `[1, 2, 3]` |

The pivot `2` is now at index 1 — its final position in the sorted array. That is partition's promise.

## Language differences

| Language | Recursion | Error convention |
| --- | --- | --- |
| C | explicit `lo`/`hi` | none (array operations) |
| C++ | templates + explicit range | none |
| Rust | slice recursion | `usize` indices need underflow care |
| Python / TS / C# | function recursion | out-of-range throws |

C and Rust use unsigned indices, where `hi - 1` underflows when `hi == 0`. The Rust test includes
a case that computes `hi` before taking a mutable borrow, because the borrow checker would reject
the one-line version.

## Pitfalls

::: warning Sorted input degrades to O(n²)
Inherent to Lomuto with a last-element pivot. The tests include sorted and reverse-sorted inputs
to exercise that branch.
:::

::: warning All-equal elements pile on one side
An all-equal array is also a worst case. Hoare's scheme handles it better but is harder to write.
:::

::: warning Stack overflow
The worst case recurses n deep. Production code recurses into the smaller side first and loops on
the larger one, bounding depth to O(log n).
:::

## Exercises

1. Switch to Hoare's partition scheme and compare swap counts.
2. Add a random pivot: swap it to the end, then call the existing partition.
3. Implement median-of-three pivot selection.
4. Rewrite as tail recursion so stack depth stays O(log n).
