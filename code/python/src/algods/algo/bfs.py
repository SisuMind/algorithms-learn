"""Breadth-first search (BFS): explore a graph one ring at a time.

BFS answers one question well: "how many steps away is everything?" It starts at
one vertex, looks at all of its neighbours, then all of *their* neighbours, and so
on. Picture a stone dropped in a pond: the ripples spread outwards, and everything
at the same distance from the centre is touched by the same ripple.

The input is a plain adjacency list, not a graph object: `adj[v]` holds the
out-neighbours of vertex `v`, and vertices are numbered `0 .. len(adj) - 1`.

The whole difference between BFS and a depth-first search is the container the
pending vertices wait in. BFS uses a queue (first in, first out), so the search
goes wide; a depth-first search uses a stack (last in, first out) and goes deep.
"""

# Defer evaluation of type annotations (PEP 563), so annotations that refer to
# types defined later in the file do not have to be written as strings.
from __future__ import annotations

# deque is a double-ended queue. We need it because taking an element off the
# FRONT of a plain list is O(n) -- see the note on popleft() below.
from collections import deque

# The distance reported for a vertex that has no path from the start vertex.
# -1 is a safe choice: a real hop count is never negative, so it cannot collide.
UNREACHABLE = -1


# region core
def bfs(adj: list[list[int]], start: int) -> list[int]:
    """Return the vertices in the order breadth-first search reaches them.

    `adj` is an adjacency list: `adj[v]` holds the out-neighbours of vertex `v`.
    Time complexity O(V + E), space O(V), where V is the number of vertices and
    E the number of edges.
    """
    # Reject a start that is not a vertex id before touching the graph at all.
    # Without this check a negative start would quietly index from the end of the
    # list and "work", and an out-of-range start would blow up deep inside the
    # loop with a bare IndexError that says nothing about the start vertex.
    if start < 0 or start >= len(adj):
        raise IndexError("start vertex out of range")

    # visited[v] means "v has already been put in the queue". Allocating the whole
    # array up front costs O(V) and lets us test a vertex in one step, instead of
    # scanning a list of seen vertices (which would be O(V) per test).
    visited = [False] * len(adj)

    # Mark the start visited at the moment it goes INTO the queue, not when it
    # comes out. Marking on dequeue is the classic BFS bug: a vertex would then
    # be enqueued once per incoming edge, the queue could swell to O(E) entries,
    # and a dense graph would silently turn a linear search into a quadratic one.
    visited[start] = True

    # deque.popleft() takes from the front in O(1). A plain list with pop(0)
    # would shift every remaining element one place left, so each dequeue costs
    # O(n) and the whole search degrades to O(V^2) with no warning at all.
    queue: deque[int] = deque([start])
    order: list[int] = []

    while queue:
        # Take the vertex that has been waiting longest. Everything enqueued
        # later sits behind it, so vertices come out in non-decreasing distance
        # from the start: first the whole distance-1 ring, then distance 2, ...
        v = queue.popleft()
        order.append(v)

        for w in adj[v]:
            # A well-formed adjacency list never points outside 0 .. n-1.
            # Skipping such an edge keeps a malformed input from crashing.
            if w < 0 or w >= len(adj):
                continue
            if visited[w]:
                continue
            # Mark first, then enqueue. The two have to happen together, because
            # the mark is exactly what stops the next edge from enqueuing w again.
            visited[w] = True
            queue.append(w)

    return order


def bfs_distances(adj: list[list[int]], start: int) -> list[int]:
    """Return the hop distance from `start` to every vertex.

    The result has one entry per vertex: a non-negative edge count for the
    vertices reachable from `start`, and UNREACHABLE (-1) for all the others.
    Time complexity O(V + E), space O(V).
    """
    if start < 0 or start >= len(adj):
        raise IndexError("start vertex out of range")

    # Here the distance array doubles as the visited array: UNREACHABLE means
    # "not seen yet", so no separate visited list is needed.
    dist = [UNREACHABLE] * len(adj)
    dist[start] = 0

    queue: deque[int] = deque([start])
    while queue:
        v = queue.popleft()
        for w in adj[v]:
            if w < 0 or w >= len(adj):
                continue
            if dist[w] != UNREACHABLE:
                continue
            # The first time we reach w is through v, and the queue guarantees v
            # is at the smallest possible distance, so dist[v] + 1 is the length
            # of a shortest path. That argument only works because every edge
            # costs the same; a weighted graph needs Dijkstra instead.
            dist[w] = dist[v] + 1
            queue.append(w)

    return dist
# endregion core
