//! Stack: a LIFO (Last In First Out) linear data structure.
//!
//! "Last in, first out" means the element pushed most recently is the first one taken out.
//! Picture a pile of plates — you can only put a new plate on top, and only take one off the top.
//!
//! Rust already ships `Vec<T>` (a growable array), so this implementation is short:
//! the top of the stack maps to the end of the Vec, and `push` / `pop` are exactly the
//! stack's push / pop.

// region type
/*
 * `#[derive(Debug, Default)]` makes the compiler generate two implementations:
 *   - Debug: printable with {:?}, which makes debugging easier
 *   - Default: `Stack::default()` gives you an empty stack
 */
#[derive(Debug, Default)]
pub struct Stack<T> {
    items: Vec<T>,
}
// endregion type

impl<T> Stack<T> {
    pub fn new() -> Self {
        Self { items: Vec::new() }
    }

    // region core
    pub fn push(&mut self, value: T) {
        /* Vec::push appends at the end, amortised O(1); growing the buffer is Vec's own job. */
        self.items.push(value);
    }

    /*
     * An empty stack returns `None` instead of panicking.
     *
     * This is Rust's most important design habit: put "there may be no value" into the
     * return type, and the compiler forces every caller to deal with it. You cannot even
     * opt out — leaving an `Option` unhandled produces a warning.
     * Compare C's "return bool + out-parameter" or C++'s "throw an exception":
     * here failure is part of the type, so it cannot be hidden or forgotten.
     */
    pub fn pop(&mut self) -> Option<T> {
        self.items.pop() /* Vec::pop already returns None when it is empty */
    }

    /*
     * peek returns `Option<&T>` — note that it is a reference.
     * The top element stays in the stack, so returning a reference avoids copying it again.
     */
    pub fn peek(&self) -> Option<&T> {
        self.items.last()
    }
    // endregion core

    pub fn is_empty(&self) -> bool {
        self.items.is_empty()
    }

    pub fn len(&self) -> usize {
        self.items.len()
    }
}
