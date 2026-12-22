//! Heap: a binary min-heap of `i32` stored in one flat `Vec`.
//!
//! A heap keeps the smallest element permanently reachable at index 0, so "give me
//! the minimum" is one array read. The price is that the array is NOT sorted: it only
//! obeys the *heap property*, "every parent is <= both of its children". That weaker
//! promise is exactly what makes push and pop cheap (O(log n) each) instead of the
//! O(n) it would cost to keep a fully sorted array.
//!
//! There is no tree in memory at all. The tree shape is IMPLICIT in the indices:
//!
//! ```text
//! parent(i) = (i - 1) / 2      integer division
//! left(i)   = 2 * i + 1
//! right(i)  = 2 * i + 2
//! ```
//!
//! so `data[0]` is the root, and therefore always the minimum.

// region type
/*
 * `#[derive(Debug, Default)]` makes the compiler generate two implementations:
 *   - Debug: printable with {:?}, which makes debugging easier
 *   - Default: `Heap::default()` gives you an empty heap, which also satisfies the
 *     "every `new` should have a `default`" convention the linter enforces
 *
 * The whole state is this one Vec; the "tree" is nothing but index arithmetic.
 */
#[derive(Debug, Default)]
pub struct Heap {
    data: Vec<i32>,
}
// endregion type

impl Heap {
    pub fn new() -> Self {
        Self { data: Vec::new() }
    }

    // region core
    /*
     * Sift up: move the element at index i towards the root until its parent is <= it.
     *
     * The loop stops at i == 0 because index 0 has no parent. usize is unsigned, so
     * (0 - 1) would wrap around to a huge number and panic on the bounds check --
     * that is why i > 0 must be tested BEFORE computing the parent.
     */
    fn sift_up(&mut self, mut i: usize) {
        while i > 0 {
            let parent = (i - 1) / 2; /* integer division: both children share one parent */
            // ">= " rather than ">": an equal child is not a violation, and swapping
            // equal elements would be pointless work.
            if self.data[i] >= self.data[parent] {
                return;
            }
            self.data.swap(i, parent);
            /* Keep walking from the parent: the value may still be smaller than the grandparent. */
            i = parent;
        }
    }

    /*
     * Sift down: move the element at index i towards the leaves until it is <= both children.
     *
     * The child we swap with must be the SMALLER of the two. Swapping with the larger one
     * would leave a value at index i that is bigger than the smaller child still sitting
     * below it, which breaks the heap property outright -- and the bug only shows up later,
     * as a wrong pop order.
     */
    fn sift_down(&mut self, mut i: usize) {
        let n = self.data.len();
        loop {
            let left = 2 * i + 1;
            // No left child means no children at all: the array is filled level by
            // level, so a missing left child implies a missing right child.
            if left >= n {
                return;
            }
            let right = left + 1;
            let mut smallest = left;
            /* The right child only exists when right < n; reading it otherwise panics. */
            if right < n && self.data[right] < self.data[left] {
                smallest = right;
            }
            /* Already <= the smaller child, so <= both children: done. */
            if self.data[smallest] >= self.data[i] {
                return;
            }
            self.data.swap(i, smallest);
            i = smallest;
        }
    }

    pub fn push(&mut self, value: i32) {
        /*
         * The new value goes to the very end of the Vec, which is the next free leaf
         * of the implicit tree. Appending keeps the shape of the tree perfect, but the
         * value may now be smaller than its parent, so it has to be sifted up.
         */
        self.data.push(value);
        // Sift up from the element we just appended; computing the index from len()
        // rather than hard-coding 0 is what makes push work on a non-empty heap too.
        let last = self.data.len() - 1;
        self.sift_up(last);
    }

    /*
     * An empty heap returns `None` instead of panicking.
     *
     * This is Rust's most important design habit: put "there may be no value" into the
     * return type, and the compiler forces every caller to deal with it. You cannot even
     * opt out -- leaving an `Option` unhandled produces a warning.
     * Compare C's "return bool + out-parameter" or C++'s "throw an exception":
     * here failure is part of the type, so it cannot be hidden or forgotten.
     */
    pub fn pop(&mut self) -> Option<i32> {
        if self.data.is_empty() {
            return None;
        }
        let smallest = self.data[0];
        /*
         * The minimum is index 0, so removing it leaves a hole at the root. Fill that hole
         * with the LAST element: it is the bottom-right leaf, and moving it to the root keeps
         * the tree perfectly shaped. It is almost certainly too big to be a root though.
         */
        let last = self.data.pop()?;
        // Careful: with a one-element heap the Vec is already empty here, so writing
        // index 0 would panic. The guard is not optional.
        if !self.data.is_empty() {
            self.data[0] = last;
            self.sift_down(0);
        }
        Some(smallest)
    }

    /*
     * peek returns `Option<i32>` by value rather than `Option<&i32>`: an i32 is `Copy`,
     * so handing back a copy costs nothing and saves the caller a dereference.
     */
    pub fn peek(&self) -> Option<i32> {
        // data[0] is the root of the implicit tree, i.e. the minimum. `first()` yields
        // None for an empty Vec, so no separate emptiness check is needed.
        self.data.first().copied()
    }
    // endregion core

    pub fn is_empty(&self) -> bool {
        self.data.is_empty()
    }

    pub fn size(&self) -> usize {
        self.data.len()
    }
}
