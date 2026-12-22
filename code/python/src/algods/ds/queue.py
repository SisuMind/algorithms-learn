"""Queue: a linear data structure with First In First Out (FIFO) ordering.

"First in, first out" means the element put in first is the first one taken out.
Picture the queue at a shop counter — newcomers join at the back, and the person at the
front is served and leaves first.

This implementation is a ring buffer: one fixed-length array plus a `head` index and a
`size` counter. No element is ever moved. `enqueue` writes at `(head + size) % capacity`
and `dequeue` merely moves `head` one step forward, so both are O(1). When the array is
full it is replaced by a bigger one, and the wrapped-around run of elements is unrolled
so that the new array starts at index 0 again.

The naive alternative — keeping a plain list and deleting its first element — shifts every
remaining element down by one on each dequeue, which is O(n) per call. The ring buffer
exists precisely to avoid that.
"""

# Defer evaluation of type annotations (PEP 563). This way methods inside the class can write
# Queue directly instead of the string form "Queue".
from __future__ import annotations

# region type
# The capacity the array starts with. It is not 1 because growing is expensive and a queue
# that grows on every other enqueue would defeat the point of an amortised O(1).
_INITIAL_CAPACITY = 8


class Queue:
    """Queue: elements join at the back and leave from the front."""

    def __init__(self) -> None:
        # The leading underscore is a Python naming convention meaning "this is an internal
        # attribute, do not modify it from outside". Note that the list is created with a
        # FIXED length: its length is the capacity, and the queue does NOT live in the
        # whole list, only in `size` slots starting at `head`.
        self._buffer: list[int] = [0] * _INITIAL_CAPACITY
        # _head is the index of the front element, i.e. the next one dequeue will return.
        # It only ever moves forward (modulo the capacity); nothing is shifted.
        self._head: int = 0
        # _size counts how many slots of the buffer are currently in use. The back of the
        # queue is therefore at (head + size) % capacity.
        self._size: int = 0


# endregion type

    # region core
    def enqueue(self, value: int) -> None:
        """Enqueue: add a value at the back of the queue. Amortized time complexity O(1).

        "Amortized" rather than "constant" because most calls are a single write, but the
        call that finds the buffer full has to allocate a bigger one and copy every live
        element across, which is O(n). Capacity doubles each time, so n consecutive
        enqueues copy about 1 + 2 + 4 + ... ~ 2n elements in total, which still averages
        out to O(1) per enqueue.
        """
        # Grow only when every slot is taken. Note that the check is "size == capacity"
        # and not "back == capacity - 1": the queue is full when all slots are in use,
        # wherever head happens to be pointing.
        if self._size == len(self._buffer):
            self._grow()
        # The back index is where the next element goes. The modulo is what makes this a
        # ring: once back runs past the end of the array it wraps around to the start, and
        # the slots freed by earlier dequeues get reused.
        back = (self._head + self._size) % len(self._buffer)
        self._buffer[back] = value
        # Bump the counter last, so that a reader never sees a size that counts a slot
        # which has not been written yet.
        self._size += 1

    def dequeue(self) -> int:
        """Dequeue: remove and return the front element. O(1). Raises IndexError when empty.

        The emptiness check must come first, otherwise we would hand back a slot that
        holds stale data left over from an earlier round of the ring. Raising our own
        exception also gives a message that names the queue, instead of an obscure
        "list index out of range" from deep inside the interpreter.
        """
        if self.is_empty():
            raise IndexError("dequeue from empty queue")
        # Read the front element out before touching head; the slot itself is deliberately
        # left as it is, because the next enqueue will simply overwrite it.
        value = self._buffer[self._head]
        # This is the whole trick: instead of shifting every remaining element down by one
        # (O(n)), we just move the head index forward. The modulo wraps it back to 0 when
        # it falls off the end of the array.
        self._head = (self._head + 1) % len(self._buffer)
        self._size -= 1
        return value

    def front(self) -> int:
        """Look at the front element without removing it. O(1). Raises IndexError when empty.

        Difference from dequeue: front only reads, so the length of the queue is unchanged
        and head does not move.
        """
        if self.is_empty():
            raise IndexError("front on empty queue")
        return self._buffer[self._head]

    def _grow(self) -> None:
        """Replace the buffer with one twice as big. O(n), but happens rarely.

        Growing a ring buffer is NOT the same as growing a plain dynamic array. A plain
        dynamic array is always laid out from index 0, so you can copy it straight across.
        A ring buffer may be split into two runs: one from `head` to the end of the array,
        and one from 0 to head - 1. Copying that as-is would leave the queue's front
        somewhere in the middle of the new array and its order scrambled, so we walk the
        elements in logical order (front to back) and write them from index 0 of the new
        buffer. That "unrolls" the ring; afterwards head is 0 again.
        """
        old = self._buffer
        new_capacity = len(old) * 2
        new_buffer = [0] * new_capacity
        # i is the position in the NEW buffer, so it is also the logical distance from the
        # front of the queue; (head + i) % len(old) maps that back onto the old layout.
        for i in range(self._size):
            new_buffer[i] = old[(self._head + i) % len(old)]
        self._buffer = new_buffer
        self._head = 0

    # endregion core

    def is_empty(self) -> bool:
        """Whether the queue is empty. O(1)."""
        # Compared against 0 rather than against the capacity: a ring buffer is allowed to
        # have plenty of free slots and still be empty.
        return self._size == 0

    def size(self) -> int:
        """How many elements the queue holds right now. O(1)."""
        return self._size

    def __len__(self) -> int:
        """Make len(queue) work. Implementing this magic method lets you write len(q) directly."""
        return self._size
