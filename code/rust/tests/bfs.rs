use algods::algo::bfs::{bfs, bfs_distances};

// The defining property of BFS: everything at distance 1 is visited before
// anything at distance 2, and so on.
#[test]
fn connected_graph() {
    // region usage
    // A six-vertex graph, written as an adjacency list: adj[v] is the list of
    // vertices you can step to from v.
    //
    //   0 -> 1, 2     1 -> 3     2 -> 3, 4     3 -> 5     4 -> 5     5 -> (nothing)
    let adj: Vec<Vec<usize>> = vec![vec![1, 2], vec![3], vec![3, 4], vec![5], vec![5], vec![]];

    // BFS takes everything at distance 1 before anything at distance 2, so it
    // visits 0, then 0's neighbours 1 and 2, then 3 and 4, and finally 5.
    let order = bfs(&adj, 0).unwrap();
    assert_eq!(order, vec![0, 1, 2, 3, 4, 5]);

    // The same search also reports how many edges away each vertex is.
    let dist = bfs_distances(&adj, 0).unwrap();
    assert_eq!(
        dist,
        vec![Some(0), Some(1), Some(1), Some(2), Some(2), Some(3)]
    );
    // endregion usage
}

#[test]
fn disconnected_graph_reports_unreachable() {
    // 0 <-> 1 is one component, 3 <-> 4 is another, and 2 is all on its own.
    let adj: Vec<Vec<usize>> = vec![vec![1], vec![0], vec![], vec![4], vec![3]];

    // Starting at 0 only ever reaches 0 and 1; the other three stay None.
    assert_eq!(bfs(&adj, 0).unwrap(), vec![0, 1]);
    assert_eq!(
        bfs_distances(&adj, 0).unwrap(),
        vec![Some(0), Some(1), None, None, None]
    );

    // The other component only shows up when the start is inside it.
    assert_eq!(bfs(&adj, 3).unwrap(), vec![3, 4]);
    assert_eq!(
        bfs_distances(&adj, 3).unwrap(),
        vec![None, None, None, Some(0), Some(1)]
    );
}

#[test]
fn cycle_is_visited_only_once() {
    // 0 -> 1 -> 2 -> 0 is a three-step loop. Marking on enqueue is what stops
    // this running for ever.
    let adj: Vec<Vec<usize>> = vec![vec![1], vec![2], vec![0]];

    assert_eq!(bfs(&adj, 0).unwrap(), vec![0, 1, 2]);
    assert_eq!(
        bfs_distances(&adj, 0).unwrap(),
        vec![Some(0), Some(1), Some(2)]
    );

    // Starting in the middle rotates the visit order but keeps the distances honest.
    assert_eq!(bfs(&adj, 1).unwrap(), vec![1, 2, 0]);
    assert_eq!(
        bfs_distances(&adj, 1).unwrap(),
        vec![Some(2), Some(0), Some(1)]
    );
}

#[test]
fn single_vertex_without_edges() {
    // The smallest possible graph: one vertex and nothing else.
    let adj: Vec<Vec<usize>> = vec![vec![]];
    assert_eq!(bfs(&adj, 0).unwrap(), vec![0]);
    assert_eq!(bfs_distances(&adj, 0).unwrap(), vec![Some(0)]);
}

#[test]
fn start_at_the_last_vertex() {
    // The last index is a valid start, and here it is a dead end.
    let adj: Vec<Vec<usize>> = vec![vec![1, 2], vec![3], vec![3, 4], vec![5], vec![5], vec![]];
    assert_eq!(bfs(&adj, 5).unwrap(), vec![5]);
    assert_eq!(
        bfs_distances(&adj, 5).unwrap(),
        vec![None, None, None, None, None, Some(0)]
    );
}

#[test]
fn out_of_range_start_returns_none() {
    // An out-of-range start is refused, not clamped -- and it does not panic.
    let adj: Vec<Vec<usize>> = vec![vec![1], vec![0]];
    assert_eq!(bfs(&adj, 2), None);
    assert_eq!(bfs(&adj, 99), None);
    assert_eq!(bfs_distances(&adj, 2), None);
    assert_eq!(bfs_distances(&adj, 99), None);
}

#[test]
fn shortest_distance_beats_a_longer_path() {
    // Vertex 4 has two paths from 0: one of length 3 (0 -> 1 -> 3 -> 4) and one of
    // length 2 (0 -> 2 -> 4). A search that followed the first path it happened to
    // find would report 3.
    let adj: Vec<Vec<usize>> = vec![vec![1, 2], vec![3], vec![4], vec![4], vec![]];

    assert_eq!(
        bfs_distances(&adj, 0).unwrap(),
        vec![Some(0), Some(1), Some(1), Some(2), Some(2)]
    );
    assert_eq!(bfs(&adj, 0).unwrap(), vec![0, 1, 2, 3, 4]);
}
