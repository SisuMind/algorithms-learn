#include "algods/algo/searching.h"

// region core
long linear_search(const int *a, size_t n, int target) {
    /* Walk from the first element to the last. Nothing about the order of the data is
       assumed, which is why this is the only search here that is safe on unsorted input. */
    for (size_t i = 0; i < n; i++) {
        if (a[i] == target) {
            /* The cast widens the index to the return type. Returning on the first hit is
               fine: nothing further right can change the answer. */
            return (long)i;
        }
    }
    /* Ran off the end without a hit, so the target is not in the array. */
    return -1;
}

long binary_search(const int *a, size_t n, int target) {
    long lo = 0;
    /*
     * hi is inclusive, so it starts at the last index. Note the cast: n is unsigned, and
     * on an empty array n - 1 would wrap around to a huge positive value, which would make
     * the loop read far outside the array. With a signed hi an empty array simply gives
     * hi = -1 and the loop never runs.
     */
    long hi = (long)n - 1;
    /* Loop invariant: if the target is in the array at all, it is inside a[lo..hi]. Each
       iteration shrinks that range; the loop stops once it is empty, i.e. once lo > hi. */
    while (lo <= hi) {
        /*
         * lo + (hi - lo) / 2, NOT (lo + hi) / 2.
         *
         * With fixed-width integers lo + hi can overflow when both are large. That is not
         * hypothetical: this exact bug sat in production binary searches for years, and
         * the symptom is a negative mid that indexes outside the array. Subtracting first
         * keeps every intermediate value inside the range lo..hi, so it cannot overflow.
         */
        long mid = lo + (hi - lo) / 2;
        int value = a[mid];
        if (value == target) {
            return mid;
        }
        if (value < target) {
            /* Everything at or before mid is too small, so the answer can only be to the
               right. mid + 1, not mid: we already compared a[mid], and leaving it in the
               range is the classic off-by-one that makes the loop spin forever. */
            lo = mid + 1;
        } else {
            /* Same reasoning on the other side. */
            hi = mid - 1;
        }
    }
    /* The candidate range became empty without a hit. */
    return -1;
}

static long binary_search_range(const int *a, long lo, long hi, int target) {
    /* Base case: the candidate range is empty, so the target is not in the array. Without
       this the recursion would never stop. */
    if (lo > hi) {
        return -1;
    }
    /* Same overflow-safe midpoint as the iterative version. */
    long mid = lo + (hi - lo) / 2;
    int value = a[mid];
    if (value == target) {
        return mid;
    }
    if (value < target) {
        /* Recurse into the right half only. Each level keeps a stack frame alive, which is
           the O(log n) extra space the iterative version does not need. */
        return binary_search_range(a, mid + 1, hi, target);
    }
    return binary_search_range(a, lo, mid - 1, target);
}

long binary_search_recursive(const int *a, size_t n, int target) {
    /* The public entry point only fixes the starting bounds; the recursion lives in the
       static helper above. (long)n - 1 for the same empty-array reason as before. */
    return binary_search_range(a, 0, (long)n - 1, target);
}
// endregion core
