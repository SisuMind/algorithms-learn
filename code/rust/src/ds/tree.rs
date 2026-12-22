//! Binary search tree (BST): a tree where every node keeps a value and two children.
//!
//! The rule that makes it a *search* tree is the invariant: for every node,
//! everything in its left subtree is smaller than that node's value, and
//! everything in its right subtree is larger. Because of that rule a lookup never
//! scans the whole tree -- it compares once, throws away half of what is left, and
//! repeats.
//!
//! `Box<Node>` inside an `Option` is the standard shape for a tree in Rust: a
//! `Box` is an owning pointer to heap memory that frees itself when it goes out
//! of scope, and `Option` stands for "there may be no child here" (Rust has no
//! null pointer). The tricky part is mutation, which needs `take()` -- see the
//! `Drop` implementation at the bottom of this file.
//!
//! Deliberately missing: deletion. It is by far the hardest operation (the node to
//! remove may have two children) and is left as an exercise.

/*
 * insert_into returns true when it actually created a node, so that `insert` knows
 * whether the cached length has to grow. The duplicate case returns false.
 *
 * Recursion fits a tree perfectly: the part below a node is itself a tree, so
 * "insert into this subtree" is the very same problem one level down. The
 * invariant tells us which side to descend into, so we only ever recurse into ONE
 * child and never both -- that is why insert is O(h) and not O(n).
 */
fn insert_into(slot: &mut Option<Box<Node>>, value: i32) -> bool {
    match slot {
        None => {
            // The slot is empty, so this is exactly where the value belongs. Note
            // that we write through `slot` rather than returning a new subtree:
            // `slot` is a mutable borrow, so the caller keeps its own pointer and
            // the root needs no special case.
            *slot = Some(Box::new(Node {
                value,
                left: None,
                right: None,
            }));
            true
        }
        Some(node) => {
            if value < node.value {
                insert_into(&mut node.left, value)
            } else if value > node.value {
                insert_into(&mut node.right, value)
            } else {
                // value == node.value: already present. Doing nothing keeps
                // duplicates out, and returning false leaves the length alone.
                false
            }
        }
    }
}

/*
 * At every node the invariant lets us throw away a whole subtree: smaller means
 * left, larger means right. A lookup therefore walks a single path from the root
 * downwards, which is at most h + 1 nodes.
 *
 * as_deref() turns Option<Box<Node>> into Option<&Node>, so we only ever borrow
 * the nodes and never take ownership of them.
 */
fn contains(node: Option<&Node>, value: i32) -> bool {
    match node {
        None => false, // walked off the end of a branch
        Some(n) => {
            if value == n.value {
                true
            } else if value < n.value {
                contains(n.left.as_deref(), value)
            } else {
                contains(n.right.as_deref(), value)
            }
        }
    }
}

/*
 * The visiting order is "left subtree, this node, right subtree". By the invariant
 * every value on the left is smaller than this node and every value on the right
 * is larger, and the two recursive calls have already sorted their own subtrees --
 * so the three pieces concatenate into one ascending run.
 */
fn collect(node: Option<&Node>, out: &mut Vec<i32>) {
    if let Some(n) = node {
        collect(n.left.as_deref(), out); // 1. everything smaller, already sorted
        out.push(n.value); // 2. this node, larger than all of the above
        collect(n.right.as_deref(), out); // 3. everything larger, already sorted
    }
    // An empty subtree contributes nothing; that is what stops the recursion.
}

/*
 * The longest path through a node is the longer of the two paths below it, plus
 * the single edge joining the node to its child. Returning -1 for an empty
 * subtree is what makes the arithmetic come out right: a leaf's height is
 * max(-1, -1) + 1 = 0.
 */
fn height_of(node: Option<&Node>) -> i32 {
    match node {
        None => -1,
        Some(n) => std::cmp::max(height_of(n.left.as_deref()), height_of(n.right.as_deref())) + 1,
    }
}

// region type
/// A node: a value plus owning pointers to its left and right child.
///
/// `Option<Box<Node>>` is "an owning pointer that may be absent". The children
/// own their subtrees, so tearing the whole tree down requires no hand-written
/// release code -- dropping the root drops everything below it.
#[derive(Debug)]
struct Node {
    value: i32,
    left: Option<Box<Node>>,
    right: Option<Box<Node>>,
}

/// Binary search tree of `i32`: it holds only the root pointer, with the node
/// count kept separately so that `len` is O(1).
#[derive(Debug, Default)]
pub struct Tree {
    root: Option<Box<Node>>,
    len: usize,
}
// endregion type

impl Tree {
    pub fn new() -> Self {
        Self { root: None, len: 0 }
    }

    // region core
    /// Insert a value. O(h), where h is the height of the tree.
    ///
    /// Inserting a value that is already present is a no-op: the tree keeps one
    /// node per distinct value, so `len` does not change.
    pub fn insert(&mut self, value: i32) {
        if insert_into(&mut self.root, value) {
            self.len += 1;
        }
    }

    /// Whether the value is in the tree. O(h).
    pub fn find(&self, value: i32) -> bool {
        contains(self.root.as_deref(), value)
    }

    /// The smallest value. O(h).
    ///
    /// An empty tree returns `None` instead of panicking: Rust's habit is to put
    /// "there may be no value" into the return type, and the compiler then forces
    /// every caller to deal with it. You cannot even opt out -- leaving an
    /// `Option` unhandled produces a warning.
    pub fn min(&self) -> Option<i32> {
        // The question mark is the "early return" syntax: if the tree is empty we
        // return None straight away, otherwise we carry on with a reference to the
        // root node.
        let mut curr = self.root.as_deref()?;
        // The smallest value is the leftmost node: the invariant says everything
        // smaller than a node sits on its left, so keep going left until there is
        // no left child. The right side never has to be looked at.
        while let Some(left) = curr.left.as_deref() {
            curr = left;
        }
        Some(curr.value)
    }

    /// The largest value. O(h). `None` on an empty tree.
    pub fn max(&self) -> Option<i32> {
        let mut curr = self.root.as_deref()?;
        // Mirror image of min: keep going right until there is no right child.
        while let Some(right) = curr.right.as_deref() {
            curr = right;
        }
        Some(curr.value)
    }

    /// All values in ascending order. O(n).
    pub fn in_order(&self) -> Vec<i32> {
        let mut out = Vec::new();
        collect(self.root.as_deref(), &mut out);
        out
    }

    /// Height: the number of edges on the longest root-to-leaf path. O(n).
    ///
    /// An empty tree has height -1, a single node has height 0.
    pub fn height(&self) -> i32 {
        height_of(self.root.as_deref())
    }
    // endregion core

    pub fn is_empty(&self) -> bool {
        self.root.is_none()
    }

    pub fn len(&self) -> usize {
        self.len
    }
}

/*
 * Why this Drop implementation exists, and why it needs take().
 *
 * A degenerate tree is a chain n nodes deep, and the default drop of a Box<Node>
 * recurses n deep as well -- deep enough to overflow the stack for a large n. So
 * the tree is torn down iteratively, with an explicit stack of nodes still to be
 * visited.
 *
 * take() is what makes that possible: it moves a child out of its parent and
 * leaves `None` behind. Writing `pending.push(node.left)` instead would not
 * compile, because you cannot move a single field out of a node that is still
 * owned by a Box -- take() hands ownership over in one step, and the problem
 * disappears. Deletion (left as an exercise) needs exactly the same tool.
 */
impl Drop for Tree {
    fn drop(&mut self) {
        let mut pending: Vec<Box<Node>> = Vec::new();
        if let Some(root) = self.root.take() {
            pending.push(root);
        }
        while let Some(mut node) = pending.pop() {
            if let Some(left) = node.left.take() {
                pending.push(left);
            }
            if let Some(right) = node.right.take() {
                pending.push(right);
            }
            // node goes out of scope here, but both of its children are already
            // None, so dropping it does not recurse any further.
        }
    }
}
