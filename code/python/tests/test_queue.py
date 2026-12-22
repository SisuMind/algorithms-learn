"""Usage examples and tests for Queue.

The defining property of a queue is "first in, first out": the element enqueued first is the first one dequeued.
"""

from algods.ds.queue import Queue


def test_fifo_order() -> None:
    q = Queue()

    # region usage
    # Enqueue 1, 2, 3 in order. The front of the queue is the first one in, 1.
    q.enqueue(1)
    q.enqueue(2)
    q.enqueue(3)

    # front only looks and does not remove, so the front is still 1.
    assert q.front() == 1

    # dequeue takes the front off and returns it. The order is exactly the enqueue order: 1, 2, 3.
    assert q.dequeue() == 1
    assert q.dequeue() == 2
    assert q.dequeue() == 3
    # endregion usage

    # All three elements are dequeued, so the queue should be empty.
    assert q.is_empty()
    assert q.size() == 0
    assert len(q) == 0


def test_dequeue_on_empty_raises() -> None:
    """dequeue / front on an empty queue must raise IndexError rather than return garbage."""
    q = Queue()
    try:
        q.dequeue()
    except IndexError:
        pass  # expected behaviour
    else:  # pragma: no cover - reaching here means the implementation is wrong
        raise AssertionError("expected IndexError")

    try:
        q.front()
    except IndexError:
        pass
    else:  # pragma: no cover
        raise AssertionError("expected IndexError")


def test_front_does_not_remove() -> None:
    """front is read-only: it must not change the length of the queue."""
    q = Queue()
    q.enqueue(7)
    assert q.front() == 7
    assert q.size() == 1  # the element is still there
    assert q.dequeue() == 7  # only now is it really taken


def test_wraps_around() -> None:
    """head must wrap past the end of the array and reuse the slots freed earlier."""
    q = Queue()

    # The buffer starts with 8 slots. Enqueueing 5 and dequeuing 5 moves head to index 5
    # while leaving every slot behind it free.
    for value in range(5):
        q.enqueue(value)
    for expected in range(5):
        assert q.dequeue() == expected
    assert q.is_empty()

    # The next 5 enqueues write at indices 5, 6, 7 and then wrap to 0, 1. A wrong modulo
    # would write past the end of the array or overwrite elements that are still live.
    for value in range(100, 105):
        q.enqueue(value)
    assert q.size() == 5
    for expected in range(100, 105):
        assert q.dequeue() == expected
    assert q.is_empty()


def test_grows_when_full() -> None:
    """Filling the queue forces the buffer to double, and the order must survive the unrolling."""
    q = Queue()

    # Shift head away from index 0 first, so growth has to unroll a wrapped buffer rather
    # than the trivial case where everything already starts at index 0.
    q.enqueue(-1)
    q.enqueue(-2)
    assert q.dequeue() == -1
    assert q.dequeue() == -2

    # 100 elements need 8 -> 16 -> 32 -> 64 -> 128, so at least four grows happen.
    for value in range(100):
        q.enqueue(value)
    assert q.size() == 100

    # First in, first out: the dequeue order has to be 0, 1, ..., 99.
    for expected in range(100):
        assert q.dequeue() == expected
    assert q.is_empty()
