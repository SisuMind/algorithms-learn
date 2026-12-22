#pragma once
/* #pragma once is the modern spelling; it does the same job as an include-guard
   macro: it guarantees this file is compiled only once. */

#include <cstddef>
#include <utility>
#include <vector>

namespace algods {

// region core
/*
 * Quicksort, in place, over a std::vector<int>.
 *
 * The whole algorithm is the partition step. It walks a range once with two indices:
 *
 *   i  the boundary -- everything before i has already been confirmed to be <= the pivot
 *   j  the scan index -- it looks at each element of the range exactly once
 *
 * The pivot is always the LAST element of the range (the Lomuto scheme).
 * Nothing is allocated, so nothing can throw and there is no destructor to worry about.
 */

/*
 * Partition a[lo..hi] around the pivot a[hi] and return the pivot's final index p.
 *
 * Afterwards every element in a[lo..p-1] is <= the pivot, a[p] is the pivot itself and
 * already in its final sorted position, and every element in a[p+1..hi] is > the pivot.
 *
 * Precondition: lo <= hi and hi is a valid index. On a range with one element the
 * function swaps nothing and returns lo.
 *
 * Note the deliberately qualified call in quicksort_range below: an unqualified
 * `partition(a, lo, hi)` would also find std::partition through argument-dependent
 * lookup (the first argument is a std::vector), and the two overloads are ambiguous.
 *
 * `inline` is required because this is a header-only library: without it every
 * translation unit that includes this file would emit its own copy of the function and
 * the linker would complain about duplicate definitions.
 */
inline std::size_t partition(std::vector<int> &a, std::size_t lo, std::size_t hi) {
    /* The pivot is the last element. The scan below deliberately stops at hi - 1 so it
       never compares the pivot with itself. */
    int pivot = a[hi];

    /* i starts at lo: at the beginning nothing has been examined, so the stretch of
       "confirmed <= pivot" elements is empty, and an empty stretch starts at lo. */
    std::size_t i = lo;

    for (std::size_t j = lo; j < hi; ++j) {
        if (a[j] <= pivot) {
            /* Move this small element to the end of the "<= pivot" stretch. When i == j
               this exchanges an element with itself, which is a harmless no-op -- and
               keeping it means no `if (i != j)` branch, which is why this scheme is so
               short. std::swap is a template, so it swaps ints without any type punning. */
            std::swap(a[i], a[j]);
            /* Only now has the stretch actually grown, so the boundary moves right. */
            ++i;
        }
    }

    /* Drop the pivot into the gap at i. Just before this swap a[lo..i-1] holds the
       "<= pivot" elements, a[i..hi-1] the "> pivot" ones, and a[hi] still holds the
       pivot; swapping a[i] with a[hi] puts the pivot exactly between the two stretches.
       Leaving this swap out is the most common bug in a hand-written quicksort. */
    std::swap(a[i], a[hi]);

    return i;
}

/* Sort a[lo..hi] in place. quicksort() below only supplies the initial bounds. */
inline void quicksort_range(std::vector<int> &a, std::size_t lo, std::size_t hi) {
    /* A stretch with fewer than two elements is already sorted. This guard is also what
       stops the recursion -- without it the calls would walk off the ends of the vector. */
    if (lo >= hi) {
        return;
    }

    /* Qualified on purpose -- see the note next to partition above. */
    const std::size_t p = algods::partition(a, lo, hi);

    /* The pivot at p is already final, so it is excluded from both sides: the calls are
       [lo, p-1] and [p+1, hi]. Including p would recurse on a one-element stretch forever.
       The two `if`s are not optional: lo and hi are std::size_t, so when p == lo the
       expression p - 1 wraps around to SIZE_MAX and the recursive call would index far
       outside the vector. */
    if (p > lo) {
        quicksort_range(a, lo, p - 1);
    }
    if (p < hi) {
        quicksort_range(a, p + 1, hi);
    }
}

/* Sort the whole vector ascending, in place. Average O(n log n), worst case O(n^2). */
inline void quicksort(std::vector<int> &a) {
    /* Fewer than two elements cannot be out of order, and size() - 1 would wrap around
       to SIZE_MAX for an empty vector -- so this early return has to come first. */
    if (a.size() < 2) {
        return;
    }
    quicksort_range(a, 0, a.size() - 1);
}
// endregion core

} // namespace algods
