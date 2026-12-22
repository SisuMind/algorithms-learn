//! Queue: a FIFO (First In First Out) linear data structure.
//!
//! "First in, first out" means the element enqueued most recently comes out last.
//! Picture the queue at a shop counter — newcomers join at the back, and the person at
//! the front is served and leaves first.
//!
//! This is a ring buffer: one fixed-length `Vec` plus the index of the front element and
//! a count of live slots. Nothing is ever shifted — `enqueue` writes at
//! `(head + size) % capacity` and `dequeue` only moves `head` forward, so both are O(1).
//! Rust's `VecDeque` does exactly this, but writing it out by hand is the point.

/// The capacity the buffer starts with. Not 1, because growing is expensive and a queue
/// that grows on every other enqueue would defeat the point of an amortised O(1).
const INITIAL_CAPACITY: usize = 8;

// region type
/*
 * The slots are `Option<T>` rather than plain `T`. A ring buffer must allocate its whole
 * capacity up front, and an unused slot must not pretend to hold a `T` — so `None` marks
 * "nothing here", and the queue works even for a `T` that has no `Default`.
 *
 * `#[derive(Debug)]` makes the struct printable with `{:?}`, which makes debugging easier.
 * `Default` is written by hand further down, not derived.
 */
#[derive(Debug)]
pub struct Queue<T> {
    /// Length of this Vec is the capacity; only `size` slots starting at `head` are live.
    buffer: Vec<Option<T>>,
    /// Index of the front element, i.e. what `dequeue` returns next.
    head: usize,
    /// How many slots are currently in use.
    size: usize,
}
// endregion type

impl<T> Queue<T> {
    pub fn new() -> Self {
        Self {
            /* `map(|_| None).collect()` builds a Vec of `n` empty slots. `vec![None; n]`
             * would not do: it needs `T: Clone`, and a queue should not demand that. */
            buffer: (0..INITIAL_CAPACITY).map(|_| None).collect(),
            head: 0,
            size: 0,
        }
    }

    // region core
    /// Enqueue: add a value at the back. Amortised O(1) — most calls write one slot, but
    /// the call that finds the buffer full copies every live element across, which is O(n).
    /// Capacity doubles, so n enqueues copy about 2n elements in total: still O(1) each.
    pub fn enqueue(&mut self, value: T) {
        /* Grow only when every slot is taken. The test is against the capacity, not
         * against "head is at the end": a ring buffer is full when all slots are in use,
         * wherever head happens to be pointing. */
        if self.size == self.buffer.len() {
            self.grow();
        }
        /* The back index is where the next element goes. The modulo is what makes this a
         * ring: once it runs past the end of the buffer it wraps to the start, reusing the
         * slots that earlier dequeues freed. */
        let back = (self.head + self.size) % self.buffer.len();
        self.buffer[back] = Some(value);
        /* Bump the counter last, so nothing ever sees a size that counts an unwritten slot. */
        self.size += 1;
    }

    /// Dequeue: remove and return the front element. O(1).
    ///
    /// An empty queue returns `None` instead of panicking. This is Rust's most important
    /// design habit: put "there may be no value" into the return type and the compiler
    /// forces every caller to deal with it — leaving an `Option` unhandled is a warning.
    pub fn dequeue(&mut self) -> Option<T> {
        if self.size == 0 {
            return None;
        }
        /* `take()` moves the value out of the slot and leaves `None` behind, so the slot
         * stops owning whatever it held without us having to replace it by hand. */
        let value = self.buffer[self.head].take();
        /* This is the whole trick: instead of shifting every remaining element down by one
         * (O(n)), we only move the head index forward, and the modulo wraps it back to 0
         * when it falls off the end of the buffer. */
        self.head = (self.head + 1) % self.buffer.len();
        self.size -= 1;
        value
    }

    /// Look at the front element without removing it. O(1).
    ///
    /// Returns `Option<&T>` — note the reference: the element stays in the queue, so
    /// handing back a reference avoids copying it once more.
    pub fn front(&self) -> Option<&T> {
        if self.size == 0 {
            return None;
        }
        /* `as_ref()` turns `Option<T>` into `Option<&T>` without taking ownership. */
        self.buffer[self.head].as_ref()
    }

    /// Replace the buffer with one twice as big. O(n), but it happens rarely.
    ///
    /// Growing a ring buffer is not the same as growing a plain dynamic array. A plain
    /// dynamic array always starts at index 0, so it can be copied straight across. A ring
    /// buffer may be split into two runs — one from `head` to the end, one from 0 to
    /// `head - 1` — and copying that layout as-is would leave the front of the queue in the
    /// middle of the new buffer. So we walk the elements in logical order (front to back)
    /// and write them from index 0, which "unrolls" the ring; `head` becomes 0 again.
    fn grow(&mut self) {
        /* Never zero: `new()` allocates INITIAL_CAPACITY slots and only `grow` changes the
         * capacity, so the modulo below can never divide by zero. */
        let old_capacity = self.buffer.len();
        let mut bigger: Vec<Option<T>> = (0..old_capacity * 2).map(|_| None).collect();
        for i in 0..self.size {
            bigger[i] = self.buffer[(self.head + i) % old_capacity].take();
        }
        self.buffer = bigger;
        self.head = 0;
    }
    // endregion core

    pub fn is_empty(&self) -> bool {
        /* Compared with 0 rather than with the capacity: a ring buffer may have plenty of
         * free slots and still be empty. */
        self.size == 0
    }

    pub fn len(&self) -> usize {
        self.size
    }
}

/*
 * Default is written by hand rather than using #[derive(Default)].
 * The derive macro would add a pointless `T: Default` bound, which would stop a
 * queue whose element type has no Default from calling default() at all.
 * Implementing it ourselves lifts that restriction.
 */
impl<T> Default for Queue<T> {
    fn default() -> Self {
        Self::new()
    }
}
