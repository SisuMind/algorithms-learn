"""Usage examples and tests for Graph.

The defining property of a graph is that edges are *directed*: the edge 0 -> 1 says nothing
about whether 1 -> 0 exists, and each vertex only remembers the vertices it points at.
"""

from algods.ds.graph import Graph


def test_directed_edges_and_insertion_order() -> None:
    g = Graph()
    assert g.is_empty()

    # region usage
    # Three vertices, so their ids are 0, 1, 2. add_vertex hands ids out in order.
    a = g.add_vertex()  # 0
    b = g.add_vertex()  # 1
    c = g.add_vertex()  # 2

    g.add_edge(a, b)  # 0 -> 1
    g.add_edge(a, c)  # 0 -> 2
    g.add_edge(b, c)  # 1 -> 2

    # Adding the same edge a second time must change nothing.
    g.add_edge(a, b)

    # Neighbours come back in insertion order: 1 was added before 2.
    assert g.neighbors(a) == [b, c]

    # The edge exists in one direction only — this is what "directed" means.
    assert g.has_edge(a, b)
    assert not g.has_edge(b, a)
    # endregion usage

    assert g.vertex_count() == 3
    assert g.edge_count() == 3  # still 3, not 4: the duplicate was ignored
    assert not g.is_empty()


def test_duplicate_edge_is_a_no_op() -> None:
    """Adding the same edge twice must not grow the neighbour list or the edge counter."""
    g = Graph()
    a = g.add_vertex()
    b = g.add_vertex()

    g.add_edge(a, b)
    before = g.edge_count()
    g.add_edge(a, b)
    g.add_edge(a, b)

    assert g.edge_count() == before
    assert g.neighbors(a) == [b]  # one entry, not three


def test_out_of_range_vertex_id_is_rejected() -> None:
    """A vertex id that does not exist must raise, not be silently ignored."""
    g = Graph()
    g.add_vertex()  # only vertex 0 exists

    for bad in (-1, 1, 99):
        try:
            g.add_edge(0, bad)
        except IndexError:
            pass  # expected behaviour
        else:  # pragma: no cover - reaching here means the implementation is wrong
            raise AssertionError(f"add_edge accepted out-of-range id {bad}")

    try:
        g.neighbors(99)
    except IndexError:
        pass
    else:  # pragma: no cover
        raise AssertionError("neighbors accepted out-of-range id")

    try:
        g.has_edge(0, 99)
    except IndexError:
        pass
    else:  # pragma: no cover
        raise AssertionError("has_edge accepted out-of-range id")

    # Nothing was written by the failed calls.
    assert g.edge_count() == 0


def test_undirected_graph_is_two_directed_edges() -> None:
    """An undirected edge u-v is modelled as both u -> v and v -> u."""
    g = Graph()
    u = g.add_vertex()
    v = g.add_vertex()

    g.add_edge(u, v)
    g.add_edge(v, u)

    assert g.has_edge(u, v)
    assert g.has_edge(v, u)
    assert g.edge_count() == 2  # two directed edges, not one


def test_isolated_vertex_has_no_neighbors() -> None:
    """A vertex with no outgoing edges is perfectly legal; its neighbour list is empty."""
    g = Graph()
    lonely = g.add_vertex()
    other = g.add_vertex()
    g.add_edge(other, lonely)  # an incoming edge does not create an outgoing one

    assert g.neighbors(lonely) == []
    assert g.vertex_count() == 2
    assert g.edge_count() == 1
