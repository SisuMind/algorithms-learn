use algods::algo::dfs::{dfs_iterative, dfs_recursive};

// The defining property of DFS is that it dives: it follows the first branch all
// the way to a dead end before it ever looks at the second branch. Both the
// recursive and the iterative version must produce exactly the same order.
#[test]
fn connected_graph() {
    // region usage
    // A six-vertex graph, written as an adjacency list: adj[v] is the list of
    // vertices you can step to from v.
    //
    //   0 -> 1, 2     1 -> 3     2 -> 3, 4     3 -> 5     4 -> 5     5 -> (nothing)
    let adj: Vec<Vec<usize>> = vec![vec![1, 2], vec![3], vec![3, 4], vec![5], vec![5], vec![]];

    // Start at vertex 0 and dive. DFS does not look at 0's second neighbour (2)
    // until it has completely finished with the first one (1): 0 -> 1 -> 3 -> 5.
    // Only after that whole branch is exhausted does it back up and take 0's
    // second corridor, 2, and from there 4.
    let order = dfs_recursive(&adj, 0).unwrap();
    assert_eq!(order, vec![0, 1, 3, 5, 2, 4]);

    // The explicit-stack version has to agree exactly, so both are interchangeable.
    assert_eq!(dfs_iterative(&adj, 0).unwrap(), vec![0, 1, 3, 5, 2, 4]);
    // endregion usage
}

#[test]
fn disconnected_graph_visits_only_the_reachable_component() {
    // 0 <-> 1 is one component, 3 <-> 4 is another, and 2 is all on its own.
    let adj: Vec<Vec<usize>> = vec![vec![1], vec![0], vec![], vec![4], vec![3]];

    // Starting at 0 only ever reaches 0 and 1; the other three are never seen.
    assert_eq!(dfs_recursive(&adj, 0).unwrap(), vec![0, 1]);
    assert_eq!(dfs_iterative(&adj, 0).unwrap(), vec![0, 1]);

    // The other component only shows up when the start is inside it.
    assert_eq!(dfs_recursive(&adj, 3).unwrap(), vec![3, 4]);
    assert_eq!(dfs_iterative(&adj, 3).unwrap(), vec![3, 4]);

    // Vertex 2 has no edges at all, so the answer is a single vertex.
    assert_eq!(dfs_recursive(&adj, 2).unwrap(), vec![2]);
    assert_eq!(dfs_iterative(&adj, 2).unwrap(), vec![2]);
}

#[test]
fn cycle_is_visited_only_once() {
    // 0 -> 1 -> 2 -> 0 is a three-step loop. Without the visited check the search
    // would walk it for ever, so this is the case that catches a missing one.
    let adj: Vec<Vec<usize>> = vec![vec![1], vec![2], vec![0]];

    assert_eq!(dfs_recursive(&adj, 0).unwrap(), vec![0, 1, 2]);
    assert_eq!(dfs_iterative(&adj, 0).unwrap(), vec![0, 1, 2]);

    // Starting in the middle just rotates the visit order.
    assert_eq!(dfs_recursive(&adj, 1).unwrap(), vec![1, 2, 0]);
    assert_eq!(dfs_iterative(&adj, 1).unwrap(), vec![1, 2, 0]);

    // Vertex 2's only neighbour is 0, which was already visited, so the edge back
    // to the start must be ignored rather than followed again.
    assert_eq!(dfs_recursive(&adj, 2).unwrap(), vec![2, 0, 1]);
    assert_eq!(dfs_iterative(&adj, 2).unwrap(), vec![2, 0, 1]);
}

#[test]
fn single_vertex_without_edges() {
    // The smallest possible graph: one vertex and nothing else.
    let adj: Vec<Vec<usize>> = vec![vec![]];
    assert_eq!(dfs_recursive(&adj, 0).unwrap(), vec![0]);
    assert_eq!(dfs_iterative(&adj, 0).unwrap(), vec![0]);
}

#[test]
fn start_at_the_last_vertex() {
    // The last index is a valid start, and here it is a dead end.
    let adj: Vec<Vec<usize>> = vec![vec![1, 2], vec![3], vec![3, 4], vec![5], vec![5], vec![]];
    assert_eq!(dfs_recursive(&adj, 5).unwrap(), vec![5]);
    assert_eq!(dfs_iterative(&adj, 5).unwrap(), vec![5]);

    // A start at the last vertex that does have edges still works normally.
    let disc: Vec<Vec<usize>> = vec![vec![1], vec![0], vec![], vec![4], vec![3]];
    assert_eq!(dfs_recursive(&disc, 4).unwrap(), vec![4, 3]);
    assert_eq!(dfs_iterative(&disc, 4).unwrap(), vec![4, 3]);
}

#[test]
fn out_of_range_start_returns_none() {
    // An out-of-range start is refused, not clamped -- and it does not panic.
    // usize cannot be negative, so the only bad starts are >= adj.len().
    let adj: Vec<Vec<usize>> = vec![vec![1], vec![0]];
    assert_eq!(dfs_recursive(&adj, 2), None);
    assert_eq!(dfs_recursive(&adj, 99), None);
    assert_eq!(dfs_iterative(&adj, 2), None);
    assert_eq!(dfs_iterative(&adj, 99), None);
}

#[test]
fn both_versions_agree_on_every_graph() {
    // The iterative version exists for stack depth, not for a different answer, so
    // every graph and every start must give the same order from both.
    let graphs: Vec<Vec<Vec<usize>>> = vec![
        vec![vec![1, 2], vec![3], vec![3, 4], vec![5], vec![5], vec![]],
        vec![vec![1], vec![0], vec![], vec![4], vec![3]],
        vec![vec![1], vec![2], vec![0]],
        vec![vec![]],
        vec![vec![0, 1], vec![2], vec![0], vec![1]],
    ];

    for adj in &graphs {
        for start in 0..adj.len() {
            assert_eq!(dfs_recursive(adj, start), dfs_iterative(adj, start));
        }
    }
}

#[test]
fn dfs_does_not_report_shortest_paths() {
    // Vertex 4 has two paths from 0: one of length 3 (0 -> 1 -> 3 -> 4) and one of
    // length 2 (0 -> 2 -> 4). DFS dives into 0's first neighbour and never
    // reconsiders, so it walks the three-edge route. A search that reported hop
    // counts would say 2.
    let adj: Vec<Vec<usize>> = vec![vec![1, 2], vec![3], vec![4], vec![4], vec![]];

    assert_eq!(dfs_recursive(&adj, 0).unwrap(), vec![0, 1, 3, 4, 2]);
    assert_eq!(dfs_iterative(&adj, 0).unwrap(), vec![0, 1, 3, 4, 2]);
}
