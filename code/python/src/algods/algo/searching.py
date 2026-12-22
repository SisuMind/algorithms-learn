"""Searching: three ways to find a value in a sequence.

"Searching" means: given a collection of values, find the position of one particular value.
The answer is an index. When the value is not there at all, we report "not found" as -1,
because -1 can never be a real index and is therefore safe to test for.

Three functions live here:

* linear_search           - looks at every element in turn. O(n) time, O(1) space.
                            Makes no assumption about the order of the data, so it is
                            always safe to call.
* binary_search           - iterative. Halves the candidate range on every comparison.
                            O(log n) time, O(1) space. Requires the input to be sorted
                            ascending.
* binary_search_recursive - the same answers, written recursively. O(log n) time but
                            O(log n) extra stack space.

The one thing to remember about binary search: its precondition is that the input is
sorted. On unsorted data it does not raise an error - it silently returns a wrong answer.
"""

# Defer evaluation of type annotations (PEP 563), so the annotations below can refer to
# names such as Sequence without importing anything at runtime.
from __future__ import annotations

from collections.abc import Sequence


# region core
def linear_search(a: Sequence[int], target: int) -> int:
    """Scan left to right and return the index of the first match, or -1.

    Time O(n), space O(1). No ordering is assumed, so this is the only one of the three
    functions that is safe on arbitrary data.
    """
    # enumerate hands us (index, value) pairs, so we never have to maintain a counter by
    # hand and cannot forget to increment it.
    for i, value in enumerate(a):
        if value == target:
            # Return on the first hit: nothing later in the sequence can change the answer.
            return i
    # The loop ran off the end, so the target is not in the sequence. -1 is the
    # "not found" sentinel; it can never be a valid index, which is what makes it safe.
    return -1


def binary_search(a: Sequence[int], target: int) -> int:
    """Iterative binary search: the index of target, or -1 when it is absent.

    Precondition: a is sorted in ascending order. On unsorted data this returns a wrong
    answer rather than raising, so keeping the input sorted is the caller's job.

    Time O(log n), space O(1) - there is no recursion, so the call stack cannot grow.
    """
    # lo and hi are inclusive bounds: the candidate range is a[lo..hi].
    lo = 0
    # hi is len(a) - 1, not len(a): the range is closed on both ends, so an empty
    # sequence gives hi = -1 and the loop below simply never runs.
    hi = len(a) - 1
    # Loop invariant: if the target is in the sequence at all, it is inside a[lo..hi].
    # Every iteration shrinks that range, and the loop stops once it is empty (lo > hi).
    while lo <= hi:
        # lo + (hi - lo) // 2, NOT (lo + hi) // 2. In fixed-width integer languages
        # lo + hi can overflow when both are large, which silently turns mid into a
        # negative number and makes the search read outside the array. Python integers
        # are unbounded so it cannot happen here, but the safe form costs nothing and is
        # the habit worth carrying into C, C++, Rust, TypeScript and C#.
        mid = lo + (hi - lo) // 2
        value = a[mid]
        if value == target:
            return mid
        if value < target:
            # Everything at or before mid is too small, so the target can only be to the
            # right. mid + 1, not mid: we have already compared a[mid], and keeping it in
            # the range is the classic off-by-one that makes the loop spin forever.
            lo = mid + 1
        else:
            # Same reasoning on the other side.
            hi = mid - 1
    # The candidate range became empty without a hit.
    return -1


def binary_search_recursive(a: Sequence[int], target: int) -> int:
    """Recursive binary search. Same answers and same precondition as binary_search.

    Time O(log n). Space O(log n): every call keeps a stack frame alive, and the
    recursion is about log2(n) levels deep, so the call stack grows with the input.
    """
    return _binary_search_range(a, target, 0, len(a) - 1)


def _binary_search_range(a: Sequence[int], target: int, lo: int, hi: int) -> int:
    """Search the closed index range a[lo..hi]. lo > hi means "the range is empty"."""
    # Base case: the candidate range is empty, so the target is not in the sequence.
    # Without this the recursion would never stop.
    if lo > hi:
        return -1
    # Same overflow-safe midpoint as the iterative version.
    mid = lo + (hi - lo) // 2
    value = a[mid]
    if value == target:
        return mid
    if value < target:
        # Recurse into the right half only. The call stack depth is what costs memory
        # here; the iterative version does the same work with no extra space.
        return _binary_search_range(a, target, mid + 1, hi)
    return _binary_search_range(a, target, lo, mid - 1)
# endregion core
