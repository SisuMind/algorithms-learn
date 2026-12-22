---
chapter: "Chapter 6"
part: "Data structures · Hierarchical structures"
goal: "Understand the min-heap parent invariant, how array indices encode a complete binary tree, and how sift-up / sift-down restore it."
prereqs:
  - "Tree"
  - "Arrays"
difficulty: "Intermediate"
readingTime: "~15 min"
summary:
  - "A min-heap is a complete binary tree where every parent is no larger than its children, so the root is always the global minimum and peek is O(1)."
  - "A complete tree packs into an array with no pointers: parent (i-1)/2, children 2i+1 and 2i+2."
  - "Insert sifts up and extract-min sifts down, each walking one height-long path in O(log n)."
nextHint: "Trees and heaps handle hierarchy and extrema; arbitrary many-to-many relationships need graphs. Next we start with graph representation."
---

# Heap

This page is about a **binary min-heap**: a complete binary tree stored in an array,
where every parent is ≤ both of its children.

## Intuition first

Imagine tasks with priorities. You do not need them fully sorted — you just want to
**grab the most urgent one instantly** and insert new ones cheaply.

A heap does exactly that. Its guarantee is deliberately weaker than "sorted": only the
parent ≤ children rule holds; siblings have no relationship. That weakness is what makes it fast.

## The tree inside an array

A heap uses no node objects and no pointers. The tree is implicit in the array indices:

| Index `i` | Position |
| --- | --- |
| Parent | `(i - 1) / 2` (integer division) |
| Left child | `2 * i + 1` |
| Right child | `2 * i + 2` |

This mapping is the key idea — the tree is imaginary, the array is real.

```mermaid
flowchart TB
  A["index 0: 1"] --> B["index 1: 3"]
  A --> C["index 2: 2"]
  B --> D["index 3: 7"]
  B --> E["index 4: 5"]
  A -.->|"array"| F["[1, 3, 2, 7, 5]"]
```

## Complexity

| Operation | Time | Notes |
| --- | --- | --- |
| `push` | O(log n) | append, then sift up |
| `pop` | O(log n) | move the last element to the root, then sift down |
| `peek` | O(1) | the root is the minimum |
| Space | O(n) | one array |

## Core implementation

::: code-group

<<< @/../code/python/src/algods/ds/heap.py#core [Python]

<<< @/../code/c/src/ds/heap.c#core{c} [C]

<<< @/../code/cpp/include/algods/ds/heap.hpp#core{cpp} [C++]

<<< @/../code/rust/src/ds/heap.rs#core [Rust]

<<< @/../code/ts/src/ds/heap.ts#core [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/Heap.cs#core [C#]

:::

## Data layout

::: code-group

<<< @/../code/python/src/algods/ds/heap.py#type [Python]

<<< @/../code/c/include/algods/ds/heap.h#type{c} [C]

<<< @/../code/cpp/include/algods/ds/heap.hpp#type{cpp} [C++]

<<< @/../code/rust/src/ds/heap.rs#type [Rust]

<<< @/../code/ts/src/ds/heap.ts#type [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/Heap.cs#type [C#]

:::

## Sample

::: code-group

<<< @/../code/python/tests/test_heap.py#usage [Python]

<<< @/../code/c/tests/test_heap.c#usage{c} [C]

<<< @/../code/cpp/tests/test_heap.cpp#usage{cpp} [C++]

<<< @/../code/rust/tests/heap.rs#usage [Rust]

<<< @/../code/ts/tests/heap.test.ts#usage [TypeScript]

<<< @/../code/csharp/tests/AlgorithmsLearn.Tests/HeapTests.cs#usage [C#]

:::

Step by step (inserting `5, 2, 9, 1`):

| Step | Operation | Internal array | What happens |
| --- | --- | --- | --- |
| 1 | push 5 | `[5]` | root |
| 2 | push 2 | `[2, 5]` | 2 sifts up to the root |
| 3 | push 9 | `[2, 5, 9]` | 9 is larger than its parent, stays |
| 4 | push 1 | `[1, 2, 9, 5]` | 1 sifts all the way to the root |
| 5 | pop | returns `1` | last element 5 moves to root, then sifts down |

Repeated pops yield `1, 2, 5, 9` — **ascending order**. That is the strongest check of the heap
property: if the drained sequence is not sorted, the sift-down is wrong.

## Language differences

| Language | Empty heap |
| --- | --- |
| Python / C++ / TypeScript / C# | throw an exception |
| Rust | returns `Option<T>` |
| C | returns `bool`, result through an out-pointer |

Storage differs too: Python `list`, C++ `std::vector`, Rust `Vec<T>`, TypeScript `number[]`,
C# `List<int>`, and a self-managed dynamic array in C. Only C needs a manual `free`.

## Why it is correct

The min-heap invariant is: every non-root node is at least as large as its parent.

**The root is minimal**: along any path from a node to the root, each parent is no larger than its child. By transitivity the root is no larger than every node, so reading index 0 gives the minimum in O(1).

**Sift-up (push)**: append the new element to keep the complete-tree shape, then swap with its parent while it is smaller. After a swap the ancestors above are unchanged and the moved-down parent is still no larger than the new value's children (the new value is smaller than it). Stopping when parent ≤ current restores the invariant.

**Sift-down (pop)**: replace the root with the last element, then repeatedly swap with the smaller child. Choosing the smaller child suffices: once current ≤ smaller child, it is also ≤ the larger one. The invariant is restored at the stopping point.

## Pitfalls

::: warning A heap is not a sorted array
Only parent ≤ children is guaranteed; siblings are unrelated. `[1, 3, 2]` is a valid heap but not
a sorted array. To get everything in order, pop repeatedly.
:::

::: warning Pick the smaller child when sifting down
You must swap with the **smaller** of the two children. Swapping with the larger one puts the
smaller child below its parent and breaks the heap property immediately.
:::

::: warning Check child indices before reading
The right child `2*i+2` may be out of range. Check bounds before indexing or you read past the array.
:::

## Graded exercises

Exercises are grouped by difficulty. Try Basic first, and expand a per-exercise hint only when stuck.

### Basic

1. Turn the min-heap into a max-heap.

::: details Hint
1. Flip every comparison: sift up when larger than parent, sift down against the larger child.
:::

### Intermediate

1. Implement `build_heap`: turn an unsorted array into a heap in O(n) rather than O(n log n).

::: details Hint
1. Sift down from the last non-leaf backwards; leaves already satisfy the heap property, giving O(n).
:::

### Challenge

1. Implement `top_k` using a min-heap of size k.
2. Implement heap sort using a heap.

::: details Hint
1. Keep a min-heap of size k; replace the root only when the new value is larger.
2. Repeatedly extract the minimum, moving the last element to the root and sifting down.
:::
