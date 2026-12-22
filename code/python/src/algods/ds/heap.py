"""Heap: a binary min-heap of ints stored in one flat array.

A heap keeps the smallest element permanently reachable at index 0, so "give me
the minimum" is one array read. The price is that the array is NOT sorted: it only
obeys the *heap property*, "every parent is <= both of its children". That weaker
promise is exactly what makes push and pop cheap (O(log n) each) instead of the
O(n) it would cost to keep a fully sorted array.

There are no node objects and no pointers. The tree shape is *implicit* in the
array indices:

    parent(i) = (i - 1) // 2      (integer division)
    left(i)   = 2 * i + 1
    right(i)  = 2 * i + 2

    index:   0   1   2   3   4   5   6
    array: [ 1,  3,  8,  5,  9,  7, 10 ]

               1            <- index 0, the minimum
             /   \\
            3     8         <- indices 1 and 2
           / \\   /
          5   9 7           <- indices 3, 4, 5
         /
       10                  <- index 6

Because the shape is fixed by the indices, the tree is always perfectly balanced
(filled level by level, left to right), which is why the height is only log2(n).
"""

# Defer evaluation of type annotations (PEP 563), so methods can refer to Heap
# directly instead of the string form "Heap".
from __future__ import annotations


# region type
class Heap:
    """Binary min-heap of ints. The whole state is one list."""

    def __init__(self) -> None:
        # The leading underscore is a Python convention meaning "internal attribute,
        # do not touch it from outside". There is no separate tree structure: this
        # single list IS the tree, and index 0 is always the minimum.
        self._data: list[int] = []


# endregion type

    # region core
    def push(self, value: int) -> None:
        """Insert a value, then sift it up into place. O(log n).

        The new value is appended at the very end of the list, which is the next
        free leaf of the implicit tree. Appending keeps the shape of the tree
        perfect, but the new value may now be smaller than its parent, which
        breaks the heap property -- so we walk it up towards the root until it is
        not smaller any more.
        """
        self._data.append(value)
        # The element we just appended sits at index len - 1, so that is where
        # the sift-up has to start. Computing it from the length (rather than
        # hard-coding 0) is what makes push work on a non-empty heap too.
        self._sift_up(len(self._data) - 1)

    def pop(self) -> int:
        """Remove and return the minimum. O(log n). Raises IndexError when empty.

        The minimum is index 0, so removing it leaves a hole at the root. We fill
        that hole with the LAST element of the array: that element sits in the
        bottom-right leaf, and moving it to the root keeps the tree perfectly
        shaped. It is almost certainly too big to be a root though, so it has to
        be sifted back down.
        """
        if self.is_empty():
            raise IndexError("pop from empty heap")
        smallest = self._data[0]
        last = self._data.pop()
        # Careful: when the heap held exactly one element, `last` IS `smallest`
        # and the list is now empty. Writing index 0 here would be an
        # out-of-range write, so the guard is not optional.
        if self._data:
            self._data[0] = last
            self._sift_down(0)
        return smallest

    def peek(self) -> int:
        """Read the minimum without removing it. O(1). Raises IndexError when empty.

        Difference from pop: peek only looks and does not touch anything, so the
        size of the heap is unchanged. This is the whole point of a heap -- the
        minimum is always one array read away.
        """
        if self.is_empty():
            raise IndexError("peek from empty heap")
        # Index 0 is the root of the implicit tree, i.e. the minimum.
        return self._data[0]

    def _sift_up(self, i: int) -> None:
        """Move the element at index i up until its parent is <= it. O(log n).

        The loop stops at i == 0 because index 0 has no parent. Subtracting 1 from
        i is only safe while i > 0, which is exactly what the loop condition
        guarantees -- without it, (0 - 1) // 2 would silently wrap around to a
        bogus index in fixed-width integer languages.
        """
        while i > 0:
            parent = (i - 1) // 2
            # ">= " rather than ">": an equal child is not a violation of the
            # heap property, and swapping equal elements would be pointless work.
            if self._data[i] >= self._data[parent]:
                return
            self._data[i], self._data[parent] = self._data[parent], self._data[i]
            # Keep walking from the parent, because the value may still be smaller
            # than the grandparent.
            i = parent

    def _sift_down(self, i: int) -> None:
        """Move the element at index i down until it is <= both children. O(log n).

        The child we swap with must be the SMALLER of the two. Swapping with the
        larger one would put a value at index i that is bigger than the smaller
        child that stays below it, which breaks the heap property outright --
        and the bug only shows up later, as a wrong pop order.
        """
        n = len(self._data)
        while True:
            left = 2 * i + 1
            # No left child means no children at all: the array is filled level
            # by level, so a missing left child implies a missing right child.
            if left >= n:
                return
            right = left + 1
            smallest = left
            # The right child only exists when right < n; reading it otherwise
            # would be an out-of-range read.
            if right < n and self._data[right] < self._data[left]:
                smallest = right
            # Already <= the smaller child, so <= both children: done.
            if self._data[smallest] >= self._data[i]:
                return
            self._data[i], self._data[smallest] = (
                self._data[smallest],
                self._data[i],
            )
            i = smallest
    # endregion core

    def is_empty(self) -> bool:
        """Whether the heap holds no elements. O(1)."""
        # An empty list is falsy, so `not self._data` is the same as "length 0".
        return not self._data

    def size(self) -> int:
        """How many elements the heap holds. O(1)."""
        return len(self._data)

    def __len__(self) -> int:
        """Make len(heap) work; it just forwards to size()."""
        return self.size()
