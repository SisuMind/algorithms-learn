#ifndef ALGODS_ALGO_QUICKSORT_H
#define ALGODS_ALGO_QUICKSORT_H

/* Header guard: it stops the same header being #included twice, which would define everything twice. */
#include <stddef.h>

/*
 * Quicksort, in place, over a plain array of int.
 *
 * C has no classes and no generics, so an "algorithm module" here is just a pair of
 * functions that take a raw pointer plus explicit bounds. Nothing is allocated and
 * nothing can fail, so -- unlike the data structure modules -- there is no init/free
 * pair and no bool return value: both functions always succeed.
 *
 * The caller owns the array. Both functions only shuffle the elements inside it.
 */

/*
 * Partition a[lo..hi] around the pivot a[hi] and return the pivot's final index p.
 *
 * Afterwards every element in a[lo..p-1] is <= the pivot, a[p] is the pivot itself and
 * already in its final sorted position, and every element in a[p+1..hi] is > the pivot.
 *
 * Precondition: lo <= hi and hi is a valid index. On a range with one element the
 * function swaps nothing and returns lo.
 */
size_t quicksort_partition(int *a, size_t lo, size_t hi);

/*
 * Sort a[0..n-1] ascending, in place. Average O(n log n), worst case O(n^2).
 * n == 0 and n == 1 are accepted and do nothing.
 */
void quicksort(int *a, size_t n);

#endif /* ALGODS_ALGO_QUICKSORT_H */
