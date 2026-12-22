# Graph

A graph is a structure made of **vertices and edges**. Unlike a tree, there is no single root and
a vertex can have any number of neighbours.

## Intuition first

Think of cities as vertices and roads as edges.

- Social network: people are vertices, friendships are edges.
- Map: intersections are vertices, roads are edges.
- Build system: modules are vertices, "A depends on B" is an edge.

Arrays, lists, stacks and trees all have a clear order or parent/child relationship. A graph has
neither — vertices are identified by number, and "the next one" can be any number of candidates.
That is the idea to get used to.

## Directed vs undirected

This page implements a **directed** graph: an edge `0 -> 1` does not imply `1 -> 0`.
To represent an undirected graph, add every edge twice (once per direction).

## Adjacency list vs adjacency matrix

| | Adjacency list | Adjacency matrix |
| --- | --- | --- |
| Space | O(V + E) | O(V²) |
| Is `u->v` an edge? | O(degree) | O(1) |
| Iterate neighbours of v | O(degree) | O(V) |
| Good for | sparse graphs (most real ones) | dense graphs, frequent edge lookups |

This page uses an adjacency list: each vertex stores "which vertices it points to".

## Complexity

| Operation | Time |
| --- | --- |
| add vertex | amortised O(1) |
| add edge | O(degree), because of de-duplication |
| has edge | O(degree) |
| neighbours | O(1) (returns the list) |
| Space | O(V + E) |

## Diagram

```mermaid
flowchart LR
  A["0"] --> B["1"]
  A --> C["2"]
  B --> D["3"]
  C --> D
  D --> A
```

## Core implementation

::: code-group

<<< @/../code/python/src/algods/ds/graph.py#core [Python]

<<< @/../code/c/src/ds/graph.c#core{c} [C]

<<< @/../code/cpp/include/algods/ds/graph.hpp#core{cpp} [C++]

<<< @/../code/rust/src/ds/graph.rs#core [Rust]

<<< @/../code/ts/src/ds/graph.ts#core [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/Graph.cs#core [C#]

:::

## Data layout

::: code-group

<<< @/../code/python/src/algods/ds/graph.py#type [Python]

<<< @/../code/c/include/algods/ds/graph.h#type{c} [C]

<<< @/../code/cpp/include/algods/ds/graph.hpp#type{cpp} [C++]

<<< @/../code/rust/src/ds/graph.rs#type [Rust]

<<< @/../code/ts/src/ds/graph.ts#type [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/Graph.cs#type [C#]

:::

## Sample

::: code-group

<<< @/../code/python/tests/test_graph.py#usage [Python]

<<< @/../code/c/tests/test_graph.c#usage{c} [C]

<<< @/../code/cpp/tests/test_graph.cpp#usage{cpp} [C++]

<<< @/../code/rust/tests/graph.rs#usage [Rust]

<<< @/../code/ts/tests/graph.test.ts#usage [TypeScript]

<<< @/../code/csharp/tests/AlgorithmsLearn.Tests/GraphTests.cs#usage [C#]

:::

Step by step:

| Step | Operation | Result |
| --- | --- | --- |
| 1 | add 4 vertices | vertices 0,1,2,3 |
| 2 | add edge `0 -> 1` | `neighbors(0) == [1]` |
| 3 | add edge `0 -> 2` | `neighbors(0) == [1, 2]` |
| 4 | add `0 -> 1` again | no change — duplicate ignored |
| 5 | `has_edge(1, 0)` | `false` (directed!) |
| 6 | `edge_count()` | `2` |

## Language differences

| Language | Neighbour list type |
| --- | --- |
| C | `int **` plus per-vertex lengths |
| C++ | `std::vector<std::vector<int>>` |
| Rust | `Vec<Vec<usize>>` |
| Python / TS / C# | nested lists / arrays |

C is the most work: each vertex's neighbour array needs its own `malloc`, and freeing means
freeing each one before the outer array. The other languages manage nested containers themselves.

## Pitfalls

::: warning Forgetting the graph is directed
`add_edge(0, 1)` does not create `1 -> 0`. Add both directions for an undirected graph.
:::

::: warning Duplicate edges corrupt degrees
`add_edge` must de-duplicate. Otherwise `neighbors` contains repeated values and the out-degree
is wrong.
:::

::: warning Out-of-range vertex ids
Vertices are numbered `0..n-1`. Reject ids outside that range; do not silently write out of bounds.
:::

## Exercises

1. Implement `remove_edge(from, to)`.
2. Implement a weighted graph by storing a weight with each neighbour.
3. Wrap `add_edge` so it automatically adds both directions.
4. Decide whether two vertices are connected (hint: DFS or BFS).
