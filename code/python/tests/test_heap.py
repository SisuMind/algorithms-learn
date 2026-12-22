"""Usage examples and tests for Heap.

The defining property of a binary min-heap is that pop always hands back the
smallest element still inside, no matter in what order the elements went in.
"""

from algods.ds.heap import Heap


def test_pops_in_ascending_order() -> None:
    h = Heap()

    # region usage
    # Push in a deliberately scrambled order. A heap does not sort on insert; it
    # only guarantees that the minimum sits at index 0.
    h.push(5)
    h.push(3)
    h.push(8)
    h.push(1)

    # peek only looks and does not remove, so the minimum is still 1.
    top = h.peek()

    # pop always returns the smallest element left: 1, then 3, then 5, then 8.
    v = h.pop()
    v = h.pop()
    # endregion usage

    assert top == 1
    assert v == 3

    # Draining the rest proves the heap property really holds everywhere: if any
    # parent were bigger than a child, the order below would come out wrong.
    assert h.pop() == 5
    assert h.pop() == 8
    assert h.is_empty()
    assert h.size() == 0


def test_drains_completely_in_ascending_order() -> None:
    """The strongest check: push a scrambled list, drain it, compare with sorted()."""
    h = Heap()
    values = [42, 7, 19, 0, -3, 19, 100, 7, -50, 13]
    for value in values:
        h.push(value)
    assert h.size() == len(values)

    drained = [h.pop() for _ in range(len(values))]
    # sorted() is the reference answer; duplicates must survive as duplicates.
    assert drained == sorted(values)


def test_duplicates_and_negatives() -> None:
    """Equal values and negative values must not confuse the comparisons."""
    h = Heap()
    for value in (-1, -1, 0, 0, 0, -7):
        h.push(value)
    assert h.size() == 6
    assert h.peek() == -7
    assert [h.pop() for _ in range(6)] == [-7, -1, -1, 0, 0, 0]


def test_pop_on_empty_raises() -> None:
    """pop / peek on an empty heap must raise IndexError rather than return garbage."""
    h = Heap()
    try:
        h.pop()
    except IndexError:
        pass  # expected behaviour
    else:  # pragma: no cover - reaching here means the implementation is wrong
        raise AssertionError("expected IndexError")

    try:
        h.peek()
    except IndexError:
        pass
    else:  # pragma: no cover
        raise AssertionError("expected IndexError")


def test_peek_does_not_remove() -> None:
    """peek is read-only: it must not change the size of the heap."""
    h = Heap()
    h.push(7)
    h.push(9)
    assert h.peek() == 7
    assert h.size() == 2  # both elements are still there
    assert h.pop() == 7  # only now is the minimum really taken
    assert h.pop() == 9
