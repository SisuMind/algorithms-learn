"""Quicksort: an in-place sorting algorithm built on a single "partition" step.

Quicksort never moves elements one position at a time the way an insertion sort does.
Instead it picks one element as the **pivot**, rearranges the array so that everything
<= the pivot ends up on its left and everything > the pivot ends up on its right, and
then sorts the two sides independently. The pivot is then already in its final position
and never has to move again.

This implementation uses the **Lomuto partition scheme**, which always takes the LAST
element of the range as the pivot. It is the easiest scheme to read and to reproduce
from memory, which is why it is taught first -- but it is not the fastest one.

Everything happens inside the list that is passed in: no second array is allocated, so
the only extra memory is the recursion stack.
"""

# Defer evaluation of type annotations (PEP 563), so annotations can refer to names
# defined later in the file without quoting them.
from __future__ import annotations


# region core
def partition(a: list[int], lo: int, hi: int) -> int:
    """Rearrange a[lo..hi] around the pivot a[hi] and return the pivot's final index.

    After the call, with p being the returned index:

    * every element in a[lo..p-1] is <= the pivot
    * a[p] is the pivot itself, and it is already in its final sorted position
    * every element in a[p+1..hi] is > the pivot

    Two indices walk the range:

    * ``i`` is the **boundary**: everything before i has already been confirmed to be
      <= the pivot. "Confirmed" is the important word -- i only ever moves past an
      element we have looked at.
    * ``j`` is the **scan index**: it visits every element of the range exactly once,
      from lo up to hi - 1.

    The scan stops at hi - 1 on purpose. a[hi] is the pivot, so scanning it would
    compare the pivot against itself and then swap it with itself; excluding it keeps
    the loop free of a pointless special case.
    """
    pivot = a[hi]

    # i starts at lo, not at lo - 1. Before the loop nothing has been examined, so the
    # "known to be <= pivot" stretch is empty -- and an empty stretch that starts at lo
    # begins at index lo. Starting at lo - 1 would also work, but then i would point at
    # an element that may not exist when lo == 0.
    i = lo

    for j in range(lo, hi):
        if a[j] <= pivot:
            # Swap this small element to the end of the "<= pivot" stretch.
            # When i == j the swap exchanges an element with itself, which is a
            # harmless no-op -- and keeping it means we do not need an `if i != j`
            # branch, which is the main reason this scheme is so short.
            a[i], a[j] = a[j], a[i]
            # Only now has the stretch actually grown, so the boundary moves right.
            i += 1

    # Drop the pivot into the gap at i. Just before this swap a[lo..i-1] holds the
    # "<= pivot" elements, a[i..hi-1] holds the "> pivot" ones, and a[hi] still holds
    # the pivot itself; swapping a[i] with a[hi] puts the pivot exactly between the
    # two stretches. Forgetting this final swap is the single most common bug in a
    # hand-written quicksort: the partition looks plausible but the pivot never lands.
    a[i], a[hi] = a[hi], a[i]

    return i


def quicksort(a: list[int]) -> None:
    """Sort the whole list ascending, in place. Average O(n log n), worst case O(n^2).

    The list is modified in place and nothing is returned; a caller that wants to keep
    the original has to copy it first.
    """
    # len(a) - 1 is the index of the last element. For an empty list that is -1, and
    # the guard inside _quicksort_range turns that into an immediate return, so an
    # empty list needs no special case up here.
    _quicksort_range(a, 0, len(a) - 1)


def _quicksort_range(a: list[int], lo: int, hi: int) -> None:
    """Sort a[lo..hi] in place. quicksort() only supplies the initial bounds.

    This is the recursion: partition the range once, then sort the two sides.
    """
    # A stretch with fewer than two elements is already sorted. This guard is also what
    # stops the recursion: without it the calls would run past the ends of the list.
    if lo >= hi:
        return

    p = partition(a, lo, hi)

    # The pivot at p is already in its final position, so it is excluded from both
    # sides. That is why the calls are [lo, p-1] and [p+1, hi] and not [lo, p] / [p, hi]:
    # including p would recurse on a one-element stretch forever.
    _quicksort_range(a, lo, p - 1)
    _quicksort_range(a, p + 1, hi)
# endregion core
