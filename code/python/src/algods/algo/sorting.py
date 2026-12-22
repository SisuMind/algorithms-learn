"""Sorting: three comparison sorts that trade time against memory and stability.

"Sorting" means rearranging a collection so that its elements are in ascending order.
All three functions here are **comparison sorts**: the only question they ever ask
about two elements is "which one comes first?". That is enough to sort anything that
has an order, and it is also why none of them can beat O(n log n) in the worst case --
one comparison yields one bit of information, and telling n! possible arrangements
apart needs about log2(n!) bits, which grows like n log n.

The three differ in what they cost and what they promise:

* insertion_sort - O(n^2) in the worst case but only O(n) when the input is already
                   sorted or nearly so, and it needs no extra memory. Stable.
* selection_sort - always O(n^2), whatever the input looks like, because every pass
                   scans the whole unsorted remainder. Not stable.
* merge_sort     - always O(n log n), but it needs O(n) of extra memory because it
                   builds new lists instead of rearranging the one it was given.
                   Stable.

"Stable" means that two elements which compare equal keep the order they had in the
input. Sort a list of people by surname and a stable sort leaves two people sharing a
surname in their original order; an unstable sort is free to shuffle them.

The first two rearrange the list they were given and return nothing. merge_sort leaves
its input completely alone and returns a new sorted list.
"""

# Defer evaluation of type annotations (PEP 563), so annotations can refer to names
# defined later in the file without quoting them.
from __future__ import annotations

from collections.abc import Callable, Sequence
from typing import TypeVar, cast

# The element type. The sorts below work on anything that can be reduced to an integer
# order, but in practice this is a list of ints.
T = TypeVar("T")


# region core
def _order(value: T, key: Callable[[T], int] | None) -> int:
    """The integer that two elements are compared by.

    Every sort here needs exactly one place that decides what "smaller" means, so that
    supporting a key function does not mean repeating the comparison in three separate
    loops -- and so that the three loops cannot drift apart and disagree.
    """
    if key is None:
        # No key was supplied, so the elements are compared with each other directly.
        # That is only meaningful when they are numbers, which is what the type of
        # `key` already implies; cast tells the type checker what the caller promised.
        return cast(int, value)
    return key(value)


def insertion_sort(a: list[T], key: Callable[[T], int] | None = None) -> None:
    """Sort a ascending, in place, keeping equal elements in their original order.

    Time O(n^2) in the worst case, O(n) when the input is already sorted or nearly so.
    Space O(1): nothing but a handful of variables lives outside the list.

    `key` maps an element to the integer compared on its behalf. Omit it to compare
    the elements themselves, which is what you want for a plain list of ints; supply
    one to sort records by a single field, which is also how stability is observed.
    """
    # Start at 1, not 0. a[0..i-1] is the stretch we have already sorted, and a
    # one-element stretch is sorted by definition, so there is nothing to do at i = 0.
    for i in range(1, len(a)):
        # Lift the element out of the list before shifting anything. It has to leave
        # first: the loop below overwrites positions as it walks left, and an element
        # left in place would be destroyed by the very first overwrite.
        current = a[i]
        current_order = _order(current, key)

        # j walks left through the sorted stretch looking for the gap this element
        # belongs in. The bound j >= 0 has to be tested BEFORE a[j] is read, which is
        # why it comes first in the `and`: Python stops evaluating at the first false
        # operand, so a[j] is never read with j = -1. Reversing the two conditions
        # would silently read the last element of the list and sort garbage.
        j = i - 1
        # Strictly greater, not "greater or equal". Using >= here would move an equal
        # element past the current one, which is exactly how a stable insertion sort
        # turns into an unstable one.
        while j >= 0 and _order(a[j], key) > current_order:
            # Shift the bigger element one place right instead of swapping. Shifting
            # writes each element once; a swap writes three times per step, which is
            # the usual reason a hand-written insertion sort is slower than it looks.
            a[j + 1] = a[j]
            j -= 1

        # j stopped either on the first element that is not bigger, or at -1. Either
        # way the gap is at j + 1, because the loop has already stepped past the slot
        # it freed. Writing to j instead of j + 1 is the off-by-one this algorithm is
        # famous for: it leaves a hole at the end of the sorted stretch.
        a[j + 1] = current


def selection_sort(a: list[T], key: Callable[[T], int] | None = None) -> None:
    """Sort a ascending, in place. Always O(n^2) time, O(1) space. Not stable.

    Every pass finds the smallest element of the unsorted remainder and moves it to
    the front. The scan has to look at every remaining element even when the list is
    already in order, so there is no good case: n passes over n, n-1, n-2 ... elements
    is n(n-1)/2 comparisons whatever the input looks like.

    Stability is deliberately not promised. The swap below carries an element from far
    to the right straight to position i, jumping over any equal elements in between,
    and nothing here goes back to repair the order it broke.
    """
    # range(len(a) - 1), not range(len(a)): after n - 1 passes exactly one element is
    # left in the unsorted part, and a one-element stretch is already in its final
    # place. The extra pass would scan that element and then swap it with itself.
    for i in range(len(a) - 1):
        # m is the index of the smallest element seen so far in a[i..]. It starts at i
        # rather than i + 1 because "smallest so far" must be a real element -- there is
        # nothing to compare against before the scan begins.
        m = i
        for j in range(i + 1, len(a)):
            # Strictly less, so that among equal elements the earliest one wins. That
            # keeps the choice deterministic; it does not make the sort stable.
            if _order(a[j], key) < _order(a[m], key):
                m = j

        # Skip the swap when the minimum is already in place. It would be harmless,
        # but it also stops the code from pretending it moved something.
        if m != i:
            a[i], a[m] = a[m], a[i]


def merge_sort(a: Sequence[T], key: Callable[[T], int] | None = None) -> list[T]:
    """Return a new list holding the elements of a in ascending order. Stable.

    Time O(n log n) whatever the input: halving the list takes about log2(n) levels
    and merging costs one pass over n elements on every level. Space O(n), because the
    halves are copied into new lists -- that extra memory is the price of being fast
    in the worst case as well as the average one.

    The input is not modified at all. Callers that want the original kept intact do not
    have to copy it first.
    """
    # A stretch of 0 or 1 elements is already sorted, and this is also what stops the
    # recursion. Returning list(a) rather than a matters for the one-element case:
    # handing back the very object we were given would let a caller mutate the result
    # and find that the input changed with it.
    if len(a) <= 1:
        return list(a)

    # len(a) // 2 keeps the two halves within one element of each other even when the
    # length is odd. A lopsided split such as 1 against n - 1 would still be correct,
    # but it would turn log n levels into n levels and the cost into O(n^2).
    mid = len(a) // 2
    left = merge_sort(a[:mid], key)
    right = merge_sort(a[mid:], key)
    return _merge(left, right, key)


def _merge(left: list[T], right: list[T], key: Callable[[T], int] | None) -> list[T]:
    """Interleave two already sorted lists into one sorted list, keeping ties stable.

    Both inputs are consumed front to back, so the whole merge is a single pass.
    """
    merged: list[T] = []
    i = 0
    j = 0

    # Keep taking while BOTH lists have something left. Once either one runs out the
    # comparison below has nothing to compare against, so the loop has to stop here
    # rather than testing only one of the two.
    while i < len(left) and j < len(right):
        # <= and not <: on a tie we take from the LEFT list, which holds the element
        # that appeared first in the original input. Taking from the right on a tie is
        # the classic way to lose stability, and it produces a list that is still
        # sorted, so nothing complains -- the bug only shows up when equal keys carry
        # a second field that somebody cares about.
        if _order(left[i], key) <= _order(right[j], key):
            merged.append(left[i])
            i += 1
        else:
            merged.append(right[j])
            j += 1

    # Whatever is left in either list is already sorted and is >= everything merged so
    # far, so it can be copied across in one go. extend rather than a second while
    # loop: same result, and no index arithmetic left to get wrong.
    merged.extend(left[i:])
    merged.extend(right[j:])
    return merged
# endregion core
