//! Searching: three ways to find a value in a slice.
//!
//! All three return `Option<usize>` — `Some(index)` when the target is there, `None`
//! when it is not. Rust has no null and no "-1 means missing" convention: "there may be
//! no value" is written into the return type, and the compiler forces every caller to
//! deal with it.
//!
//! The one thing to remember about binary search: its precondition is that the input is
//! sorted. On unsorted data it does not panic — it silently returns a wrong answer.

// region core
/// Linear search: compare every element in turn.
///
/// Time O(n), space O(1). No ordering is assumed, so this is the only one of the three
/// that is safe on arbitrary data.
pub fn linear_search(a: &[i32], target: i32) -> Option<usize> {
    /*
     * `iter().position(...)` walks the slice from the front and returns the index of the
     * first element matching the closure. `|&value|` destructures the `&i32` the iterator
     * hands us, so we compare values instead of references. `None` is returned when the
     * whole slice has been scanned without a hit — that is the "not found" answer.
     */
    a.iter().position(|&value| value == target)
}

/// Iterative binary search.
///
/// Precondition: `a` is sorted in ascending order. On unsorted data this returns a wrong
/// answer rather than panicking, so keeping the input sorted is the caller's job.
///
/// Time O(log n), space O(1) — no recursion, so the stack cannot grow.
pub fn binary_search(a: &[i32], target: i32) -> Option<usize> {
    let mut lo = 0usize;
    /*
     * The candidate range is half-open, `a[lo..hi]`: `lo` is included, `hi` is not.
     *
     * Why half-open rather than the closed `a[lo..=hi]` used by the other languages?
     * Because `usize` is unsigned and cannot be -1, so "hi = len - 1" on an empty slice
     * would wrap around to a huge number and the loop would run off the end. With a
     * half-open range an empty slice simply gives lo == hi == 0 and the loop never runs.
     */
    let mut hi = a.len();
    /* Loop invariant: if the target is in the slice at all, it is inside a[lo..hi]. Each
    iteration shrinks that range; the loop stops once it is empty, i.e. lo >= hi. */
    while lo < hi {
        /*
         * lo + (hi - lo) / 2, NOT (lo + hi) / 2.
         *
         * With fixed-width integers lo + hi overflows when both are large. That is not
         * hypothetical: this exact bug sat in production binary searches for years. In
         * Rust a debug build would panic on the overflow, but a release build wraps
         * silently — and then `a[mid]` reads outside the slice. Subtracting first keeps
         * every intermediate value inside lo..hi, so it cannot overflow.
         */
        let mid = lo + (hi - lo) / 2;
        let value = a[mid];
        if value == target {
            return Some(mid);
        }
        if value < target {
            /* Everything at or before mid is too small, so the answer can only be to the
            right. mid + 1, not mid: we already compared a[mid], and leaving it in the
            range is the classic off-by-one that makes the loop spin forever. */
            lo = mid + 1;
        } else {
            /* Same reasoning on the other side. */
            hi = mid;
        }
    }
    /* The candidate range became empty without a hit. */
    None
}

/// Recursive binary search: same answers and same precondition as [`binary_search`].
///
/// Time O(log n). Space O(log n): every call keeps a stack frame alive, and the
/// recursion is about log2(n) levels deep, so the stack grows with the input.
pub fn binary_search_recursive(a: &[i32], target: i32) -> Option<usize> {
    /* The public entry point only fixes the starting bounds. */
    binary_search_range(a, 0, a.len(), target)
}

/// The recursive worker over the half-open range `a[lo..hi]`.
fn binary_search_range(a: &[i32], lo: usize, hi: usize, target: i32) -> Option<usize> {
    /* Base case: the candidate range is empty, so the target is not in the slice.
    Without this the recursion would never stop. */
    if lo >= hi {
        return None;
    }
    /* Same overflow-safe midpoint as the iterative version. */
    let mid = lo + (hi - lo) / 2;
    let value = a[mid];
    if value == target {
        return Some(mid);
    }
    if value < target {
        /* Recurse into the right half only. Each level keeps a stack frame alive, which
        is the O(log n) extra space the iterative version does not need. */
        return binary_search_range(a, mid + 1, hi, target);
    }
    binary_search_range(a, lo, mid, target)
}
// endregion core
