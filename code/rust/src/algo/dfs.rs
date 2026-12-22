//! Depth-first search (DFS): walk a graph by going as deep as possible first.
//!
//! The whole algorithm in one sentence: **go as deep as you can, and only when you
//! hit a dead end do you back up and try the next branch.**
//!
//! Picture a maze. At every junction you take the first corridor you have not walked
//! yet and keep going. When you reach a dead end you walk back to the last junction
//! that still has an unexplored corridor, and take that one. When no junction has
//! anything left, the maze is explored. A nested folder tree behaves the same way:
//! you open a folder, open a subfolder, open a sub-subfolder, and only come back up
//! when a folder has nothing left to open.
//!
//! The input is a plain adjacency list, not a graph object: `adj[v]` holds the
//! out-neighbours of vertex `v` in insertion order, and vertices are numbered
//! `0 .. adj.len() - 1`.
//!
//! Two things are worth remembering before reading the code:
//!
//! * The **visited set is mandatory**. A graph may contain a cycle such as
//!   0 -> 1 -> 2 -> 0, and without the visited check the search walks round it for
//!   ever.
//! * DFS finds *a* path, never the shortest one. If you need hop counts, that is
//!   breadth-first search's job.
//!
//! Rust's habit is to put "there may be no value" into the return type instead of
//! panicking, so an out-of-range `start` makes both functions return `None` and the
//! compiler forces every caller to deal with it.

// region core
/// Depth-first search from `start`: the vertices in the order they are first reached.
///
/// Only the vertices reachable from `start` are reported, so a disconnected graph
/// gives back just the component `start` sits in.
///
/// Returns `None` when `start` is not one of `0 .. adj.len() - 1`.
/// Time O(V + E), space O(V).
pub fn dfs_recursive(adj: &[Vec<usize>], start: usize) -> Option<Vec<usize>> {
    // Reject a start that is not a vertex id before touching the graph at all.
    // Returning None rather than letting `adj[start]` panic keeps the failure in
    // the type, where the caller cannot forget about it, and the message stays
    // about the argument that was actually wrong.
    if start >= adj.len() {
        return None;
    }

    // visited[v] means "v has already been recorded in order". Allocating the whole
    // vector up front costs O(V) and lets us test a vertex in one step, instead of
    // scanning a list of seen vertices, which would be O(V) per test and turn the
    // whole search into O(V * (V + E)).
    let mut visited = vec![false; adj.len()];

    // order is the answer we are building: each vertex is appended exactly once, at
    // the moment it is first reached.
    let mut order = Vec::with_capacity(adj.len());

    visit(adj, start, &mut visited, &mut order);
    Some(order)
}

/// The recursive step: record `v`, then dive into each unvisited neighbour.
///
/// The mark-and-append pair at the top is what makes the search terminate. Drop the
/// `visited[v] = true` line and a graph containing 0 -> 1 -> 2 -> 0 sends this
/// function round that loop until the thread runs out of stack.
fn visit(adj: &[Vec<usize>], v: usize, visited: &mut [bool], order: &mut Vec<usize>) {
    visited[v] = true;
    order.push(v);

    // Neighbours are taken in insertion order, front to back. That is what gives DFS
    // its "first branch, then second branch" shape; the iterative version below has
    // to work to reproduce exactly this order.
    for &w in &adj[v] {
        // A well-formed adjacency list never points outside 0 .. n-1. Skipping such
        // an edge keeps a malformed input from panicking on the index below.
        if w >= adj.len() {
            continue;
        }
        if !visited[w] {
            visit(adj, w, visited, order);
        }
    }
}

/// Depth-first search with an explicit stack; returns the same order as above.
///
/// The explicit stack stands in for the call stack, which is the practical reason
/// this version exists: a graph that is one long chain of a million vertices would
/// make the recursive version recurse a million levels deep and overflow the stack.
///
/// Two details make the order come out identical to the recursive version:
///
/// 1. Neighbours are pushed in REVERSE order. A stack hands back the last thing
///    pushed, so pushing a, b, c would expand c first while recursion expands a
///    first. Pushing c, then b, then a puts a on top, so a comes out first.
/// 2. A vertex is marked visited when it is POPPED, not when it is pushed. The same
///    vertex can therefore sit on the stack several times; the first copy to pop is
///    the one that counts and the later copies are simply discarded. Marking on push
///    would change the visit order, because a vertex pushed early by one branch could
///    never be reached "the long way" by another.
///
/// Returns `None` when `start` is not one of `0 .. adj.len() - 1`.
/// Time O(V + E), space O(V).
pub fn dfs_iterative(adj: &[Vec<usize>], start: usize) -> Option<Vec<usize>> {
    // Same guard as the recursive version, for the same reasons.
    if start >= adj.len() {
        return None;
    }

    let mut visited = vec![false; adj.len()];
    let mut order = Vec::with_capacity(adj.len());

    // A Vec used as a stack: push pushes, pop takes from the end. Both are
    // amortised O(1); taking from the front with remove(0) would shift every
    // remaining element and cost O(n) per step.
    let mut stack: Vec<usize> = vec![start];

    while let Some(v) = stack.pop() {
        // A duplicate copy of a vertex we have already expanded. This is not an
        // error, it is exactly the situation described in point 2 above.
        if visited[v] {
            continue;
        }

        visited[v] = true;
        order.push(v);

        // Walk the row backwards so the first neighbour ends up on top. rev() walks
        // the slice backwards without copying it.
        for &w in adj[v].iter().rev() {
            // A well-formed adjacency list never points outside 0 .. n-1.
            if w >= adj.len() {
                continue;
            }
            // Skipping vertices already known to be visited keeps the stack from
            // filling with entries that would only be thrown away on pop.
            if !visited[w] {
                stack.push(w);
            }
        }
    }

    Some(order)
}
// endregion core
