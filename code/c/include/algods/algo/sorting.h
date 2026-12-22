#ifndef ALGODS_ALGO_SORTING_H
#define ALGODS_ALGO_SORTING_H

/* Header guard: it stops the same header being #included twice, which would define
   everything twice. */

#include <stdbool.h> /* the bool type */
#include <stddef.h>  /* size_t lives here */

/*
 * Three comparison sorts over a plain array of int, all producing ascending order.
 *
 * C has no classes and no generics, so an "algorithm module" here is just a set of
 * functions taking a raw pointer plus an explicit length: (int *a, size_t n). A C array
 * does not carry its own length, which is why every signature has both arguments.
 *
 * The caller owns the array. insertion_sort and selection_sort only shuffle the elements
 * inside it, so they cannot fail and return nothing.
 *
 * merge_sort is the exception: it needs a scratch buffer of n ints, which only exists on
 * the heap. C has no exceptions, so the only way to report "memory ran out" is a return
 * value -- that is why merge_sort returns bool. On failure it returns false and leaves
 * the array exactly as it was, never half-sorted.
 */

/*
 * Insertion sort: in place, stable, O(n^2) worst case but O(n) when the input is already
 * sorted or nearly so -- the inner loop finds nothing to shift and stops immediately.
 *
 * Stable means two elements that compare equal keep the order they arrived in. That
 * matters as soon as the values carry more than one field (a key plus a name, a key plus
 * a timestamp); for plain ints it is invisible.
 *
 * n == 0 and n == 1 are accepted and do nothing.
 */
void insertion_sort(int *a, size_t n);

/*
 * Selection sort: in place, NOT stable, always O(n^2) -- the number of comparisons does
 * not depend on how sorted the input already is, which is both its strength (predictable
 * cost) and its weakness (no fast path).
 *
 * It is not stable because it swaps the smallest remaining element across the whole
 * unsorted stretch, which can carry it over elements that compare equal to it.
 *
 * n == 0 and n == 1 are accepted and do nothing.
 */
void selection_sort(int *a, size_t n);

/*
 * Merge sort: NOT in place, stable, always O(n log n) whatever the input looks like.
 * It allocates one scratch buffer of n ints internally and frees it before returning.
 *
 * Returns true on success. Returns false only when the scratch buffer cannot be
 * allocated, and in that case the array is left untouched.
 *
 * n == 0 and n == 1 are accepted and return true without allocating anything.
 */
bool merge_sort(int *a, size_t n);

#endif /* ALGODS_ALGO_SORTING_H */
