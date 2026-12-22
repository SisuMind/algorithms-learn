"""单向链表（Singly Linked List）：每个节点存一个值，外加指向下一个节点的引用。

和数组的区别：
- 数组的元素在内存里紧挨着，所以能用「首地址 + 下标 × 元素大小」一步算出地址，
  也就是 O(1) 随机访问。代价是中间插入/删除要搬动后面的所有元素。
- 链表的节点散落在堆上各处，只能从 head 出发顺着 next 一个一个走，
  所以按下标访问是 O(n)。换来的是插入/删除只改指针，不用搬元素。

本实现是「单向」链表：每个节点只指向后一个，没有指向前一个的指针。
"""

from __future__ import annotations

from collections.abc import Iterator


# region type
class Node:
    """链表节点：一个值 + 指向下一个节点的引用（末尾节点指向 None）。"""

    # __slots__ 告诉 Python「这个类只有这两个属性」，于是实例不再需要
    # 一个存属性名的字典，每个节点能省下几十字节。链表节点数量通常很多，
    # 这点优化很实在。代价是不能再随便给实例添加新属性。
    __slots__ = ("value", "next")

    def __init__(self, value: int) -> None:
        self.value = value
        # 刚创建的节点后面还没有东西，所以指向 None。
        self.next: Node | None = None


class LinkedList:
    """单向链表：只持有头指针，长度单独计数。"""

    def __init__(self) -> None:
        # 空链表的 head 就是 None——Python 没有空指针，用 None 表示「没有」。
        self._head: Node | None = None
        # 单独存长度，而不是每次遍历去数，这样 len() 是 O(1)。
        # 代价是每次增删都要记得同步更新它，忘了就出 bug。
        self._len = 0


# endregion type

    # region core
    def push_front(self, value: int) -> None:
        """头插：让新节点指向原来的头，再把头指针移过去。O(1)。

        整个操作只改两个指针，不碰其他节点，所以和链表有多长无关。
        """
        node = Node(value)
        # 第一步：新节点指向原来的头节点（空链表时就是 None）。
        node.next = self._head
        # 第二步：头指针移到新节点上。
        # 顺序不能反——先改 self._head 就找不到原来的第一个节点了。
        self._head = node
        self._len += 1

    def pop_front(self) -> int:
        """头删：弹出并返回头节点的值。O(1)。空链表抛 IndexError。"""
        if self._head is None:
            raise IndexError("pop from empty list")
        # 先把要返回的节点抓在手里。
        node = self._head
        # 头指针往后挪一格，原来的头节点就脱离链表了。
        self._head = node.next
        self._len -= 1
        # Python 有垃圾回收，脱离链表的节点没人引用了会被自动回收，
        # 不需要像 C 那样手动 free。
        return node.value

    def reverse(self) -> None:
        """原地反转：一趟遍历改写 next 指针。O(n) 时间、O(1) 额外空间。

        思路：遍历链表，把每个节点的 next 指针「掉头」指向它的前驱。
        """
        prev: Node | None = None
        curr = self._head
        while curr is not None:
            # 这一行最关键：改 curr.next 之前必须先把原来的后继存下来，
            # 否则指针一改，后面的节点就再也找不到了。
            nxt = curr.next
            curr.next = prev  # 掉头
            prev = curr  # prev 往前挪
            curr = nxt  # curr 往前挪
        # 循环结束时 curr 是 None，prev 停在原来的尾巴上——它就是新链表的头。
        self._head = prev

    # endregion core

    def find(self, value: int) -> int:
        """返回第一个等于 value 的节点的下标，找不到返回 -1。O(n)。

        链表没有下标访问，要找第 k 个元素只能从头走 k 步，所以查找必然是线性的。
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
        """让链表可以被 for 循环遍历，逐个产出节点的值。

        这里用 yield 写生成器：每次循环才走到下一个节点，
        不需要先把所有值拷进一个列表。
        """
        curr = self._head
        while curr is not None:
            yield curr.value
            curr = curr.next
