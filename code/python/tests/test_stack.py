"""Usage examples and tests for Stack.

The defining property of a stack is "last in, first out": the element pushed first is the last one to be popped.
"""

from algods.ds.stack import Stack


def test_lifo_order() -> None:
    s = Stack()

    # region usage
    # Push 1, 2, 3 in order. The top is the last one pushed, 3.
    s.push(1)
    s.push(2)
    s.push(3)

    # peek only looks and does not remove, so the top is still 3.
    assert s.peek() == 3

    # pop takes the top off and returns it. The order is exactly the reverse of the pushes: 3, 2, 1.
    assert s.pop() == 3
    assert s.pop() == 2
    assert s.pop() == 1
    # endregion usage

    # All three elements are popped, so the stack should be empty.
    assert s.is_empty()
    assert len(s) == 0


def test_pop_on_empty_raises() -> None:
    """pop / peek on an empty stack must raise IndexError rather than return garbage."""
    s = Stack()
    try:
        s.pop()
    except IndexError:
        pass  # expected behaviour
    else:  # pragma: no cover - reaching here means the implementation is wrong
        raise AssertionError("expected IndexError")

    try:
        s.peek()
    except IndexError:
        pass
    else:  # pragma: no cover
        raise AssertionError("expected IndexError")


def test_peek_does_not_remove() -> None:
    """peek is read-only: it must not change the length of the stack."""
    s = Stack()
    s.push(7)
    assert s.peek() == 7
    assert len(s) == 1  # the element is still there
    assert s.pop() == 7  # only now is it really taken
