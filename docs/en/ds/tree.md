---
chapter: "Chapter 5"
part: "Data structures · Hierarchical structures"
goal: "See how the binary search tree invariant supports search, insertion and in-order traversal — and why it can degenerate."
prereqs:
  - "Linked List"
  - "Recursion"
difficulty: "Intermediate"
readingTime: "~16 min"
summary:
  - "A BST invariant: every value in the left subtree is smaller than the node, every value in the right subtree larger."
  - "In-order traversal visits left → node → right and always emits a sorted sequence."
  - "Height determines the cost: O(log n) when balanced, O(n) when sorted inserts turn it into a chain."
nextHint: "Constrain a binary tree to be complete and care only about the extreme value, and you get a heap. Next: storing that tree in an array."
---

# Tree

This page is about a **binary search tree** (BST): each node has at most two children and obeys one rule.

## Intuition first

Think of a "guess the number" game. After each guess you are told "higher" or "lower",
so you can discard half the possibilities. A BST uses the same idea:

- every value in a node's **left subtree** is smaller than it;
- every value in the **right subtree** is larger;
- both subtrees obey the same rule recursively.

That rule is the **BST invariant**. Every operation uses it to decide which way to walk.

```mermaid
flowchart TB
  R["5"] --> L["2"]
  R --> G["9"]
  L --> LL["1"]
  L --> LR["3"]
  G --> GL["7"]
  G --> GR["11"]
```

## Complexity

| Operation | Time | Notes |
| --- | --- | --- |
| insert | O(h) | h is the tree height |
| find | O(h) | each step can discard half the tree if balanced |
| min / max | O(h) | walk left / right all the way |
| in-order traversal | O(n) | visit each node once |
| height | O(n) | worst case visits every node |
| Space | O(n) | one node per value |

**Important**: h is not necessarily log n. Inserting 1, 2, 3, ..., n produces a chain with
h = n-1, and every operation degrades to O(n). That is the page's biggest caveat.

## Core implementation

::: code-group

<<< @/../code/python/src/algods/ds/tree.py#core [Python]

<<< @/../code/c/src/ds/tree.c#core{c} [C]

<<< @/../code/cpp/include/algods/ds/tree.hpp#core{cpp} [C++]

<<< @/../code/rust/src/ds/tree.rs#core [Rust]

<<< @/../code/ts/src/ds/tree.ts#core [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/Tree.cs#core [C#]

:::

## Data layout

A tree uses real node objects, each holding a value and two child references.

::: code-group

<<< @/../code/python/src/algods/ds/tree.py#type [Python]

<<< @/../code/c/include/algods/ds/tree.h#type{c} [C]

<<< @/../code/cpp/include/algods/ds/tree.hpp#type{cpp} [C++]

<<< @/../code/rust/src/ds/tree.rs#type [Rust]

<<< @/../code/ts/src/ds/tree.ts#type [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/Tree.cs#type [C#]

:::

## Sample

::: code-group

<<< @/../code/python/tests/test_tree.py#usage [Python]

<<< @/../code/c/tests/test_tree.c#usage{c} [C]

<<< @/../code/cpp/tests/test_tree.cpp#usage{cpp} [C++]

<<< @/../code/rust/tests/tree.rs#usage [Rust]

<<< @/../code/ts/tests/tree.test.ts#usage [TypeScript]

<<< @/../code/csharp/tests/AlgorithmsLearn.Tests/TreeTests.cs#usage [C#]

:::

Step by step (inserting `5, 2, 9, 1, 5`):

| Step | Operation | Tree |
| --- | --- | --- |
| 1 | insert 5 | root is 5 |
| 2 | insert 2 | left child of 5 |
| 3 | insert 9 | right child of 5 |
| 4 | insert 1 | left child of 2 |
| 5 | insert 5 | already present — no-op |
| 6 | in_order() | `[1, 2, 5, 9]` |

**In-order traversal** (left, self, right) is always sorted for a BST. That is no accident:
the left subtree holds smaller values, so visiting left, then self, then right yields ascending order.

## Language differences

| Language | How a node holds children | Who frees them |
| --- | --- | --- |
| C | `struct Node *left/right` | you write a recursive `free` |
| C++ | `Node *left/right` + destructor | RAII |
| Rust | `Option<Box<Node<T>>>` | `Box` releases automatically |
| Python / TS / C# | ordinary object references | garbage collector |

The Rust version is worth studying: mutating a node requires `Option::take()` to move a child out,
otherwise the borrow checker rejects "hold a reference and move it at the same time".

The C++ version must delete the copy constructor — a default copy would make two trees point at the
same nodes, and both destructors would `delete` them.

## Why it is correct

The BST invariant says that for every node, all values in its left subtree are strictly smaller and all values in its right subtree are strictly larger.

**Search**: at node v, if the target equals v we are done. If it is smaller, the invariant rules out the entire right subtree, so we descend left; the larger case is symmetric. Each step narrows the search to one subtree, so at most one root-to-leaf path is examined.

**In-order traversal**: by induction, the left subtree emits sorted values all below the root, and the right subtree emits sorted values all above it. Concatenating left, root, right therefore yields a sorted sequence.

Insertion follows the same comparison path and attaches the new node at an empty spot, preserving the invariant.

## Pitfalls

::: warning Sorted insertion degenerates the tree
Inserting 1..n gives a chain of height n-1, making lookups O(n). That is why balanced trees (AVL,
red-black) exist. This page does not implement them, but you should know the trap.
:::

::: warning Handle the empty tree
`min` / `max` on an empty tree must report an error, not return 0 or some arbitrary value.
Each language has its own way to express that.
:::

::: warning Free every node in C
Freeing a tree is recursive: free the left subtree, then the right subtree, then the node itself.
A bare `free(root)` leaks everything else.
:::

## Graded exercises

Exercises are grouped by difficulty. Try Basic first, and expand a per-exercise hint only when stuck.

### Basic

1. Write a non-recursive `contains`.

::: details Hint
1. Loop version of find: compare, choose left or right, repeat until a match or a null pointer.
:::

### Intermediate

1. Implement level-order traversal (using a queue).
2. Verify that inserting 1..n gives height n-1, and write it as a test.

::: details Hint
1. Enqueue the root; pop a node, record it, then enqueue its non-null children.
2. Ascending inserts make every new value the right child of the previous one — a chain of length n-1.
:::

### Challenge

1. Implement `delete(value)` — the hardest BST operation, with three cases.

::: details Hint
1. Three cases: no child, one child, two children (replace with the minimum of the right subtree and delete that node).
:::
