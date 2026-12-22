"""单向链表（Singly Linked List）的用法示例与测试。

注意「头插」的顺序效果：每次都插在最前面，所以链表顺序和插入顺序相反。
依次 push_front(1)(2)(3) 得到的是 3 → 2 → 1。
"""

from algods.ds.linked_list import LinkedList


def test_push_pop_front() -> None:
    lst = LinkedList()

    # region usage
    # 头插三次。头指针始终指向最新插入的节点，所以链表是 3 → 2 → 1。
    lst.push_front(1)
    lst.push_front(2)
    lst.push_front(3)

    # 弹出头节点，返回 3。剩下 2 → 1。
    assert lst.pop_front() == 3

    # 原地反转：2 → 1 变成 1 → 2。
    lst.reverse()
    # endregion usage

    assert len(lst) == 2
    assert list(lst) == [1, 2]
    assert lst.find(1) == 0
    assert lst.find(2) == 1
    assert lst.find(99) == -1  # 不存在的值返回 -1

    assert lst.pop_front() == 1
    assert lst.pop_front() == 2
    assert lst.is_empty()


def test_reverse_empty_and_single() -> None:
    """空链表和只有一个节点的链表，反转都应该是安全的空操作。"""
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
        pass  # 预期行为
    else:  # pragma: no cover - 走到这里说明实现有误
        raise AssertionError("expected IndexError")


def test_iteration_follows_links() -> None:
    """__iter__ 必须顺着 next 指针走，不能走捷径。"""
    lst = LinkedList()
    for v in (10, 20, 30):
        lst.push_front(v)

    # 头插三次：30 → 20 → 10
    assert list(lst) == [30, 20, 10]
    assert len(lst) == 3

    lst.reverse()
    assert list(lst) == [10, 20, 30]
