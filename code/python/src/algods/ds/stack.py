"""栈（Stack）：后进先出（LIFO，Last In First Out）的线性数据结构。

「后进先出」的意思是：最后放进去的元素，最先被拿出来。
想象一摞盘子——你只能把新盘子放在最上面，也只能从最上面拿走。

本实现用 Python 内置的 list 作为底层存储。
约定「栈顶」对应列表的末尾（而不是开头），因为 list 末尾的 append / pop 是 O(1)，
而开头的 insert(0, x) / pop(0) 是 O(n)，要把所有元素搬一遍。
"""

# 让类型标注延后求值（PEP 563）。这样在类的方法里可以直接写 Stack，
# 不必写成 "Stack" 这种字符串形式。
from __future__ import annotations


# region type
class Stack:
    """栈：只在「栈顶」这一端进行插入和删除。"""

    def __init__(self) -> None:
        # 名字前面的下划线是 Python 的命名约定，表示「这是内部属性，外面别直接改」。
        # 类型标注 list[int] 只是给人和工具看的提示，Python 运行时不检查它。
        self._items: list[int] = []


# endregion type

    # region core
    def push(self, item: int) -> None:
        """入栈：把元素放到栈顶。均摊时间复杂度 O(1)。

        为什么是「均摊」而不是「恒定」？list.append 绝大多数时候确实是 O(1)，
        但当底层数组装满时，它要申请一块更大的内存并把所有元素拷过去，
        那一次操作是 O(n)。好消息是扩容是翻倍进行的，
        所以连续 n 次 push 的总代价是 O(n)，平摊到每次仍是 O(1)。
        """
        self._items.append(item)

    def pop(self) -> int:
        """出栈：弹出并返回栈顶元素。O(1)。栈空时抛 IndexError。

        必须先判空。空列表调用 list.pop() 虽然也会抛 IndexError，
        但信息是 "pop from empty list"，看不出是哪个栈出的问题。
        这里主动抛一个信息更清楚的异常。
        """
        if self.is_empty():
            raise IndexError("pop from empty stack")
        return self._items.pop()

    def peek(self) -> int:
        """查看栈顶但不出栈。O(1)。栈空时抛 IndexError。

        和 pop 的区别：peek 只看不动，栈的长度不变。
        """
        if self.is_empty():
            raise IndexError("peek from empty stack")
        # _items[-1] 取列表最后一个元素，也就是栈顶。
        return self._items[-1]

    # endregion core

    def is_empty(self) -> bool:
        """判断栈是否为空。O(1)。"""
        # 空列表在布尔判断里是 False，所以 not self._items 等价于「长度是否为 0」。
        return not self._items

    def __len__(self) -> int:
        """让 len(栈) 可用。实现了这个魔法方法，就能直接写 len(s)。"""
        return len(self._items)
