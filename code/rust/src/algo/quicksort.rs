//! Quicksort: an in-place sorting algorithm built on a single "partition" step.
//!
//! Quicksort never moves elements one position at a time. It picks one element as the
//! **pivot**, rearranges the slice so that everything `<=` the pivot ends up on its left
//! and everything `>` the pivot ends up on its right, and then sorts the two sides
//! independently. The pivot is then already in its final position and never moves again.
//!
//! This implementation uses the **Lomuto partition scheme**, which always takes the LAST
//! element of the range as the pivot. It is the easiest scheme to read and to reproduce
//! from memory, which is why it is taught first -- but it is not the fastest one.
//!
//! Everything happens inside the slice that is passed in, so the only extra memory is
//! the recursion stack.

// region core
/// Partition `a[lo..=hi]` around the pivot `a[hi]` and return the pivot's final index.
///
/// Afterwards, with `p` being the returned index:
///
/// * every element in `a[lo..p]` is `<=` the pivot
/// * `a[p]` is the pivot itself, already in its final sorted position
/// * every element in `a[p + 1..=hi]` is `>` the pivot
///
/// Two indices walk the range:
///
/// * `i` is the **boundary**: everything before it has already been confirmed to be
///   `<=` the pivot.
/// * `j` is the **scan index**: it looks at each element of the range exactly once,
///   from `lo` up to `hi - 1`.
///
/// The scan stops at `hi - 1` on purpose: `a[hi]` is the pivot, so scanning it would
/// compare the pivot against itself and then swap it with itself.
///
/// # Panics
///
/// Panics if `hi` is out of bounds or `lo > hi`. A valid range never does that, so the
/// signature keeps a plain `usize` rather than wrapping the result in `Option`: there is
/// no "no value" case here, only a caller bug.
pub fn partition(a: &mut [i32], lo: usize, hi: usize) -> usize {
    // The pivot is the last element of the range.
    let pivot = a[hi];

    // `i` starts at `lo`: before the loop nothing has been examined, so the stretch of
    // "confirmed <= pivot" elements is empty, and an empty stretch starts at `lo`.
    let mut i = lo;

    let mut j = lo;
    while j < hi {
        if a[j] <= pivot {
            // Move this small element to the end of the "<= pivot" stretch. When
            // `i == j` this exchanges an element with itself, which is a harmless
            // no-op -- and keeping it means no `if i != j` branch, which is the main
            // reason this scheme is so short.
            //
            // `swap` is the idiomatic spelling; writing it out by hand would need two
            // temporaries and would trip the borrow checker, because two `&mut` borrows
            // of the same slice cannot be alive at once.
            a.swap(i, j);
            // Only now has the stretch actually grown, so the boundary moves right.
            i += 1;
        }
        j += 1;
    }

    // Drop the pivot into the gap at `i`. Just before this swap `a[lo..i]` holds the
    // "<= pivot" elements, `a[i..hi]` the "> pivot" ones, and `a[hi]` still holds the
    // pivot; swapping them puts the pivot exactly between the two stretches. Leaving
    // this final swap out is the most common bug in a hand-written quicksort: the
    // partition looks plausible, but the pivot never reaches its final position.
    a.swap(i, hi);

    i
}

/// Sort `a[lo..=hi]` in place. [`quicksort`] only supplies the initial bounds.
fn quicksort_range(a: &mut [i32], lo: usize, hi: usize) {
    // A stretch with fewer than two elements is already sorted. This guard is also what
    // stops the recursion -- without it the calls would run past the ends of the slice.
    if lo >= hi {
        return;
    }

    let p = partition(a, lo, hi);

    // The pivot at `p` is already final, so it is excluded from both sides: the calls
    // are `[lo, p-1]` and `[p+1, hi]`. Including `p` would recurse on a one-element
    // stretch forever. The two `if`s are not optional: `lo` and `hi` are `usize`, so
    // when `p == lo` the expression `p - 1` would wrap around and panic in debug builds
    // (and silently index garbage in release builds).
    if p > lo {
        quicksort_range(a, lo, p - 1);
    }
    if p < hi {
        quicksort_range(a, p + 1, hi);
    }
}

/// Sort the whole slice ascending, in place. Average O(n log n), worst case O(n^2).
///
/// The slice is modified in place and nothing is returned; a caller that needs to keep
/// the original has to clone it first.
pub fn quicksort(a: &mut [i32]) {
    // `len() - 1` is the index of the last element, so an empty slice has to be handled
    // before the subtraction -- otherwise it wraps around and panics.
    if a.len() < 2 {
        return;
    }
    quicksort_range(a, 0, a.len() - 1);
}
// endregion core
