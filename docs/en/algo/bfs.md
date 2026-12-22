---
chapter: "Chapter 13"
part: "Algorithms · Graphs and beyond"
goal: "See how BFS uses a queue to expand level by level, and why first discovery gives the shortest distance on unweighted graphs."
prereqs:
  - "Graph"
  - "Queue"
  - "DFS"
difficulty: "Intermediate"
readingTime: "~14 min"
summary:
  - "BFS uses a queue to expand in nondecreasing distance order; first discovery gives the shortest hop count when all edges have equal weight."
  - "Mark visited on enqueue, or a vertex can be pushed once per incoming edge and the queue grows to O(E)."
  - "Time is O(V + E) and space O(V); in Python use deque, never list.pop(0)."
nextHint: "DFS and BFS treat each vertex as one state. When a state must also remember choices already made, it is time for dynamic programming."
---

# Breadth-First Search (BFS)

BFS in one sentence: **visit everything at distance 1, then everything at distance 2, then 3, and so on.**

## Intuition first

Drop a stone in a pond: ripples spread outward in rings, touching everything at the same distance
at the same time. BFS explores in rings like that.

The only difference from DFS is the container holding pending vertices:
BFS uses a **queue** (first in, first out), so it finishes the current ring before moving outward;
DFS uses a stack and goes deep.


## Diagram

```mermaid
flowchart LR
  A["Level 0: 0"] --> B["Level 1: 1, 2"]
  B --> C["Level 2: 3, 4, 5"]
  C --> D["distance = level of first discovery"]
```

## Why BFS gives shortest paths

The queue processes vertices in non-decreasing distance order. Therefore **the first time a vertex
is reached, the path used has the fewest edges**. That is why BFS finds shortest paths in
unweighted graphs.

::: warning Unweighted graphs only
With weighted edges, fewest hops is not the same as lowest total weight. That requires Dijkstra.
:::

## Complexity

| Item | Value |
| --- | --- |
| Time | O(V + E) |
| Space | O(V); the queue holds at most one ring |

## Signatures

The input is an **adjacency list** (not a graph object). Two functions:

- `bfs(adj, start)` returns the visit order
- `bfs_distances(adj, start)` returns hop distance per vertex, with `-1` for unreachable
  (`Option<usize>` in Rust)

## Core implementation

::: code-group

<<< @/../code/python/src/algods/algo/bfs.py#core [Python]

<<< @/../code/c/src/algo/bfs.c#core{c} [C]

<<< @/../code/cpp/include/algods/algo/bfs.hpp#core{cpp} [C++]

<<< @/../code/rust/src/algo/bfs.rs#core [Rust]

<<< @/../code/ts/src/algo/bfs.ts#core [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/Bfs.cs#core [C#]

:::

## Sample

::: code-group

<<< @/../code/python/tests/test_bfs.py#usage [Python]

<<< @/../code/c/tests/test_bfs.c#usage{c} [C]

<<< @/../code/cpp/tests/test_bfs.cpp#usage{cpp} [C++]

<<< @/../code/rust/tests/bfs.rs#usage [Rust]

<<< @/../code/ts/tests/bfs.test.ts#usage [TypeScript]

<<< @/../code/csharp/tests/AlgorithmsLearn.Tests/BfsTests.cs#usage [C#]

:::

Adjacency list `[[1,2],[3],[3],[]]` starting at 0:

| Step | Dequeued | Visit order | Distance |
| --- | --- | --- | --- |
| 1 | 0 | `[0]` | d[0]=0 |
| 2 | 1 | `[0,1]` | d[1]=1, enqueue 3 |
| 3 | 2 | `[0,1,2]` | d[2]=1 |
| 4 | 3 | `[0,1,2,3]` | d[3]=2 |

Vertex 3 has two routes (`0->1->3` and `0->2->3`), both 2 hops. The first time BFS reaches it,
the distance is already 2.

::: warning Mark visited when enqueuing, not when dequeuing
Marking on dequeue lets the same vertex be enqueued once per incoming edge, swelling the queue to
O(E) and silently turning a linear search into a quadratic one. This is the classic BFS bug.
:::

## Language differences

| Language | Queue | Unreachable marker |
| --- | --- | --- |
| C | own head/tail indices | `-1` |
| C++ | `std::queue` | `-1` |
| Rust | `VecDeque` | `Option<usize>` |
| Python | `collections.deque` | `-1` |
| TypeScript / C# | index-based array / `Queue<T>` | `-1` |

::: warning `list.pop(0)` is O(n)
Removing from the front of a Python list shifts every remaining element. Using it as a BFS queue
makes the whole search O(V²). Use `collections.deque` or an index cursor.
:::

## Why it is correct

The BFS invariant is: **vertices in the queue are ordered by nondecreasing distance from the start**, and at any moment the queue holds at most two adjacent levels.

Initially it holds only the start (distance 0). When processing a vertex at distance d, its neighbours are at distance d+1 and are appended at the back, so the order is preserved. Because every distance-d vertex is dequeued before any distance-(d+1) vertex, the **first time a vertex is discovered** must be along a shortest path: a shorter path would have had its predecessor processed earlier and would already have discovered it.

Marking visited on enqueue means each vertex enters the queue once and each edge is checked once — O(V + E) time and O(V) queue space. This holds for unweighted graphs, or graphs whose edges all have equal weight.

## Pitfalls

::: warning Forgetting the visited set
A graph with a cycle loops forever.
:::

::: warning Marking visited on dequeue
The same vertex is enqueued many times and complexity degrades from O(V+E) to O(V·E).
:::

::: warning Using BFS on a weighted graph
BFS minimises the number of edges, not the sum of weights. Use Dijkstra for weighted graphs.
:::

## Graded exercises

Exercises are grouped by difficulty. Try Basic first, and expand a per-exercise hint only when stuck.

### Basic

1. Implement level-order tree traversal (BFS by another name).

::: details Hint
1. Enqueue the root; pop, record and enqueue non-null children.
:::

### Intermediate

1. Find connected components in an undirected graph.
2. Compute minimum steps from start to goal on a grid.

::: details Hint
1. Start a BFS from every unvisited vertex and count launches.
2. Map grid cells to vertex indices with four directions as neighbours; bfs_distances gives the step count.
:::

### Challenge

1. Implement bidirectional BFS and compare the number of visited vertices.

::: details Hint
1. Keep two frontiers and expand the smaller side each round; their meeting gives the shortest path.
:::
