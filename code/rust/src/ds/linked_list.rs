//! Singly linked list: every node holds a value plus a `Box` pointing at the next node.
//!
//! Ownership is managed by hand here instead of reaching for the standard library's
//! `LinkedList` — because how ownership and the borrow checker behave on a linked list
//! is the most worth-reading part of the Rust version.

// region type
/// A node: a value plus an owning pointer to the next node (`None` at the tail).
///
/// `Box<Node<T>>` is an "owning pointer to heap memory": it exclusively owns the block
/// it points at, and frees it automatically when it goes out of scope. The list thus
/// forms a chain of ownership: head owns the first node, the first node owns the second,
/// and so on — tearing the list down requires no hand-written release code.
#[derive(Debug)]
struct Node<T> {
    value: T,
    /// `Option` says "there may be no next node". Rust has no null pointer; an empty list is `None`.
    next: Option<Box<Node<T>>>,
}

/// Singly linked list: it holds only the head pointer, with the length counted separately.
#[derive(Debug)]
pub struct LinkedList<T> {
    head: Option<Box<Node<T>>>,
    len: usize,
}
// endregion type

impl<T> LinkedList<T> {
    pub fn new() -> Self {
        Self { head: None, len: 0 }
    }

    // region core
    pub fn push_front(&mut self, value: T) {
        /*
         * `self.head.take()` is the key here: it moves the value out of head and
         * leaves a `None` behind in its place.
         *
         * Writing `next: self.head` directly would make the compiler complain —
         * that would mean borrowing self.head and moving it at the same time,
         * which the borrow checker does not allow. take() hands ownership over
         * in a single step, and the problem disappears.
         */
        let node = Box::new(Node {
            value,
            next: self.head.take(),
        });
        self.head = Some(node);
        self.len += 1;
    }

    pub fn pop_front(&mut self) -> Option<T> {
        /*
         * The question mark in `let node = self.head.take()?;` is the "early return"
         * syntax: if self.head is None we return None straight away; otherwise we take
         * the value out and carry on. That disposes of the empty-list case in one line,
         * with no `if` needed.
         */
        let node = self.head.take()?;
        self.head = node.next; /* the head pointer moves on; the old node leaves the list */
        self.len -= 1;
        Some(node.value) /* when node goes out of scope, the Box it owns is freed automatically */
    }

    pub fn reverse(&mut self) {
        let mut prev: Option<Box<Node<T>>> = None;
        let mut curr = self.head.take();
        while let Some(mut node) = curr {
            /* Key: move the successor out before rewiring, or the rest of the nodes are lost. */
            curr = node.next.take();
            node.next = prev; /* the pointer turns around */
            prev = Some(node);
        }
        self.head = prev; /* the old tail has become the new head */
    }
    // endregion core

    pub fn find(&self, target: &T) -> Option<usize>
    where
        T: PartialEq,
    {
        /*
         * as_deref() turns Option<Box<Node<T>>> into Option<&Node<T>>,
         * so we only borrow the node and never take ownership of it.
         */
        let mut curr = self.head.as_deref();
        let mut index = 0;
        while let Some(node) = curr {
            if node.value == *target {
                return Some(index);
            }
            curr = node.next.as_deref();
            index += 1;
        }
        None /* "not found" is None, not -1 */
    }

    pub fn is_empty(&self) -> bool {
        self.head.is_none()
    }

    pub fn len(&self) -> usize {
        self.len
    }
}

/*
 * Default is written by hand rather than using #[derive(Default)].
 * The derive macro would add a pointless `T: Default` bound, which would stop a
 * list whose element type has no Default from calling default() at all.
 * Implementing it ourselves lifts that restriction.
 */
impl<T> Default for LinkedList<T> {
    fn default() -> Self {
        Self::new()
    }
}
