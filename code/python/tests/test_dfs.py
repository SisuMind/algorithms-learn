"""Usage examples and tests for depth-first search.

The defining property of DFS is that it dives: it follows the first branch all the
way to a dead end before it ever looks at the second branch. Both the recursive
and the iterative version must produce exactly the same order.
"""

from algods.algo.dfs import dfs_iterative, dfs_recursive

# A six-vertex graph, written as an adjacency list: adj[v] is the list of
# vertices you can step to from v.
#
#     0 -> 1, 2      1 -> 3      2 -> 3, 4      3 -> 5      4 -> 5      5 -> (nothing)
CONNECTED: list[list[int]] = [[1, 2], [3], [3, 4], [5], [5], []]

# 0 <-> 1 is one component, 3 <-> 4 is another, and 2 is all on its own.
DISCONNECTED: list[list[int]] = [[1], [0], [], [4], [3]]

# 0 -> 1 -> 2 -> 0 is a three-step loop.
CYCLE: list[list[int]] = [[1], [2], [0]]


def test_connected_graph() -> None:
    # region usage
    # Start at vertex 0 and dive. DFS does not look at 0's second neighbour (2)
    # until it has completely finished with the first one (1): 0 -> 1 -> 3 -> 5.
    adj = [[1, 2], [3], [3, 4], [5], [5], []]
    order = dfs_recursive(adj, 0)

    # Only after the whole 0 -> 1 -> 3 -> 5 branch is exhausted does it back up
    # and take 0's second corridor, 2, and from there 4.
    assert order == [0, 1, 3, 5, 2, 4]

    # The explicit-stack version has to agree exactly, so both are interchangeable.
    assert dfs_iterative(adj, 0) == [0, 1, 3, 5, 2, 4]
    # endregion usage


def test_disconnected_graph_visits_only_the_reachable_component() -> None:
    """Vertices in another component must never be touched."""
    # Starting at 0 only ever reaches 0 and 1; the other three are never seen.
    assert dfs_recursive(DISCONNECTED, 0) == [0, 1]
    assert dfs_iterative(DISCONNECTED, 0) == [0, 1]

    # The other component only shows up when the start is inside it.
    assert dfs_recursive(DISCONNECTED, 3) == [3, 4]
    assert dfs_iterative(DISCONNECTED, 3) == [3, 4]

    # Vertex 2 has no edges at all, so the answer is a single vertex.
    assert dfs_recursive(DISCONNECTED, 2) == [2]
    assert dfs_iterative(DISCONNECTED, 2) == [2]


def test_cycle_is_visited_only_once() -> None:
    """A cycle must not send the search round for ever."""
    assert dfs_recursive(CYCLE, 0) == [0, 1, 2]
    assert dfs_iterative(CYCLE, 0) == [0, 1, 2]

    # Starting in the middle just rotates the visit order.
    assert dfs_recursive(CYCLE, 1) == [1, 2, 0]
    assert dfs_iterative(CYCLE, 1) == [1, 2, 0]

    # Vertex 2's only neighbour is 0, which was already visited, so the edge back
    # to the start must be ignored rather than followed again.
    assert dfs_recursive(CYCLE, 2) == [2, 0, 1]
    assert dfs_iterative(CYCLE, 2) == [2, 0, 1]


def test_single_vertex_without_edges() -> None:
    """The smallest possible graph: one vertex and nothing else."""
    adj = [[]]
    assert dfs_recursive(adj, 0) == [0]
    assert dfs_iterative(adj, 0) == [0]


def test_start_at_the_last_vertex() -> None:
    """The last index is a valid start, and here it is a dead end."""
    assert dfs_recursive(CONNECTED, 5) == [5]
    assert dfs_iterative(CONNECTED, 5) == [5]

    # A start at the last vertex that does have edges still works normally.
    assert dfs_recursive(DISCONNECTED, 4) == [4, 3]
    assert dfs_iterative(DISCONNECTED, 4) == [4, 3]


def test_out_of_range_start_is_rejected() -> None:
    """A start that is not a vertex id must be refused, never silently clamped."""
    adj = [[1], [0]]
    for bad in (-1, 2, 99):
        for search in (dfs_recursive, dfs_iterative):
            try:
                search(adj, bad)
            except IndexError:
                pass  # expected behaviour
            else:  # pragma: no cover - reaching here means the implementation is wrong
                raise AssertionError(f"expected IndexError for start={bad}")


def test_both_versions_agree_on_every_graph() -> None:
    """The iterative version exists for stack depth, not for a different answer."""
    for adj in (CONNECTED, DISCONNECTED, CYCLE, [[]], [[0, 1], [2], [0], [1]]):
        for start in range(len(adj)):
            assert dfs_recursive(adj, start) == dfs_iterative(adj, start)


def test_dfs_does_not_report_shortest_paths() -> None:
    """Vertex 4 has two paths from 0; DFS reports the one it happens to take."""
    #   0 -> 1 -> 3 -> 4   is three edges
    #   0 -> 2 -> 4        is two edges
    # DFS dives into 0's first neighbour and never reconsiders, so it walks the
    # three-edge route. A search that reports hop counts would say 2.
    adj = [[1, 2], [3], [4], [4], []]
    assert dfs_recursive(adj, 0) == [0, 1, 3, 4, 2]
    assert dfs_iterative(adj, 0) == [0, 1, 3, 4, 2]
