"""Usage examples and tests for breadth-first search.

The defining property of BFS is that it explores ring by ring: every vertex at
distance 1 is visited before any vertex at distance 2, and so on. That is what
makes the reported distances shortest.
"""

from algods.algo.bfs import UNREACHABLE, bfs, bfs_distances


def test_connected_graph() -> None:
    # region usage
    # A six-vertex graph, written as an adjacency list: adj[v] is the list of
    # vertices you can step to from v.
    #
    #     0 -> 1, 2      1 -> 3      2 -> 3, 4      3 -> 5      4 -> 5      5 -> (nothing)
    adj = [[1, 2], [3], [3, 4], [5], [5], []]

    # BFS takes everything at distance 1 before anything at distance 2, so it
    # visits 0, then 0's neighbours 1 and 2, then 3 and 4, and finally 5.
    order = bfs(adj, 0)
    assert order == [0, 1, 2, 3, 4, 5]

    # The same search also reports how many edges away each vertex is.
    dist = bfs_distances(adj, 0)
    assert dist == [0, 1, 1, 2, 2, 3]
    # endregion usage


def test_disconnected_graph_reports_unreachable() -> None:
    """Vertices in another component must come back with the unreachable marker."""
    # 0 <-> 1 is one component, 3 <-> 4 is another, and 2 is all on its own.
    adj = [[1], [0], [], [4], [3]]

    # Starting at 0 only ever reaches 0 and 1; the other three are never touched.
    assert bfs(adj, 0) == [0, 1]
    assert bfs_distances(adj, 0) == [0, 1, UNREACHABLE, UNREACHABLE, UNREACHABLE]

    # The other component only shows up when the start is inside it.
    assert bfs(adj, 3) == [3, 4]
    assert bfs_distances(adj, 3) == [UNREACHABLE, UNREACHABLE, UNREACHABLE, 0, 1]


def test_cycle_is_visited_only_once() -> None:
    """A cycle must not send BFS round for ever."""
    # 0 -> 1 -> 2 -> 0 is a three-step loop.
    adj = [[1], [2], [0]]

    assert bfs(adj, 0) == [0, 1, 2]
    assert bfs_distances(adj, 0) == [0, 1, 2]

    # Starting in the middle rotates the visit order but keeps the distances honest.
    assert bfs(adj, 1) == [1, 2, 0]
    assert bfs_distances(adj, 1) == [2, 0, 1]


def test_single_vertex_without_edges() -> None:
    """The smallest possible graph: one vertex and nothing else."""
    adj = [[]]
    assert bfs(adj, 0) == [0]
    assert bfs_distances(adj, 0) == [0]


def test_start_at_the_last_vertex() -> None:
    """The last index is a valid start, and here it is a dead end."""
    adj = [[1, 2], [3], [3, 4], [5], [5], []]
    assert bfs(adj, 5) == [5]
    assert bfs_distances(adj, 5) == [
        UNREACHABLE,
        UNREACHABLE,
        UNREACHABLE,
        UNREACHABLE,
        UNREACHABLE,
        0,
    ]


def test_out_of_range_start_is_rejected() -> None:
    """A start that is not a vertex id must be refused, never silently clamped."""
    adj = [[1], [0]]
    for bad in (-1, 2, 99):
        for search in (bfs, bfs_distances):
            try:
                search(adj, bad)
            except IndexError:
                pass  # expected behaviour
            else:  # pragma: no cover - reaching here means the implementation is wrong
                raise AssertionError(f"expected IndexError for start={bad}")


def test_shortest_distance_beats_a_longer_path() -> None:
    """Vertex 4 has two paths from 0; BFS has to report the shorter one."""
    #   0 -> 1 -> 3 -> 4   is three edges
    #   0 -> 2 -> 4        is two edges
    # A search that followed the first path it happened to find would say 3.
    adj = [[1, 2], [3], [4], [4], []]

    assert bfs_distances(adj, 0) == [0, 1, 1, 2, 2]
    assert bfs(adj, 0) == [0, 1, 2, 3, 4]
