"""Singly Linked List: each node stores a value plus a reference to the next node.

Differences from an array:
- Array elements sit next to each other in memory, so the address can be computed in one step as
  "base address + index x element size", giving O(1) random access — at the price of moving every later element on a middle insert / delete.
- Linked list nodes are scattered all over the heap, so the only way forward is to start at head
  and follow next one at a time, making indexed access O(n) — in exchange for insert / delete only touching pointers and never moving elements.

This implementation is "singly" linked: each node points only forward, with no pointer to the previous node.
"""

from __future__ import annotations

from collections.abc import Iterator


# region type
class Node:
    """A list node: a value plus a reference to the next node (the last node points to None)."""

    # __slots__ tells Python "this class has exactly these two attributes", so an instance no
    # longer needs a dict to hold attribute names, which saves tens of bytes per node. Lists
    # tend to hold a lot of nodes, so this optimization is well worth it. The cost is that you can no longer add new attributes freely.
    __slots__ = ("value", "next")

    def __init__(self, value: int) -> None:
        self.value = value
        # A freshly created node has nothing behind it yet, so it points to None.
        self.next: Node | None = None


class LinkedList:
    """Singly linked list: holds only the head pointer, with the length counted separately."""

    def __init__(self) -> None:
        # The head of an empty list is None — Python has no null pointer, None stands for "nothing".
        self._head: Node | None = None
        # Store the length separately instead of counting by walking the list, so len() is O(1).
        # The cost is that every insert / delete must remember to update it — forget once and you get a bug.
        self._len = 0


# endregion type

    # region core
    def push_front(self, value: int) -> None:
        """Push at the front: point the new node at the old head, then move the head pointer over. O(1).

        The whole operation changes only two pointers and touches no other node, so it does not matter how long the list is.
        """
        node = Node(value)
        # Step 1: the new node points at the old head node (None for an empty list).
        node.next = self._head
        # Step 2: move the head pointer onto the new node.
        # The order cannot be reversed — set self._head first and the original first node is lost.
        self._head = node
        self._len += 1

    def pop_front(self) -> int:
        """Pop from the front: remove and return the head node's value. O(1). Raises IndexError on an empty list."""
        if self._head is None:
            raise IndexError("pop from empty list")
        # Grab the node we are about to return first.
        node = self._head
        # Move the head pointer one step forward; the old head node is now detached from the list.
        self._head = node.next
        self._len -= 1
        # Python has garbage collection, so a node detached from the list with no references
        # left is reclaimed automatically — no manual free as in C.
        return node.value

    def reverse(self) -> None:
        """Reverse in place: one pass rewriting the next pointers. O(n) time, O(1) extra space.

        Idea: walk the list and turn each node's next pointer around to point at its predecessor.
        """
        prev: Node | None = None
        curr = self._head
        while curr is not None:
            # This line is the critical one: before changing curr.next you must save the original
            # successor, otherwise the moment the pointer changes the rest of the list is unreachable.
            nxt = curr.next
            curr.next = prev  # turn it around
            prev = curr  # prev moves forward
            curr = nxt  # curr moves forward
        # When the loop ends curr is None and prev rests on the old tail — which is the head of the new list.
        self._head = prev

    # endregion core

    def find(self, value: int) -> int:
        """Return the index of the first node equal to value, or -1 if there is none. O(n).

        A linked list has no indexed access: to reach the k-th element you can only walk k steps from the head, so searching is necessarily linear.
        """
        index = 0
        curr = self._head
        while curr is not None:
            if curr.value == value:
                return index
            curr = curr.next
            index += 1
        return -1

    def is_empty(self) -> bool:
        return self._head is None

    def __len__(self) -> int:
        return self._len

    def __iter__(self) -> Iterator[int]:
        """Make the list walkable by a for loop, yielding the value of one node at a time.

        This is written as a generator with yield: each turn of the loop only walks one node
        further, so there is no need to copy every value into a list first.
        """
        curr = self._head
        while curr is not None:
            yield curr.value
            curr = curr.next
