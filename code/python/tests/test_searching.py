"""Usage examples and tests for the three searches.

The tests below deliberately use the very same cases in every language, so the six
implementations can be presented on the documentation page as equivalent.
"""

from algods.algo.searching import binary_search, binary_search_recursive, linear_search

# The shared sample array: sorted ascending, which is what binary search requires.
SORTED = [1, 3, 5, 7, 9, 11]

# (array, target, expected index or -1). Every case here is also used by the C, C++, Rust,
# TypeScript and C# test suites.
CASES: list[tuple[list[int], int, int]] = [
    (SORTED, 1, 0),  # present at the first position
    (SORTED, 11, 5),  # present at the last position
    (SORTED, 7, 3),  # present in the middle
    (SORTED, 0, -1),  # absent and smaller than everything
    (SORTED, 99, -1),  # absent and larger than everything
    (SORTED, 4, -1),  # absent, sitting between two present values
    ([], 7, -1),  # empty input
    ([42], 42, 0),  # single element, hit
    ([42], 7, -1),  # single element, miss
]


def test_usage_sample() -> None:
    # region usage
    # Binary search is only allowed to touch data that is already sorted ascending.
    a = [1, 3, 5, 7, 9, 11]

    # linear_search looks at every element, so it does not care about the order.
    first = linear_search(a, 7)

    # binary_search halves the candidate range each step: 6 elements need at most 3.
    second = binary_search(a, 7)
    missing = binary_search(a, 4)

    # The recursive version gives exactly the same answers.
    third = binary_search_recursive(a, 7)
    # endregion usage

    assert first == 3
    assert second == 3
    assert missing == -1
    assert third == 3


def test_linear_search_on_every_case() -> None:
    for a, target, expected in CASES:
        assert linear_search(a, target) == expected, (a, target)


def test_binary_search_on_every_case() -> None:
    for a, target, expected in CASES:
        assert binary_search(a, target) == expected, (a, target)


def test_binary_search_recursive_on_every_case() -> None:
    for a, target, expected in CASES:
        assert binary_search_recursive(a, target) == expected, (a, target)


def test_linear_search_works_on_unsorted_input() -> None:
    """linear_search makes no ordering assumption, so an unsorted array is fine."""
    unsorted = [5, 1, 4, 2, 3]
    assert linear_search(unsorted, 2) == 3


def test_binary_search_on_unsorted_input_is_silently_wrong() -> None:
    """The headline caveat: no error, no exception, just a wrong answer.

    binary_search discards half of the array on every comparison, and that is only sound
    when the array is sorted. Here it walks straight past the 2 that is really at index 3
    and reports "not found". The exact wrong answer is not a contract - the point of the
    test is that the function does not complain at all.
    """
    unsorted = [5, 1, 4, 2, 3]
    assert linear_search(unsorted, 2) == 3
    assert binary_search(unsorted, 2) == -1


def test_duplicates_return_some_matching_index() -> None:
    """With duplicates binary search promises *an* index holding the target, not the first."""
    a = [1, 2, 2, 2, 2, 3]
    index = binary_search(a, 2)
    assert index != -1
    assert a[index] == 2


def test_large_sorted_array() -> None:
    """A few thousand elements, so an off-by-one or an overflow shows up immediately.

    Only the two binary searches run here: linear_search on the same array, once per
    element, would be O(n^2) and turn the test suite into a coffee break.
    """
    big = [2 * i for i in range(4096)]
    for i, value in enumerate(big):
        assert binary_search(big, value) == i
        assert binary_search_recursive(big, value) == i

    # Values that are not there: every odd number falls between two present values, and
    # 2 * 4096 is just past the end.
    for odd in range(1, 4096 * 2, 2):
        assert binary_search(big, odd) == -1
    assert binary_search(big, 2 * 4096) == -1
