"""Sorting: tests for the three comparison sorts.

The plain-int cases are the obvious ones. The stability tests are the important
ones: they sort records by a key and check that records with equal keys keep
their original relative order.
"""

from algods.algo.sorting import insertion_sort, merge_sort, selection_sort


def test_all_three_sort_plain_numbers() -> None:
    # region usage
    a = [5, 2, 9, 1, 5, 6]
    insertion_sort(a)
    assert a == [1, 2, 5, 5, 6, 9]

    b = [5, 2, 9, 1, 5, 6]
    selection_sort(b)
    assert b == [1, 2, 5, 5, 6, 9]

    # merge_sort returns a NEW list; the input is left alone.
    c = [5, 2, 9, 1, 5, 6]
    sorted_c = merge_sort(c)
    assert sorted_c == [1, 2, 5, 5, 6, 9]
    assert c == [5, 2, 9, 1, 5, 6]
    # endregion usage


def test_edge_cases() -> None:
    for sort in (insertion_sort, selection_sort):
        empty: list[int] = []
        sort(empty)
        assert empty == []

        single = [42]
        sort(single)
        assert single == [42]

        ascending = [1, 2, 3, 4, 5]
        sort(ascending)
        assert ascending == [1, 2, 3, 4, 5]

        descending = [5, 4, 3, 2, 1]
        sort(descending)
        assert descending == [1, 2, 3, 4, 5]

        equal = [7, 7, 7, 7]
        sort(equal)
        assert equal == [7, 7, 7, 7]

    assert merge_sort([]) == []
    assert merge_sort([42]) == [42]
    assert merge_sort([5, 4, 3, 2, 1]) == [1, 2, 3, 4, 5]


def test_stability() -> None:
    # Records are (key, label). Sorting by key must keep equal keys in their
    # original order — that is the definition of a stable sort.
    # Labels are deliberately NOT ascending within each key group, so a sort that
    # accidentally compared the whole record would fail this test.
    records = [(2, "c"), (1, "d"), (2, "a"), (1, "b"), (2, "e")]
    expected = [(1, "d"), (1, "b"), (2, "c"), (2, "a"), (2, "e")]

    by_key = lambda r: r[0]

    a = list(records)
    insertion_sort(a, key=by_key)
    assert a == expected

    b = list(records)
    assert merge_sort(b, key=by_key) == expected


def test_large_input() -> None:
    values = list(range(500, 0, -1))
    insertion_sort(values)
    assert values == list(range(1, 501))
