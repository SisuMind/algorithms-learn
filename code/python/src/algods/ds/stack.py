"""Stack: a linear data structure with Last In First Out (LIFO) ordering.

"Last in, first out" means the element put in last is the first one taken out.
Picture a pile of plates — you can only put a new plate on top, and only take one off the top.

This implementation uses Python's built-in list as the backing storage.
The "top" of the stack is the END of the list (not the front), because append / pop at the end are O(1),
while insert(0, x) / pop(0) at the front are O(n) — every element has to be shifted over.
"""

# Defer evaluation of type annotations (PEP 563). This way methods inside the class can write
# Stack directly instead of the string form "Stack".
from __future__ import annotations


# region type
class Stack:
    """Stack: insertion and deletion happen only at the "top" end."""

    def __init__(self) -> None:
        # The leading underscore is a Python naming convention meaning "this is an internal
        # attribute, do not modify it from outside". The list[int] annotation is only a hint for humans and tools; Python does not check it at runtime.
        self._items: list[int] = []


# endregion type

    # region core
    def push(self, item: int) -> None:
        """Push: put an item on top of the stack. Amortized time complexity O(1).

        Why "amortized" and not "constant"? list.append really is O(1) almost every time, but when
        the underlying array is full it has to request a bigger block of memory and copy every
        element over, and that single operation is O(n). The good news is that growth doubles
        each time, so n consecutive pushes cost O(n) in total, which still averages out to O(1) per push.
        """
        self._items.append(item)

    def pop(self) -> int:
        """Pop: remove and return the top item. O(1). Raises IndexError when the stack is empty.

        The emptiness check must come first. Calling list.pop() on an empty list does raise
        IndexError too, but its message is "pop from empty list", which does not say which
        stack went wrong. Raising our own exception here gives a clearer message.
        """
        if self.is_empty():
            raise IndexError("pop from empty stack")
        return self._items.pop()

    def peek(self) -> int:
        """Look at the top without popping it. O(1). Raises IndexError when the stack is empty.

        Difference from pop: peek only looks and does not touch anything, so the stack length is unchanged.
        """
        if self.is_empty():
            raise IndexError("peek from empty stack")
        # _items[-1] reads the last element of the list, which is the top of the stack.
        return self._items[-1]

    # endregion core

    def is_empty(self) -> bool:
        """Whether the stack is empty. O(1)."""
        # An empty list is falsy, so not self._items is equivalent to "is the length 0".
        return not self._items

    def __len__(self) -> int:
        """Make len(stack) work. Implementing this magic method lets you write len(s) directly."""
        return len(self._items)
