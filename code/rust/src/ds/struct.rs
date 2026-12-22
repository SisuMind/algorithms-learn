//! Struct: a composite type that bundles several fields into one value.
//!
//! A struct is the simplest way to say "these pieces of data belong together".
//! A rectangle has a width and a height; instead of passing two loose integers
//! around and hoping nobody swaps them, we declare one type that carries both.
//!
//! The interesting part is `#[derive(...)]`. Rust does not give a type any
//! behaviour for free: printing it, copying it and comparing it are all traits
//! that must be implemented, and `derive` asks the compiler to write the
//! obvious implementation for us.

// region type
/*
 * `Copy` is opt-in, and that is a deliberate design decision. If every type
 * were silently copyable, moving a big `Vec` would quietly duplicate it and
 * double the memory use. So Rust makes you say out loud "this type is small
 * enough that a bitwise copy is fine". Two `i32` fields qualify.
 *
 * `Clone` is the explicit version: `.clone()` makes a copy you can see in the
 * source. `Copy` types also implement `Clone` automatically.
 *
 * `PartialEq` / `Eq` give `==`; `Debug` gives `{:?}` for printing.
 */
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub struct Rectangle {
    pub width: i32,
    pub height: i32,
}
// endregion type

impl Rectangle {
    pub fn new(width: i32, height: i32) -> Self {
        /* Field shorthand: `width` alone means `width: width`. */
        Self { width, height }
    }

    // region core
    pub fn area(&self) -> i32 {
        /* `&self` borrows the rectangle, so calling area() never consumes it. */
        self.width * self.height
    }

    pub fn perimeter(&self) -> i32 {
        /* The parentheses matter: 2 * self.width + self.height would count the height only once. */
        2 * (self.width + self.height)
    }

    pub fn is_square(&self) -> bool {
        /* Compare the fields with each other rather than caching a flag that could go stale. */
        self.width == self.height
    }

    pub fn scaled(&self, factor: i32) -> Self {
        /*
         * Build a fresh value rather than writing self.width *= factor.
         *
         * `&self` is an immutable borrow, so the compiler would reject the
         * mutating version anyway — the type system proves the original is
         * untouched. Returning `Self` by value hands the caller an independent
         * rectangle.
         */
        Self::new(self.width * factor, self.height * factor)
    }

    pub fn equals(&self, other: &Rectangle) -> bool {
        /*
         * `&Rectangle` is a borrowed reference: no copy is made, and the
         * borrow checker guarantees we cannot modify the argument.
         *
         * `#[derive(PartialEq)]` already implements `==` field by field, so
         * this method is redundant in real code. It exists to keep the six
         * implementations of this page line-for-line comparable.
         */
        self.width == other.width && self.height == other.height
    }
    // endregion core
}
