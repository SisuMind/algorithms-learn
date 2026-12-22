//! Graph: vertices joined by edges, stored as an adjacency list.
//!
//! A graph is the most general structure in this tutorial. An array, a linked list
//! and a tree all hand you a canonical order and a single "next" element; a graph
//! hands you neither. A vertex is identified only by its id, and the only question
//! you can ask about it is "which vertices does this one point at?".
//!
//! This implementation is a *directed* graph over the vertex ids `0 .. n-1`, so the
//! edge `0 -> 1` does not imply the edge `1 -> 0`.
//!
//! Storage is an adjacency list: one growable `Vec` of out-neighbours per vertex.
//! `Vec<Vec<usize>>` grows and frees itself, so there is no `Drop` to write and no
//! raw pointer to own.

// region type
// `#[derive(Debug, Default)]` makes the compiler generate two implementations:
//   - Debug: printable with {:?}, which makes debugging easier
//   - Default: `Graph::default()` gives you a graph with no vertices. Hand-writing
//     Default would only be needed if a generic field forced a needless bound.
#[derive(Debug, Default)]
pub struct Graph {
    /// adjacency[v] holds the ids of the vertices that v points at, in the order
    /// the edges were added. The vertex id *is* the index into this outer Vec, so
    /// ids run 0, 1, 2, ... and are never reused.
    adjacency: Vec<Vec<usize>>,
    /// A counter, so edge_count() is O(1) instead of summing every list.
    edges: usize,
}
// endregion type

impl Graph {
    pub fn new() -> Self {
        Self::default()
    }

    // region core
    /// Append a new vertex with no edges and return its id. O(1).
    ///
    /// The id is simply "how many vertices existed before this call", which is what
    /// makes `adjacency[id]` a valid lookup afterwards.
    pub fn add_vertex(&mut self) -> usize {
        self.adjacency.push(Vec::new());
        self.adjacency.len() - 1
    }

    /// Add the directed edge `from -> to`. O(degree of `from`).
    ///
    /// Returns `None` when either id is out of range. Rust has no exceptions, so the
    /// failure is part of the return type and the compiler forces every caller to
    /// deal with it — you cannot quietly ignore a bad id.
    pub fn add_edge(&mut self, from: usize, to: usize) -> Option<()> {
        // `to` is checked against the length *before* we take the mutable borrow of
        // `from`'s list, because the borrow checker will not let us read
        // self.adjacency while that mutable borrow is still alive.
        if to >= self.adjacency.len() {
            return None;
        }
        let out = self.adjacency.get_mut(from)?;

        // De-duplicate. Without this check a repeated add_edge would store the same
        // neighbour twice and every traversal would visit that vertex twice.
        if out.contains(&to) {
            // Already there: nothing to do, and `edges` must not move.
            return Some(());
        }
        out.push(to);
        self.edges += 1;
        Some(())
    }

    /// Whether the directed edge `from -> to` exists. O(degree of `from`).
    ///
    /// `None` means "the question does not make sense, one of the ids is out of range";
    /// `Some(false)` means "the ids are fine and there is no such edge".
    pub fn has_edge(&self, from: usize, to: usize) -> Option<bool> {
        if to >= self.adjacency.len() {
            return None;
        }
        let out = self.adjacency.get(from)?;
        // A linear scan of one neighbour list — no index to jump to. That is the price
        // an adjacency list pays for using O(V + E) memory instead of an O(V^2) matrix.
        Some(out.contains(&to))
    }

    /// The out-neighbours of `v`, in the order the edges were added. O(1) to obtain.
    ///
    /// Returns a borrowed slice rather than a copy: the caller can read the neighbours
    /// but cannot modify them, and nothing is duplicated.
    pub fn neighbors(&self, v: usize) -> Option<&[usize]> {
        self.adjacency.get(v).map(Vec::as_slice)
    }
    // endregion core

    /// How many vertices the graph has. O(1).
    pub fn vertex_count(&self) -> usize {
        self.adjacency.len()
    }

    /// How many directed edges the graph has. O(1), because it is a counter.
    pub fn edge_count(&self) -> usize {
        self.edges
    }

    /// Whether the graph has no vertices at all. O(1).
    ///
    /// Note that "empty" means "no vertices". A graph with vertices but no edges is not
    /// empty, it just has `edge_count() == 0`.
    pub fn is_empty(&self) -> bool {
        self.adjacency.is_empty()
    }
}
