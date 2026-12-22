"""Usage examples and tests for the singly linked list.

Note the ordering effect of "push at the front": every insert goes to the front, so the list
order is the reverse of the insertion order. push_front(1)(2)(3) in sequence yields 3 -> 2 -> 1.
"""

from algods.ds.linked_list import LinkedList


def test_push_pop_front() -> None:
    lst = LinkedList()

    # region usage
    # Push at the front three times. The head pointer always points at the most recently inserted node, so the list is 3 -> 2 -> 1.
    lst.push_front(1)
    lst.push_front(2)
    lst.push_front(3)

    # Pop the head node, returning 3. What is left is 2 -> 1.
    assert lst.pop_front() == 3

    # Reverse in place: 2 -> 1 becomes 1 -> 2.
    lst.reverse()
    # endregion usage

    assert len(lst) == 2
    assert list(lst) == [1, 2]
    assert lst.find(1) == 0
    assert lst.find(2) == 1
    assert lst.find(99) == -1  # a value that is not present returns -1

    assert lst.pop_front() == 1
    assert lst.pop_front() == 2
    assert lst.is_empty()


def test_reverse_empty_and_single() -> None:
    """For an empty list and a list with a single node, reversing should be a safe no-op."""
    empty = LinkedList()
    empty.reverse()
    assert list(empty) == []

    single = LinkedList()
    single.push_front(7)
    single.reverse()
    assert list(single) == [7]
    assert len(single) == 1


def test_pop_on_empty_raises() -> None:
    lst = LinkedList()
    try:
        lst.pop_front()
    except IndexError:
        pass  # expected behaviour
    else:  # pragma: no cover - reaching here means the implementation is wrong
        raise AssertionError("expected IndexError")


def test_iteration_follows_links() -> None:
    """__iter__ must follow the next pointers and take no shortcuts."""
    lst = LinkedList()
    for v in (10, 20, 30):
        lst.push_front(v)

    # Three pushes at the front: 30 -> 20 -> 10
    assert list(lst) == [30, 20, 10]
    assert len(lst) == 3

    lst.reverse()
    assert list(lst) == [10, 20, 30]
