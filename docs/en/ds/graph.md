---
chapter: "Chapter 7"
part: "Data structures · Graphs"
goal: "Represent a directed graph with adjacency lists, understand its space cost, and see why edge queries depend on vertex degree."
prereqs:
  - "Linked List or dynamic array"
  - "Set-based deduplication"
difficulty: "Intermediate"
readingTime: "~14 min"
summary:
  - "A graph has vertices and edges; this implementation is directed, so 0 → 1 does not imply 1 → 0."
  - "Adjacency lists store only edges that exist, costing O(V + E) and favouring sparse graphs; matrices answer has_edge in O(1) but use O(V²) space."
  - "Adding an edge deduplicates, so its cost scales with the source degree; returning neighbours is O(1)."
nextHint: "With a graph stored, the next step is walking it. Next: DFS, which dives as deep as possible and underpins many graph algorithms."
---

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

## Why it is correct

The adjacency-list invariant is simple: `adj[u]` holds exactly the endpoints of all outgoing edges from `u`, with no duplicates.

`add_vertex(v)` creates an empty neighbour list only if `v` does not have one yet, keeping vertices and list indices in one-to-one correspondence. `add_edge(u, v)` checks whether `v` is already in `adj[u]` and appends only if absent — preserving the no-duplicates invariant and costing O(deg(u)).

Consequently `has_edge(u, v)` is true if and only if `v` appears in `adj[u]`, and `neighbors(u)` returns precisely the outgoing neighbours. Each edge is stored once, so total space is O(V + E).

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

## Graded exercises

Exercises are grouped by difficulty. Try Basic first, and expand a per-exercise hint only when stuck.

### Basic

1. Implement `remove_edge(from, to)`.

::: details Hint
1. Walk adj[from] to locate and remove to; also check whether the edge exists.
:::

### Intermediate

1. Implement a weighted graph by storing a weight with each neighbour.
2. Wrap `add_edge` so it automatically adds both directions.

::: details Hint
1. Store (destination, weight) pairs in the adjacency list, or keep a separate weight map.
2. Store each undirected edge in both directions, deduplicating each.
:::

### Challenge

1. Decide whether two vertices are connected (hint: DFS or BFS).

::: details Hint
1. Run DFS or BFS from one endpoint and check whether the other is reached.
:::
