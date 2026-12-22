"""Depth-first search (DFS): walk a graph by going as deep as possible first.

The whole algorithm in one sentence: **go as deep as you can, and only when you hit
a dead end do you back up and try the next branch.**

Picture a maze. At every junction you take the first corridor you have not walked
yet and keep going. When you reach a dead end you walk back to the last junction
that still has an unexplored corridor, and take that one. When no junction has
anything left, the maze is explored. A nested folder tree behaves the same way:
you open a folder, open a subfolder, open a sub-subfolder, and only come back up
when a folder has nothing left to open.

The input is a plain adjacency list, not a graph object: `adj[v]` holds the
out-neighbours of vertex `v` in insertion order, and vertices are numbered
`0 .. len(adj) - 1`.

Two things are worth remembering before reading the code:

* The **visited set is mandatory**. A graph may contain a cycle such as
  0 -> 1 -> 2 -> 0, and without the visited check the search walks round it for
  ever.
* DFS finds *a* path, never the shortest one. If you need hop counts, that is
  breadth-first search's job.
"""

# Defer evaluation of type annotations (PEP 563), so annotations that refer to
# types defined later in the file do not have to be written as strings.
from __future__ import annotations


# region core
def dfs_recursive(adj: list[list[int]], start: int) -> list[int]:
    """Return the vertices in the order depth-first search first reaches them.

    `adj` is an adjacency list: `adj[v]` holds the out-neighbours of vertex `v`.
    Only the vertices reachable from `start` are returned, so a disconnected graph
    gives back just the component `start` sits in.

    Time complexity O(V + E), space O(V), where V is the number of vertices and
    E the number of edges. Raises IndexError when `start` is not a vertex id.
    """
    # Reject a start that is not a vertex id before touching the graph at all.
    # Without this check a negative start would quietly index from the END of the
    # list and search the wrong vertex, and an out-of-range start would blow up
    # deep inside the recursion with a bare IndexError that says nothing about
    # which argument was actually wrong.
    if start < 0 or start >= len(adj):
        raise IndexError("start vertex out of range")

    # visited[v] means "v has already been recorded in order". Allocating the
    # whole array up front costs O(V) and lets us test a vertex in one step,
    # instead of scanning a list of seen vertices, which would be O(V) per test
    # and turn the whole search into O(V * (V + E)).
    visited = [False] * len(adj)

    # order is the answer we are building: each vertex is appended exactly once,
    # at the moment it is first reached.
    order: list[int] = []

    _visit(adj, start, visited, order)
    return order


def _visit(adj: list[list[int]], v: int, visited: list[bool], order: list[int]) -> None:
    """The recursive step: record v, then dive into each unvisited neighbour.

    The mark-and-append pair at the top is what makes the search terminate. Drop
    the `visited[v] = True` line and a graph containing 0 -> 1 -> 2 -> 0 sends
    this function round that loop until the interpreter runs out of stack.
    """
    visited[v] = True
    order.append(v)

    # Neighbours are taken in insertion order, front to back. That is what gives
    # DFS its "first branch, then second branch" shape; the iterative version
    # below has to work to reproduce exactly this order.
    for neighbour in adj[v]:
        if not visited[neighbour]:
            _visit(adj, neighbour, visited, order)


def dfs_iterative(adj: list[list[int]], start: int) -> list[int]:
    """Depth-first search with an explicit stack; returns the same order as above.

    The explicit stack stands in for the call stack, which is the practical
    reason this version exists: a graph that is one long chain of a million
    vertices would make the recursive version recurse a million levels deep and
    crash with RecursionError.

    Two details make the order come out identical to the recursive version:

    1. Neighbours are pushed in REVERSE order. A stack hands back the last thing
       pushed, so pushing [a, b, c] would expand c first while recursion expands
       a first. Pushing c, then b, then a puts a on top, so a comes out first.
    2. A vertex is marked visited when it is POPPED, not when it is pushed. The
       same vertex can therefore sit on the stack several times; the first copy
       to pop is the one that counts and the later copies are simply discarded.
       Marking on push would change the visit order, because a vertex pushed
       early by one branch could never be reached "the long way" by another.
    """
    # Same guard as the recursive version, for the same reasons.
    if start < 0 or start >= len(adj):
        raise IndexError("start vertex out of range")

    visited = [False] * len(adj)
    order: list[int] = []

    # A plain list used as a stack: append() pushes, pop() takes from the end.
    # Both are amortised O(1); taking from the front with pop(0) would shift
    # every remaining element and cost O(n) per step.
    stack: list[int] = [start]

    while stack:
        v = stack.pop()

        # A duplicate copy of a vertex we have already expanded. This is not an
        # error, it is exactly the situation described in point 2 above.
        if visited[v]:
            continue

        visited[v] = True
        order.append(v)

        # reversed() walks the neighbour list backwards without copying it.
        for neighbour in reversed(adj[v]):
            # Skipping vertices already known to be visited keeps the stack from
            # filling with entries that would only be thrown away on pop.
            if not visited[neighbour]:
                stack.append(neighbour)

    return order
# endregion core
