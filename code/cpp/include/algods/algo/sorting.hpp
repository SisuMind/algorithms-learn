#pragma once
/* #pragma once is the modern spelling; it does the same job as an include-guard
   macro: it guarantees this file is compiled only once. */

#include <cstddef>
#include <functional>
#include <utility>
#include <vector>

namespace algods {

// region core
/*
 * Sorting: three comparison sorts over a std::vector<int>.
 *
 * All three take the vector by reference and reorder it in place, so nothing is
 * returned - the caller inspects the very vector it passed in.
 *
 * Each sort comes in two shapes:
 *
 *   insertion_sort(a) / selection_sort(a) / merge_sort(a)
 *       the plain int versions, which is what nearly every caller wants
 *   insertion_sort_by(a, less) / selection_sort_by(a, less) / merge_sort_by(a, less)
 *       the same algorithm with the element type and the comparison supplied by the
 *       caller. The comparison is a "strictly less" predicate, exactly like
 *       std::less, and it is what makes a *stability* test possible: plain ints that
 *       compare equal are indistinguishable, so to see whether equal elements keep
 *       their original order we have to sort something that remembers where it came
 *       from, such as a vector of (key, original_index) pairs.
 *
 * The non-template functions are marked inline because this is a header-only
 * library: the header may be included by many translation units, and without inline
 * the linker would complain about the same function being defined more than once.
 * The templates do not need inline - a template is only instantiated where it is
 * used, so the linker never sees two definitions of the same instantiation.
 */

/*
 * Insertion sort: build the sorted output one element at a time, exactly like a
 * player ordering a hand of cards. The left part a[0..i-1] is always sorted; we
 * lift a[i] out, slide everything larger in the sorted part one slot to the right,
 * and drop the lifted element into the gap.
 *
 * In place: O(1) extra space. Stable: the inner loop uses a strict "less", so an
 * element never moves past an equal one. Time is O(n^2) in the worst case but only
 * O(n) when the input is already sorted or nearly sorted, because the inner loop
 * then exits immediately on almost every element - this is why real code still uses
 * it for tiny or almost-ordered inputs.
 */
template <typename T, typename Less>
void insertion_sort_by(std::vector<T> &a, Less less) {
    /* Start at 1, not 0: a single element is a sorted run all by itself, so there is
       nothing to do for index 0. On an empty vector this loop simply never runs. */
    for (std::size_t i = 1; i < a.size(); ++i) {
        /* Take a copy of the element being placed. Writing straight into a[i] first
           would lose it, because the shifting loop below overwrites a[i] with a[i-1]. */
        T key = a[i];
        std::size_t j = i;
        /* Slide the larger elements right. The `j > 0` half of the condition is what
           stops the walk at the front of the vector; without it a[j - 1] would be
           a[size_t(-1)], i.e. a wild read far outside the vector. */
        while (j > 0 && less(key, a[j - 1])) {
            a[j] = a[j - 1];
            --j;
        }
        /* j is now the first slot that is not larger than key, so key belongs there. */
        a[j] = key;
    }
}

/*
 * Selection sort: repeatedly find the smallest remaining element and swap it to the
 * front of the unsorted part.
 *
 * In place: O(1) extra space. NOT stable: one swap can jump an element over equal
 * ones. Time is O(n^2) *always* - the inner loop scans the whole remaining range
 * looking for the minimum no matter what the input looks like, so an already sorted
 * vector costs exactly as much as a reversed one. Its one advantage is that it does
 * at most n-1 swaps, which matters when a swap is expensive.
 */
template <typename T, typename Less>
void selection_sort_by(std::vector<T> &a, Less less) {
    /* `i + 1 < a.size()` rather than `i < a.size()`: once only one element is left
       there is nothing left to compare it with, and skipping that round also avoids
       a pointless self-swap. Using i + 1 instead of subtracting keeps the bound
       unsigned-safe. */
    for (std::size_t i = 0; i + 1 < a.size(); ++i) {
        /* Assume the first unsorted element is the smallest, then let the scan below
           disprove it. Starting the scan at i + 1 means we never compare a[i] with
           itself. */
        std::size_t best = i;
        for (std::size_t j = i + 1; j < a.size(); ++j) {
            /* Strictly less, not less-or-equal: taking the *first* minimum is what
               keeps selection sort from doing even more needless swapping. It does
               not make the sort stable though - the swap below still jumps a[i] over
               everything between i and best. */
            if (less(a[j], a[best])) {
                best = j;
            }
        }
        /* The `best != i` guard is not just an optimisation: swapping an element with
           itself is harmless for ints, but for types that own resources a self-swap
           used to be a classic source of bugs, and the guard makes the intent
           explicit either way. */
        if (best != i) {
            std::swap(a[i], a[best]);
        }
    }
}

namespace detail {
/*
 * The recursive worker behind merge_sort_by. It sorts the half-open range
 * [lo, hi) of `a`, using `scratch` as its temporary buffer.
 *
 * Half-open is deliberate: with a[lo..hi-1] the midpoint is just (lo + hi) / 2 and
 * the two sub-ranges are [lo, mid) and [mid, hi) with no +1 / -1 anywhere, which
 * removes the off-by-one that makes hand-written merge sorts read wrongly.
 *
 * `scratch` is the same size as `a` and is allocated once by the caller, so the
 * recursion itself allocates nothing.
 */
template <typename T, typename Less>
void merge_sort_range(std::vector<T> &a, std::vector<T> &scratch, std::size_t lo,
                      std::size_t hi, Less less) {
    /* A range with fewer than two elements cannot be out of order. This is also the
       recursion's stopping condition; without it the calls would split forever and
       walk off both ends of the vector. Written as hi - lo so it never underflows. */
    if (hi - lo < 2) {
        return;
    }

    /* lo + (hi - lo) / 2 instead of (lo + hi) / 2: the second form overflows for
       very large indices, the first never leaves the lo..hi range. */
    const std::size_t mid = lo + (hi - lo) / 2;

    /* Sort the two halves first. Recursion depth is O(log n), which is why the
       extra memory of this sort is O(n) for the scratch buffer plus O(log n) stack. */
    merge_sort_range(a, scratch, lo, mid, less);
    merge_sort_range(a, scratch, mid, hi, less);

    /* Merge the two sorted halves into scratch. i walks the left half, j the right,
       k the write position. */
    std::size_t i = lo;
    std::size_t j = mid;
    std::size_t k = lo;
    while (i < mid && j < hi) {
        /* Take from the right half only when it is *strictly* smaller. Using
           "less or equal" here would take the right-hand element first when the two
           are equal, which reverses equal elements and silently destroys stability -
           this single comparison is the whole difference between a stable and an
           unstable merge sort. */
        if (less(a[j], a[i])) {
            scratch[k++] = a[j++];
        } else {
            scratch[k++] = a[i++];
        }
    }
    /* Exactly one of these two loops runs: the loop above stops as soon as one half
       is exhausted, and the rest of the other half is already in order. */
    while (i < mid) {
        scratch[k++] = a[i++];
    }
    while (j < hi) {
        scratch[k++] = a[j++];
    }

    /* Copy the merged run back. Merging straight into `a` does not work: writing
       a[k] while i and j are still reading the same range overwrites elements that
       have not been merged yet. */
    for (std::size_t t = lo; t < hi; ++t) {
        a[t] = scratch[t];
    }
}
} // namespace detail

/*
 * Merge sort: split the range in half, sort each half, merge the two sorted halves
 * back together.
 *
 * NOT in place: it needs O(n) scratch space, so a vector of ints is copied into a
 * buffer of the same size. Stable, and always O(n log n) - the split is perfectly
 * even regardless of the input, so there is no bad case like quicksort's. The price
 * is the extra memory and the copying.
 *
 * `scratch` is created with the element type's default constructor, so T has to be
 * default-constructible.
 */
template <typename T, typename Less>
void merge_sort_by(std::vector<T> &a, Less less) {
    /* Fewer than two elements are already sorted. This early return also keeps the
       scratch allocation below from being wasted on a trivial input. */
    if (a.size() < 2) {
        return;
    }
    /* One buffer for the whole sort, reused by every merge. Allocating inside the
       recursion instead would make the extra memory O(n log n) rather than O(n). */
    std::vector<T> scratch(a.size());
    detail::merge_sort_range(a, scratch, 0, a.size(), less);
}

/* The plain int versions. std::less<int> is the ascending order on ints. */
inline void insertion_sort(std::vector<int> &a) {
    insertion_sort_by(a, std::less<int>{});
}

inline void selection_sort(std::vector<int> &a) {
    selection_sort_by(a, std::less<int>{});
}

inline void merge_sort(std::vector<int> &a) {
    merge_sort_by(a, std::less<int>{});
}
// endregion core

} // namespace algods
