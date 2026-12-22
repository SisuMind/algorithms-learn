# Breadth-First Search (BFS)

BFS in one sentence: **visit everything at distance 1, then everything at distance 2, then 3, and so on.**

## Intuition first

Drop a stone in a pond: ripples spread outward in rings, touching everything at the same distance
at the same time. BFS explores in rings like that.

The only difference from DFS is the container holding pending vertices:
BFS uses a **queue** (first in, first out), so it finishes the current ring before moving outward;
DFS uses a stack and goes deep.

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

## Exercises

1. Implement level-order tree traversal (BFS by another name).
2. Find connected components in an undirected graph.
3. Compute minimum steps from start to goal on a grid.
4. Implement bidirectional BFS and compare the number of visited vertices.
