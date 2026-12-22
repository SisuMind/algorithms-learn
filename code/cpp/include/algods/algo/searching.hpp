#pragma once
/* #pragma once is the modern spelling; it does the same job as an include-guard
   macro: it guarantees this file is compiled only once. */

#include <cstddef>
#include <vector>

namespace algods {

// region core
/*
 * Searching: three ways to find a value in a vector of ints.
 *
 * All three return the index of the target, or -1 when it is not there. -1 is a safe
 * sentinel because it can never be a real index.
 *
 * The functions are marked inline because this is a header-only library: the header may
 * be included by many translation units, and without inline the linker would complain
 * about the same function being defined more than once.
 */

/*
 * Linear search: compare every element in turn. O(n) time, O(1) space, and no ordering
 * assumption - this is the only one of the three that is safe on unsorted data.
 */
inline int linear_search(const std::vector<int> &a, int target) {
    /* std::size_t is the unsigned type used for sizes and indices; comparing the loop
       variable against a.size() without it would trigger a signed/unsigned warning. */
    for (std::size_t i = 0; i < a.size(); i++) {
        if (a[i] == target) {
            /* static_cast<int> converts the unsigned index into the signed return type.
               Returning on the first hit is fine: nothing to the right can change it. */
            return static_cast<int>(i);
        }
    }
    /* Ran off the end without a hit. */
    return -1;
}

/*
 * Iterative binary search. O(log n) time, O(1) space.
 *
 * Precondition: a is sorted in ascending order. On unsorted data this returns a wrong
 * answer instead of throwing, so keeping the input sorted is the caller's job.
 */
inline int binary_search(const std::vector<int> &a, int target) {
    int lo = 0;
    /* hi is inclusive, so it starts at the last index. On an empty vector this is -1 and
       the loop below simply never runs - no separate empty check is needed. */
    int hi = static_cast<int>(a.size()) - 1;
    /* Loop invariant: if the target is in the vector at all, it is inside a[lo..hi]. Each
       iteration shrinks that range; the loop stops once it is empty, i.e. once lo > hi. */
    while (lo <= hi) {
        /*
         * lo + (hi - lo) / 2, NOT (lo + hi) / 2.
         *
         * With fixed-width integers lo + hi overflows when both are large. That is not
         * hypothetical: this exact bug sat in production binary searches for years, and
         * the symptom is a negative mid that indexes outside the array. Subtracting first
         * keeps every intermediate value inside lo..hi, so it cannot overflow.
         */
        int mid = lo + (hi - lo) / 2;
        int value = a[static_cast<std::size_t>(mid)];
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

namespace detail {
/*
 * The recursive worker. It lives in a nested namespace so it cannot be mistaken for part
 * of the public interface, and it is inline for the same header-only reason as above.
 */
inline int binary_search_range(const std::vector<int> &a, int target, int lo, int hi) {
    /* Base case: the candidate range is empty, so the target is not in the vector.
       Without this the recursion would never stop. */
    if (lo > hi) {
        return -1;
    }
    /* Same overflow-safe midpoint as the iterative version. */
    int mid = lo + (hi - lo) / 2;
    int value = a[static_cast<std::size_t>(mid)];
    if (value == target) {
        return mid;
    }
    if (value < target) {
        /* Recurse into the right half only. Each level keeps a stack frame alive, which
           is the O(log n) extra space the iterative version does not need. */
        return binary_search_range(a, target, mid + 1, hi);
    }
    return binary_search_range(a, target, lo, mid - 1);
}
} // namespace detail

/*
 * Recursive binary search: same answers and same precondition as binary_search.
 * O(log n) time but O(log n) extra stack space.
 */
inline int binary_search_recursive(const std::vector<int> &a, int target) {
    /* The public entry point only fixes the starting bounds. */
    return detail::binary_search_range(a, target, 0, static_cast<int>(a.size()) - 1);
}
// endregion core

} // namespace algods
