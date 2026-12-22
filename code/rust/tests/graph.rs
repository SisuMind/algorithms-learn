use algods::ds::graph::Graph;

// The defining property of a graph: edges are directed, so 0 -> 1 says nothing about 1 -> 0.
#[test]
fn directed_edges_and_insertion_order() {
    let mut g = Graph::new();
    assert!(g.is_empty());

    // region usage
    // Three vertices, so their ids are 0, 1, 2. add_vertex hands ids out in order.
    let a = g.add_vertex();
    let b = g.add_vertex();
    let c = g.add_vertex();

    g.add_edge(a, b); // 0 -> 1
    g.add_edge(a, c); // 0 -> 2
    g.add_edge(b, c); // 1 -> 2

    // Adding the same edge a second time must change nothing.
    assert_eq!(g.add_edge(a, b), Some(()));

    // neighbors returns Option<&[usize]>, a borrowed slice, hence Some(&[1, 2][..]).
    assert_eq!(g.neighbors(a), Some(&[1usize, 2][..]));

    // has_edge returns Option<bool>: Some(true) means "the edge is there", while
    // Some(false) means "the ids are fine but there is no such edge".
    assert_eq!(g.has_edge(a, b), Some(true));

    // Directed: the edge does not run back the other way.
    assert_eq!(g.has_edge(b, a), Some(false));
    // endregion usage

    assert_eq!(g.vertex_count(), 3);
    // Still 3, not 4: the duplicate add_edge was ignored.
    assert_eq!(g.edge_count(), 3);
    assert!(!g.is_empty());
}

#[test]
fn duplicate_edge_is_a_no_op() {
    // Adding the same edge twice must not grow the neighbour list or the counter.
    let mut g = Graph::new();
    let a = g.add_vertex();
    let b = g.add_vertex();

    g.add_edge(a, b);
    let before = g.edge_count();
    g.add_edge(a, b);
    g.add_edge(a, b);

    assert_eq!(g.edge_count(), before);
    // One entry, not three.
    assert_eq!(g.neighbors(a), Some(&[b][..]));
}

#[test]
fn out_of_range_vertex_id_is_rejected() {
    // A vertex id that does not exist must be rejected, never silently ignored.
    // In Rust that means None rather than a panic or a quiet success.
    let mut g = Graph::new();
    // Only vertex 0 exists.
    g.add_vertex();

    assert_eq!(g.add_edge(0, 1), None);
    assert_eq!(g.add_edge(1, 0), None);
    assert_eq!(g.has_edge(0, 99), None);
    assert_eq!(g.neighbors(99), None);
    // The failed calls wrote nothing.
    assert_eq!(g.edge_count(), 0);
}

#[test]
fn undirected_graph_is_two_directed_edges() {
    // An undirected edge u-v is modelled as both u -> v and v -> u.
    let mut g = Graph::new();
    let u = g.add_vertex();
    let v = g.add_vertex();

    g.add_edge(u, v);
    g.add_edge(v, u);

    assert_eq!(g.has_edge(u, v), Some(true));
    assert_eq!(g.has_edge(v, u), Some(true));
    // Two directed edges, not one.
    assert_eq!(g.edge_count(), 2);
}

#[test]
fn isolated_vertex_has_no_neighbors() {
    // A vertex with no outgoing edges is perfectly legal; its neighbour list is empty.
    let mut g = Graph::new();
    let lonely = g.add_vertex();
    let other = g.add_vertex();
    // An incoming edge does not create an outgoing one.
    g.add_edge(other, lonely);

    assert_eq!(g.neighbors(lonely), Some(&[][..]));
    assert_eq!(g.vertex_count(), 2);
    assert_eq!(g.edge_count(), 1);
}
