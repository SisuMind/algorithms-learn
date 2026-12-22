---
chapter: "Chapter 12"
part: "Algorithms · Graphs and beyond"
goal: "Master recursive and iterative DFS, and understand why visited must be marked on discovery rather than on pop."
prereqs:
  - "Graph"
  - "Recursion"
  - "Stack"
difficulty: "Intermediate"
readingTime: "~14 min"
summary:
  - "DFS follows one path as deep as possible before backtracking; recursion uses the call stack, iteration uses an explicit stack."
  - "Marking visited on discovery ensures each vertex expands once, giving O(V + E) time."
  - "The exact visit order depends on the start and neighbour order, but every reachable vertex is always visited."
nextHint: "DFS dives deep; BFS expands level by level and finds shortest paths. Next: how a queue drives breadth-first search."
---

# Depth-First Search (DFS)

DFS in one sentence: **go as deep as you can, and only back up when you hit a dead end.**

## Intuition first

Picture exploring a maze. You follow one corridor as far as it goes; at a fork you pick a branch
and keep going; at a dead end you back up to the last fork and try an unvisited branch.

That is DFS. The only difference from BFS is the container holding pending vertices:
a **stack** here (last in, first out) goes deep; a queue (first in, first out) goes wide.


## Diagram

```mermaid
flowchart LR
  A["0"] --> B["1"] --> C["3"]
  B --> D["4"]
  A --> E["2"] --> F["5"]
  G["Visit order: 0 → 1 → 3 → 4 → 2 → 5"]
```

## The visited set is mandatory

Without it, a cycle (`0 -> 1 -> 2 -> 0`) loops forever. Mark a vertex as soon as you visit it and
skip it later. This is the page's biggest trap.

## Complexity

| Item | Value |
| --- | --- |
| Time | O(V + E) |
| Space | O(V) |
| Recursive stack depth | O(V) worst case |

Why O(V + E) rather than O(V)? Each vertex is visited once, but each edge is also examined once.

::: warning DFS does not give shortest paths
It finds *a* path, not the shortest one. Use BFS when you need hop counts.
:::

## Signatures

The input is an **adjacency list**, not a graph object: each vertex's out-neighbours in insertion
order. Two implementations: `dfs_recursive` and `dfs_iterative`, both returning the visit order.

## Core implementation

::: code-group

<<< @/../code/python/src/algods/algo/dfs.py#core [Python]

<<< @/../code/c/src/algo/dfs.c#core{c} [C]

<<< @/../code/cpp/include/algods/algo/dfs.hpp#core{cpp} [C++]

<<< @/../code/rust/src/algo/dfs.rs#core [Rust]

<<< @/../code/ts/src/algo/dfs.ts#core [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/Dfs.cs#core [C#]

:::

## Sample

::: code-group

<<< @/../code/python/tests/test_dfs.py#usage [Python]

<<< @/../code/c/tests/test_dfs.c#usage{c} [C]

<<< @/../code/cpp/tests/test_dfs.cpp#usage{cpp} [C++]

<<< @/../code/rust/tests/dfs.rs#usage [Rust]

<<< @/../code/ts/tests/dfs.test.ts#usage [TypeScript]

<<< @/../code/csharp/tests/AlgorithmsLearn.Tests/DfsTests.cs#usage [C#]

:::

On adjacency list `[[1,3],[2],[0],[]]` starting at 0:

| Step | Current | Action | Visit order |
| --- | --- | --- | --- |
| 1 | 0 | mark 0, go to neighbour 1 | `[0]` |
| 2 | 1 | mark 1, go to neighbour 2 | `[0, 1]` |
| 3 | 2 | mark 2, neighbour 0 already visited | `[0, 1, 2]` |
| 4 | back to 0 | try the other neighbour, 3 | `[0, 1, 2, 3]` |

The cycle `0 -> 1 -> 2 -> 0` did not cause a second visit of 0 — the visited set did its job.

::: tip Why the iterative version pushes neighbours in reverse
A stack is last in, first out. To make the iterative version produce the **same** order as the
recursive one, neighbours must be pushed in reverse so the first one is popped first. The tests
assert both versions agree.
:::

## Language differences

| Language | Adjacency list type | Invalid start |
| --- | --- | --- |
| C | `const int *const *` + per-vertex lengths | returns `false` |
| C++ | `const vector<vector<int>>&` | throws |
| Rust | `&[Vec<usize>]` | returns `None` |
| Python / TS / C# | nested lists / arrays | throws |

## Why it is correct

The DFS invariant is: **the visited set equals the discovered vertices, and each vertex is pushed at most once**. Marking on discovery (push) rather than on pop prevents a vertex with several incoming edges from being enqueued repeatedly.

Therefore every vertex expands at most once and every edge is examined at most once (when its source expands), giving O(V + E) time and O(V) space.

**Completeness**: suppose a reachable vertex v were never visited. Take the first unvisited vertex u on a path from start to v. Its predecessor on that path was visited and expanded, and expanding it checks the edge to u — a contradiction. Hence all reachable vertices are visited.

## Pitfalls

::: warning Forgetting the visited set
A graph with a cycle loops forever. The tests include a three-vertex cycle — remove the visited
check and that test hangs.
:::

::: warning Recursive stack overflow
A deep graph overflows the recursive version's call stack. That is why the iterative version exists.
:::

::: warning Assuming DFS gives shortest paths
It does not. The first path it finds may be long. Use BFS for shortest paths.
:::

## Graded exercises

Exercises are grouped by difficulty. Try Basic first, and expand a per-exercise hint only when stuck.

### Basic

1. Count connected components in an undirected graph.

::: details Hint
1. Launch a DFS from each unvisited vertex and count each launch.
:::

### Intermediate

1. Detect a cycle using DFS.
2. Solve a maze with DFS, recording the path.

::: details Hint
1. Distinguish "on the current path" from "finished"; only an edge back to the current path is a cycle.
2. Carry a path list: append on entry, pop on return, and copy it when reaching the target.
:::

### Challenge

1. Implement topological sort for a directed acyclic graph.

::: details Hint
1. Emit zero-in-degree vertices repeatedly, or reverse DFS post-order.
:::
