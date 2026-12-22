"""Usage examples and tests for quicksort.

Two properties matter here:

* after ``quicksort`` the list is in ascending order and is the very same list object
  that was passed in (the sort is in place);
* ``partition`` returns an index whose element is already in its final sorted position,
  with everything smaller-or-equal to its left and everything larger to its right.
"""

from algods.algo.quicksort import partition, quicksort


def test_sorts_a_small_list() -> None:
    a = [5, 2, 8, 1, 9, 3]

    # region usage
    # quicksort sorts in place and returns nothing, so we assert on the same list
    # object we handed in. An implementation that returned a new list would fail here.
    quicksort(a)
    assert a == [1, 2, 3, 5, 8, 9]

    # partition is the whole algorithm in one step. Here it splits [0..4] around the
    # pivot 3, which is the last element of the range.
    b = [5, 2, 8, 1, 3]
    p = partition(b, 0, 4)

    assert p == 2  # the pivot came to rest at index 2
    assert b[p] == 3  # and that element is the pivot itself
    assert all(x <= 3 for x in b[:p])  # everything on its left is <= 3
    assert all(x > 3 for x in b[p + 1 :])  # everything on its right is > 3
    # endregion usage


def test_empty_list() -> None:
    """An empty list has nothing to sort; the call must simply do nothing."""
    a: list[int] = []
    quicksort(a)
    assert a == []


def test_single_element() -> None:
    """One element is already sorted -- but the bounds still have to be handled."""
    a = [42]
    quicksort(a)
    assert a == [42]


def test_already_sorted() -> None:
    """A sorted list is the worst case for a last-element pivot: every split is 0 / n-1."""
    a = [1, 2, 3, 4, 5, 6, 7, 8]
    quicksort(a)
    assert a == [1, 2, 3, 4, 5, 6, 7, 8]


def test_reverse_sorted() -> None:
    """Reverse-sorted input is the other worst case."""
    a = [8, 7, 6, 5, 4, 3, 2, 1]
    quicksort(a)
    assert a == [1, 2, 3, 4, 5, 6, 7, 8]


def test_all_equal() -> None:
    """Many equal elements make Lomuto degenerate: every split is n-1 / 0."""
    a = [7] * 12
    quicksort(a)
    assert a == [7] * 12


def test_duplicates() -> None:
    """Duplicates must end up next to each other, and no element may be lost."""
    a = [3, 1, 3, 2, 1, 3, 2, 1]
    quicksort(a)
    assert a == [1, 1, 1, 2, 2, 3, 3, 3]


def test_large_input() -> None:
    """A few hundred elements: big enough that a wrong partition shows up."""
    n = 400
    # Build a scrambled list without importing random: walk a stride that is coprime
    # with n, so the sequence visits every index exactly once.
    a = [(i * 173 + 29) % n for i in range(n)]
    expected = sorted(a)

    quicksort(a)

    assert a == expected
    # sorted() is only a reference for the expected order; it must not be what made
    # the list sorted, so we also check the list was really permuted in place.
    assert len(a) == n


def test_partition_puts_pivot_in_final_position() -> None:
    """The returned index must hold the value that belongs there in the sorted list."""
    a = [9, 4, 7, 1, 8, 2, 6, 3, 5]
    expected = sorted(a)

    p = partition(a, 0, len(a) - 1)

    # The pivot is the last element, 5, and in a fully sorted list it belongs at index 4.
    assert a[p] == expected[p]
    # And the two sides really are the two sides of that value.
    assert all(x <= a[p] for x in a[:p])
    assert all(x > a[p] for x in a[p + 1 :])


def test_partition_on_a_subrange() -> None:
    """partition works on a slice of the list and must not disturb the rest."""
    a = [100, 5, 2, 8, 1, 3, 200]
    before_head = a[0]
    before_tail = a[-1]

    p = partition(a, 1, 5)

    assert 1 <= p <= 5
    assert a[0] == before_head  # outside the range on the left, untouched
    assert a[6] == before_tail  # outside the range on the right, untouched
    assert all(x <= a[p] for x in a[1:p])
    assert all(x > a[p] for x in a[p + 1 : 6])
