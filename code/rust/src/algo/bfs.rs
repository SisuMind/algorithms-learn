//! Breadth-first search (BFS): explore a graph one ring at a time.
//!
//! Start at one vertex, look at all of its neighbours, then all of *their*
//! neighbours, and so on. Picture a stone dropped in a pond: the ripples spread
//! outwards, and everything the same distance from the centre is touched by the
//! same ripple.
//!
//! The graph is a plain adjacency list, not a graph object: `adj[v]` holds the
//! out-neighbours of vertex `v`, and vertices are numbered `0 .. adj.len() - 1`.
//!
//! The whole difference between BFS and a depth-first search is the container the
//! pending vertices wait in: a queue here (first in, first out), so the search goes
//! wide; a depth-first search uses a stack (last in, first out) and goes deep.
//!
//! Rust's habit is to put "there may be no value" into the return type instead of
//! panicking, so an out-of-range `start` makes both functions return `None` and the
//! compiler forces every caller to deal with it.

use std::collections::VecDeque;

// region core
/// Breadth-first search from `start`: the vertices in the order they are reached.
///
/// Returns `None` when `start` is not one of `0 .. adj.len() - 1`.
/// Time O(V + E), space O(V).
pub fn bfs(adj: &[Vec<usize>], start: usize) -> Option<Vec<usize>> {
    // Reject a start that is not a vertex id before touching the graph at all.
    // Returning None rather than letting `adj[start]` panic keeps the failure in
    // the type, where the caller cannot forget about it.
    if start >= adj.len() {
        return None;
    }

    // visited[v] means "v has already been put in the queue". Allocating the whole
    // vector up front costs O(V) and lets us test a vertex in one step, instead of
    // scanning a list of seen vertices (which would be O(V) per test).
    let mut visited = vec![false; adj.len()];

    // Mark the start visited at the moment it goes INTO the queue, not when it
    // comes out. Marking on dequeue is the classic BFS bug: a vertex would then be
    // enqueued once per incoming edge, the queue could swell to O(E) entries, and a
    // dense graph would silently turn a linear search into a quadratic one.
    visited[start] = true;

    // VecDeque is a ring buffer: push_back adds at the back and pop_front takes
    // from the front, both in O(1). A plain Vec with remove(0) would shift every
    // remaining element over, making each dequeue O(n) and the search O(V^2).
    let mut queue: VecDeque<usize> = VecDeque::new();
    queue.push_back(start);
    let mut order = Vec::with_capacity(adj.len());

    while let Some(v) = queue.pop_front() {
        // Take the vertex that has been waiting longest. Everything enqueued later
        // sits behind it, so vertices come out in non-decreasing distance from the
        // start: first the whole distance-1 ring, then distance 2, ...
        order.push(v);

        for &w in &adj[v] {
            // A well-formed adjacency list never points outside 0 .. n-1. Skipping
            // such an edge keeps a malformed input from panicking.
            if w >= adj.len() {
                continue;
            }
            if visited[w] {
                continue;
            }
            // Mark first, then enqueue. The two have to happen together, because
            // the mark is exactly what stops the next edge enqueuing w again.
            visited[w] = true;
            queue.push_back(w);
        }
    }

    Some(order)
}

/// The hop distance from `start` to every vertex, `None` for the unreachable ones.
///
/// Returns `None` (for the whole call) when `start` is not one of
/// `0 .. adj.len() - 1`. Time O(V + E), space O(V).
pub fn bfs_distances(adj: &[Vec<usize>], start: usize) -> Option<Vec<Option<usize>>> {
    if start >= adj.len() {
        return None;
    }

    // Here the distance vector doubles as the visited vector: `None` means "not
    // seen yet", so no separate visited vector is needed. Rust has no negative
    // integers in a `usize`, so `Option` says "unreachable" far more honestly
    // than a magic number ever could.
    let mut dist: Vec<Option<usize>> = vec![None; adj.len()];
    dist[start] = Some(0);

    // The queue carries (vertex, distance) pairs so the loop never has to look a
    // distance back up and unwrap it.
    let mut queue: VecDeque<(usize, usize)> = VecDeque::new();
    queue.push_back((start, 0));

    while let Some((v, d)) = queue.pop_front() {
        for &w in &adj[v] {
            if w >= adj.len() {
                continue;
            }
            if dist[w].is_some() {
                continue;
            }
            // The first time we reach w is through v, and the queue guarantees v is
            // at the smallest possible distance, so d + 1 is the length of a
            // shortest path. That argument only works because every edge costs the
            // same; a weighted graph needs Dijkstra instead.
            dist[w] = Some(d + 1);
            queue.push_back((w, d + 1));
        }
    }

    Some(dist)
}
// endregion core
