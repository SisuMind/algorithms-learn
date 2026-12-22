"""栈（Stack）：后进先出（LIFO）的线性数据结构。

本实现用 Python 内置 list 作为底层存储，栈顶对应列表末尾。
"""

from __future__ import annotations


# region type
class Stack:
    """栈：只在栈顶一端进行插入和删除。"""

    def __init__(self) -> None:
        self._items: list[int] = []


# endregion type

    # region core
    def push(self, item: int) -> None:
        """入栈：把元素放到栈顶，均摊 O(1)。"""
        self._items.append(item)

    def pop(self) -> int:
        """出栈：弹出并返回栈顶元素，O(1)。栈空时抛 IndexError。"""
        if self.is_empty():
            raise IndexError("pop from empty stack")
        return self._items.pop()

    def peek(self) -> int:
        """查看栈顶但不出栈，O(1)。栈空时抛 IndexError。"""
        if self.is_empty():
            raise IndexError("peek from empty stack")
        return self._items[-1]

    # endregion core

    def is_empty(self) -> bool:
        """判断栈是否为空，O(1)。"""
        return not self._items

    def __len__(self) -> int:
        return len(self._items)
