#include "algods/algo/quicksort.h"

/*
 * Quicksort with the Lomuto partition scheme: the pivot is always the LAST element of
 * the range being sorted.
 *
 * The whole algorithm is the partition step. It walks the range once with two indices:
 *
 *   i  the boundary -- everything before i has already been confirmed to be <= the pivot
 *   j  the scan index -- it looks at each element of the range exactly once
 *
 * Nothing is allocated, so there is nothing to free and nothing that can fail.
 */

// region core
size_t quicksort_partition(int *a, size_t lo, size_t hi) {
    /* The pivot is the last element. The scan below deliberately stops at hi - 1 so it
       never compares the pivot with itself. */
    int pivot = a[hi];

    /* i starts at lo: at the beginning nothing has been examined, so the stretch of
       "confirmed <= pivot" elements is empty, and an empty stretch starts at lo. */
    size_t i = lo;

    for (size_t j = lo; j < hi; j++) {
        if (a[j] <= pivot) {
            /* Move this small element to the end of the "<= pivot" stretch. When i == j
               this exchanges an element with itself, which is a harmless no-op -- and
               keeping it means no `if (i != j)` branch, which is why this scheme is so
               short. A temporary is needed because C has no tuple assignment. */
            int tmp = a[i];
            a[i] = a[j];
            a[j] = tmp;
            /* Only now has the stretch actually grown, so the boundary moves right. */
            i++;
        }
    }

    /* Drop the pivot into the gap at i. Just before this swap a[lo..i-1] holds the
       "<= pivot" elements, a[i..hi-1] the "> pivot" ones, and a[hi] still holds the
       pivot; swapping a[i] with a[hi] puts the pivot exactly between the two stretches.
       Leaving this swap out is the most common bug in a hand-written quicksort: the
       partition looks plausible, but the pivot never reaches its final position. */
    int tmp = a[i];
    a[i] = a[hi];
    a[hi] = tmp;

    return i;
}

/* Sort a[lo..hi] in place. quicksort() below only supplies the initial bounds. */
static void quicksort_range(int *a, size_t lo, size_t hi) {
    /* A stretch with fewer than two elements is already sorted. This guard is also what
       stops the recursion -- without it the calls would walk off the ends of the array. */
    if (lo >= hi) {
        return;
    }

    size_t p = quicksort_partition(a, lo, hi);

    /* The pivot at p is already final, so it is excluded from both sides: the calls are
       [lo, p-1] and [p+1, hi]. Including p would recurse on a one-element stretch forever.
       The two `if`s are not optional: lo and hi are size_t, so when p == lo the
       expression p - 1 wraps around to SIZE_MAX and the recursive call would index far
       outside the array. */
    if (p > lo) {
        quicksort_range(a, lo, p - 1);
    }
    if (p < hi) {
        quicksort_range(a, p + 1, hi);
    }
}

void quicksort(int *a, size_t n) {
    /* Fewer than two elements cannot be out of order, and n - 1 would wrap around to
       SIZE_MAX for an empty array -- so this early return has to come first. */
    if (n < 2) {
        return;
    }
    quicksort_range(a, 0, n - 1);
}
// endregion core
