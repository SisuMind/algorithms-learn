#include "algods/algo/sorting.h"

#include <stdlib.h> /* malloc / free */

// region core
void insertion_sort(int *a, size_t n) {
    /* Start at 1: a one-element prefix is already sorted, so there is nothing to
       insert into it. On an empty array this loop never runs. */
    for (size_t i = 1; i < n; ++i) {
        int current = a[i];
        /* j walks left through the sorted prefix. The `j > 0` test must come first:
           j is size_t, so j-1 with j == 0 would wrap to a huge index. */
        size_t j = i;
        /* Strictly greater, not >=. With >= equal elements would swap past each
           other and the sort would stop being stable. */
        while (j > 0 && a[j - 1] > current) {
            /* Shift one slot right instead of swapping: each element is written
               once rather than three times. */
            a[j] = a[j - 1];
            --j;
        }
        /* j+1 is the gap the shift opened up. Writing to j is the classic
           off-by-one that leaves a hole in the sorted prefix. */
        a[j] = current;
    }
}

void selection_sort(int *a, size_t n) {
    /* Stop when one element remains: a single element is already in its final
       place, and a final pass would only swap it with itself. */
    for (size_t i = 0; i + 1 < n; ++i) {
        size_t best = i;
        for (size_t j = i + 1; j < n; ++j) {
            /* Strictly less keeps the earliest of two equal minima. That does
               not make the sort stable — the swap below is what breaks stability. */
            if (a[j] < a[best]) {
                best = j;
            }
        }
        if (best != i) {
            int tmp = a[i];
            a[i] = a[best];
            a[best] = tmp;
        }
    }
}

/* Merge the sorted halves [lo, mid) and [mid, hi) using one scratch buffer.
   Reading from scratch and writing into a keeps the two cursors independent. */
static void merge_range(int *a, int *scratch, size_t lo, size_t mid, size_t hi) {
    for (size_t k = lo; k < hi; ++k) {
        scratch[k] = a[k];
    }
    size_t i = lo;
    size_t j = mid;
    size_t out = lo;
    while (i < mid && j < hi) {
        /* Take from the RIGHT only when it is strictly smaller. On a tie the
           left element wins, which is exactly what preserves stability. */
        if (scratch[j] < scratch[i]) {
            a[out++] = scratch[j++];
        } else {
            a[out++] = scratch[i++];
        }
    }
    /* At most one half still has elements; they are already sorted. */
    while (i < mid) {
        a[out++] = scratch[i++];
    }
    while (j < hi) {
        a[out++] = scratch[j++];
    }
}

static void sort_range(int *a, int *scratch, size_t lo, size_t hi) {
    if (hi - lo < 2) {
        return;
    }
    /* lo + (hi-lo)/2 rather than (lo+hi)/2: the latter can overflow. */
    size_t mid = lo + (hi - lo) / 2;
    sort_range(a, scratch, lo, mid);
    sort_range(a, scratch, mid, hi);
    merge_range(a, scratch, lo, mid, hi);
}

bool merge_sort(int *a, size_t n) {
    if (n < 2) {
        return true; /* nothing to sort, and no allocation needed */
    }
    /* One buffer for the whole sort. Allocating per recursive call would turn
       O(n) extra memory into O(n log n) allocations. */
    int *scratch = malloc(n * sizeof(int));
    if (scratch == NULL) {
        return false; /* array untouched — C has no exceptions, so bool carries the failure */
    }
    sort_range(a, scratch, 0, n);
    free(scratch);
    return true;
}
// endregion core
