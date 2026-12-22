//! Sorting: three classic comparison sorts, side by side.
//!
//! All three take a mutable slice and leave it in ascending order, so from the caller's
//! point of view they are interchangeable. What differs is how much work they do, how much
//! extra memory they need, and whether equal elements keep the order they arrived in.
//!
//! That last property is called **stability**. A sort is stable when two elements that
//! compare equal come out in the same relative order they went in. Insertion sort and
//! merge sort are stable; selection sort is not. Stability only becomes visible when the
//! elements carry more than their sort key (a person with a name and an age, a file with a
//! size and a date), which is why the tests below sort a small struct rather than bare
//! numbers.
//!
//! `merge_sort` is the odd one out: it needs O(n) of scratch memory on top of the slice,
//! so it is not an in-place algorithm. The other two shuffle elements inside the slice
//! itself and need only a couple of extra variables.
//!
//! The three are generic over any type that can be compared (`T: Ord`), which is what
//! lets the tests feed them numbers and labelled records alike. `merge_sort` additionally
//! needs `T: Clone`, because it copies elements into its scratch buffer.

// region core
/// Insertion sort: grow a sorted prefix one element at a time.
///
/// Imagine sorting a hand of playing cards. You hold the sorted cards on the left and pick
/// the next card off the pile, then slide it leftwards past every card that is bigger
/// until it lands in the right spot. That is exactly what this loop does.
///
/// * Stable: an element only moves past another when it is **strictly** smaller, so two
///   equal elements never overtake each other.
/// * Time: O(n^2) in the worst case, but O(n) on already-sorted or nearly-sorted input,
///   because the inner `while` then fails on its first comparison every time. That
///   adaptivity is the reason insertion sort is still used as the finishing pass inside
///   faster sorts.
/// * Space: O(1), everything happens inside the slice.
pub fn insertion_sort<T: Ord>(a: &mut [T]) {
    /*
     * Start at 1, not 0: a prefix of one element is already sorted, so there is nothing to
     * insert into it. Starting at 0 would make the inner loop read `a[j - 1]` with `j == 0`;
     * `usize` cannot hold -1, so that subtraction would wrap around to a huge number and
     * panic on the very first iteration.
     */
    for i in 1..a.len() {
        /*
         * `j` is the position of the element we are currently sliding leftwards. We do not
         * copy it into a temporary variable: `swap` exchanges the two neighbours instead,
         * which carries the element along with the hole and means the function works for
         * any `T: Ord` without also demanding `Clone`.
         */
        let mut j = i;
        /*
         * The loop stops on `j == 0` for the same wrap-around reason as above, and on
         * `a[j - 1] <= a[j]` because that means the element has reached its place. The
         * comparison is strict (`>`), never `>=`: with `>=` two equal elements would swap
         * and the sort would silently stop being stable.
         */
        while j > 0 && a[j - 1] > a[j] {
            a.swap(j - 1, j);
            j -= 1;
        }
    }
}

/// Selection sort: repeatedly pick the smallest remaining element and put it in place.
///
/// The slice is split into "already sorted" on the left and "not looked at yet" on the
/// right. Each pass scans the whole unsorted part to find its minimum, then swaps that
/// minimum to the front of the unsorted part.
///
/// * **Not stable**: the swap moves an element across an arbitrary distance, so it can
///   jump over an equal element and reverse their order.
/// * Time: always O(n^2). The scan does not care what the data looks like -- sorted,
///   reversed or random all cost the same, because the inner loop always runs to the end.
/// * Space: O(1).
///
/// Fewer writes than insertion sort, though: at most one swap per pass.
pub fn selection_sort<T: Ord>(a: &mut [T]) {
    for i in 0..a.len() {
        /*
         * Assume the first unsorted element is the smallest, then try to prove ourselves
         * wrong. `smallest` is an index, not a value, because we need to know *where* the
         * minimum is in order to swap it.
         */
        let mut smallest = i;
        /*
         * `i + 1` rather than `i`: comparing `a[i]` with itself can never lower the
         * minimum, so it would only waste a comparison.
         */
        for j in (i + 1)..a.len() {
            /*
             * Strict `<` keeps the scan honest about ties: the first of two equal minima
             * wins. That is not enough to make the sort stable, though -- the swap below
             * is what breaks stability, not the comparison.
             */
            if a[j] < a[smallest] {
                smallest = j;
            }
        }
        /*
         * The `if` is not an optimisation for correctness, it just avoids a pointless
         * self-swap. What matters is what happens when `smallest != i`: element `i` is
         * carried to position `smallest`, so anything that sat between the two gets
         * shoved one place to the left. If one of those elements compares equal to the
         * one being carried, their relative order flips -- the classic way a
         * "looks obviously fine" selection sort turns out to be unstable.
         */
        if smallest != i {
            a.swap(i, smallest);
        }
    }
}

/// Merge sort: split the slice in half, sort both halves, then merge them back together.
///
/// This is divide and conquer. A one-element slice is trivially sorted; anything longer is
/// cut in the middle, each half is sorted by the same call, and the two sorted halves are
/// then interleaved in one linear pass.
///
/// * Stable: during the merge the left half wins ties (`<=`), so equal elements coming
///   from the left half stay in front of equal ones from the right.
/// * Time: always O(n log n). There are log2(n) levels of splitting and each level does
///   O(n) of merging, whatever the input looks like. That guarantee is the main reason to
///   prefer it over quicksort, which can degrade to O(n^2).
/// * Space: **O(n)**, not O(1). The merge needs a second buffer of the same size, which
///   is why this is the one sort here that is not in place.
pub fn merge_sort<T: Ord + Clone>(a: &mut [T]) {
    /*
     * Fewer than two elements cannot be out of order, so there is nothing to do. This also
     * covers the empty slice, whose halves would be nonsense to compute.
     */
    if a.len() < 2 {
        return;
    }
    /*
     * The scratch buffer is allocated once here and handed down to every recursive call,
     * rather than being allocated per call. Allocating per call would make the extra
     * memory O(n log n) instead of O(n) -- the usual first mistake when writing merge
     * sort. `to_vec` clones the slice, which is why `T` has to be `Clone`.
     */
    let mut scratch = a.to_vec();
    merge_sort_range(a, &mut scratch, 0, a.len());
}

/// Sort the half-open range `a[lo..hi]`, using `scratch` as the merge buffer.
fn merge_sort_range<T: Ord + Clone>(a: &mut [T], scratch: &mut [T], lo: usize, hi: usize) {
    /*
     * Base case: a range of zero or one elements is already sorted. Without it the
     * recursion would split forever and blow the stack.
     */
    if hi - lo < 2 {
        return;
    }
    /*
     * lo + (hi - lo) / 2 rather than (lo + hi) / 2: with fixed-width integers the sum can
     * overflow, and in a release build that overflow wraps silently and the two halves
     * stop covering the range.
     */
    let mid = lo + (hi - lo) / 2;
    merge_sort_range(a, scratch, lo, mid);
    merge_sort_range(a, scratch, mid, hi);
    merge_halves(a, scratch, lo, mid, hi);
}

/// Merge the sorted halves `a[lo..mid]` and `a[mid..hi]` into `a[lo..hi]`.
fn merge_halves<T: Ord + Clone>(a: &mut [T], scratch: &mut [T], lo: usize, mid: usize, hi: usize) {
    /*
     * Copy the range into the scratch buffer first, then merge *from* scratch back *into*
     * `a`. Merging two halves in place without a buffer is possible but needs a lot of
     * shifting, and it is the classic source of off-by-one bugs -- with a buffer the two
     * readers and the one writer never interfere.
     */
    scratch[lo..hi].clone_from_slice(&a[lo..hi]);

    /* Two readers into the scratch buffer and one writer into `a`. */
    let mut left = lo;
    let mut right = mid;
    let mut out = lo;

    /*
     * While both halves still have elements, take the smaller of the two heads. The
     * comparison is `<=`, not `<`, and that single character is what makes merge sort
     * stable: on a tie we consume the left element first, so two equal elements keep the
     * order they had in the input.
     */
    while left < mid && right < hi {
        if scratch[left] <= scratch[right] {
            a[out] = scratch[left].clone();
            left += 1;
        } else {
            a[out] = scratch[right].clone();
            right += 1;
        }
        out += 1;
    }

    /*
     * At most one half still has leftovers. They are already in sorted order and are
     * larger than everything already written, so they can simply be copied over. Two
     * separate loops rather than a clever `if`: at most one of them ever runs, and the
     * code reads exactly like the invariant it maintains.
     */
    while left < mid {
        a[out] = scratch[left].clone();
        left += 1;
        out += 1;
    }
    while right < hi {
        a[out] = scratch[right].clone();
        right += 1;
        out += 1;
    }
}
// endregion core
