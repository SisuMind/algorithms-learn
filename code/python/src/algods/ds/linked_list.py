"""单向链表（Singly Linked List）：每个节点存一个值，外加指向下一个节点的引用。

与数组不同，链表的元素在内存里不要求连续，所以插入和删除不需要搬动其他元素；
代价是没法用下标 O(1) 随机访问——想拿第 k 个元素，必须从头走 k 步。
"""

from __future__ import annotations

from collections.abc import Iterator


# region type
class Node:
    """链表节点：一个值 + 指向下一个节点的引用（末尾节点指向 None）。"""

    __slots__ = ("value", "next")

    def __init__(self, value: int) -> None:
        self.value = value
        self.next: Node | None = None


class LinkedList:
    """单向链表：只持有头指针，长度单独计数。"""

    def __init__(self) -> None:
        self._head: Node | None = None
        self._len = 0


# endregion type

    # region core
    def push_front(self, value: int) -> None:
        """头插：让新节点指向原来的头，再把头指针移过去，O(1)。"""
        node = Node(value)
        node.next = self._head
        self._head = node
        self._len += 1

    def pop_front(self) -> int:
        """头删：弹出并返回头节点的值，O(1)。空链表抛 IndexError。"""
        if self._head is None:
            raise IndexError("pop from empty list")
        node = self._head
        self._head = node.next
        self._len -= 1
        return node.value

    def reverse(self) -> None:
        """原地反转：一趟遍历改写 next 指针，O(n) 时间、O(1) 额外空间。"""
        prev: Node | None = None
        curr = self._head
        while curr is not None:
            nxt = curr.next
            curr.next = prev
            prev = curr
            curr = nxt
        self._head = prev

    # endregion core

    def find(self, value: int) -> int:
        """返回第一个等于 value 的节点的下标，找不到返回 -1，O(n)。"""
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
        curr = self._head
        while curr is not None:
            yield curr.value
            curr = curr.next
