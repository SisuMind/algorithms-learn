"""Graph: vertices joined by edges, stored as an adjacency list.

A graph is the most general structure in this tutorial. An array, a linked list
and a tree all hand you a canonical order and a single "next" element; a graph
hands you neither. A vertex is identified only by its id, and the only question
you can ask about it is "which vertices does this one point at?".

This implementation is a *directed* graph over the integer vertex ids
0 .. n-1, so the edge 0 -> 1 does not imply the edge 1 -> 0.

Storage is an adjacency list: one growable list of out-neighbours per vertex.
The alternative would be an adjacency matrix, a V x V grid of booleans, which
answers "is there an edge?" in O(1) but costs O(V^2) memory even when the graph
has almost no edges. The tutorial page compares the two in detail.
"""

# Defer evaluation of type annotations (PEP 563). This way methods inside the class can write
# Graph directly instead of the string form "Graph".
from __future__ import annotations


# region type
class Graph:
    """A directed graph over the integer vertex ids 0 .. n-1."""

    def __init__(self) -> None:
        # _adj[v] is the list of out-neighbours of vertex v, in the order the edges were added.
        # The vertex id *is* the index into this outer list, which is why ids are dense integers
        # starting at 0 and are never reused or renumbered.
        # The leading underscore is the Python naming convention for "internal, do not modify from outside".
        self._adj: list[list[int]] = []
        # The edge count is kept as a counter instead of being recomputed by summing len(list) over
        # every vertex. The counter answers edge_count() in O(1); the sum would walk all V vertices.
        self._edges: int = 0


# endregion type

    def _check(self, v: int) -> None:
        """Raise IndexError unless v is the id of an existing vertex.

        Every public method that takes a vertex id calls this first. Without it a bad id would
        either raise a confusing message from deep inside a list operation, or — worse — silently
        do nothing, and the caller would believe the edge had been added.
        """
        if v < 0 or v >= len(self._adj):
            raise IndexError(f"vertex id {v} out of range")

    # region core
    def add_vertex(self) -> int:
        """Append a new vertex with no edges and return its id. O(1).

        The id is simply "how many vertices existed before", so ids are handed out in order
        0, 1, 2, ... and never reused. That is what makes _adj[v] a valid lookup.
        """
        self._adj.append([])
        return len(self._adj) - 1

    def add_edge(self, from_: int, to: int) -> None:
        """Add the directed edge from_ -> to. O(degree of from_).

        "from" is a reserved word in Python (as in `from x import y`), so the parameter is
        spelled from_ — the trailing underscore is the standard escape.

        Adding an edge that already exists is a no-op. Without the has_edge check below a
        repeated add_edge would append a second copy of the same neighbour, and then every
        traversal would visit that vertex twice.
        """
        self._check(from_)
        self._check(to)
        if self.has_edge(from_, to):
            return
        self._adj[from_].append(to)
        self._edges += 1

    def has_edge(self, from_: int, to: int) -> bool:
        """Whether the directed edge from_ -> to exists. O(degree of from_).

        There is no index to jump to: we have to scan from_'s neighbour list. That scan is the
        price an adjacency list pays for using only O(V + E) memory. An adjacency matrix would
        answer the same question with a single grid lookup.
        """
        self._check(from_)
        self._check(to)
        return to in self._adj[from_]

    def neighbors(self, v: int) -> list[int]:
        """The out-neighbours of v, in the order the edges were added. O(degree of v).

        A copy is returned rather than the internal list. Handing out the real list would let a
        caller append to it and corrupt the graph behind the class's back — and the edge counter
        would not know about the extra edge.
        """
        self._check(v)
        return list(self._adj[v])

    # endregion core

    def vertex_count(self) -> int:
        """How many vertices the graph has. O(1)."""
        return len(self._adj)

    def edge_count(self) -> int:
        """How many directed edges the graph has. O(1), because it is a counter."""
        return self._edges

    def is_empty(self) -> bool:
        """Whether the graph has no vertices at all. O(1).

        Note that "empty" means "no vertices". A graph with vertices but no edges is not empty,
        it just has edge_count() == 0.
        """
        return not self._adj
