#ifndef ALGODS_ALGO_SEARCHING_H
#define ALGODS_ALGO_SEARCHING_H

/* Header guard: it stops the same header being #included twice, which would define
   everything twice. */

#include <stddef.h> /* size_t lives here */

/*
 * Searching in C. There are no classes and no generics, so each function is a plain
 * function taking "a pointer to the first element + how many elements there are".
 *
 * C arrays do not carry their own length, which is why every signature has both
 * (const int *a, size_t n). The const on a promises the function will not modify the
 * data; the compiler enforces it.
 *
 * All three return the index of the target, or -1 when it is not there. The index type
 * is long rather than int so that -1 (the "not found" sentinel) and the indices of very
 * large arrays both fit without any wrap-around.
 */

/*
 * Linear search: compare every element in turn. O(n) time, O(1) space, no ordering
 * assumption - this is the only one of the three that is safe on unsorted data.
 */
long linear_search(const int *a, size_t n, int target);

/*
 * Iterative binary search. O(log n) time, O(1) space.
 *
 * Precondition: a is sorted in ascending order. On unsorted data this returns a wrong
 * answer rather than signalling anything, so keeping the input sorted is the caller's job.
 */
long binary_search(const int *a, size_t n, int target);

/*
 * Recursive binary search: same answers and same precondition. O(log n) time but
 * O(log n) extra stack space, because every level of recursion keeps a frame alive.
 */
long binary_search_recursive(const int *a, size_t n, int target);

#endif /* ALGODS_ALGO_SEARCHING_H */
