"""单向链表（Singly Linked List）。

头插法会让链表顺序和插入顺序相反，所以 push_front(1)(2)(3) 之后是 3 → 2 → 1。
"""

from algods.ds.linked_list import LinkedList


def test_push_pop_front() -> None:
    lst = LinkedList()

    # region usage
    lst.push_front(1)
    lst.push_front(2)
    lst.push_front(3)  # 头插：3 → 2 → 1

    assert lst.pop_front() == 3  # 剩 2 → 1

    lst.reverse()  # 反转：1 → 2
    # endregion usage

    assert len(lst) == 2
    assert list(lst) == [1, 2]
    assert lst.find(1) == 0
    assert lst.find(2) == 1
    assert lst.find(99) == -1

    assert lst.pop_front() == 1
    assert lst.pop_front() == 2
    assert lst.is_empty()


def test_reverse_empty_and_single() -> None:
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
        pass
    else:  # pragma: no cover - 走这里说明实现有误
        raise AssertionError("expected IndexError")


def test_iteration_follows_links() -> None:
    lst = LinkedList()
    for v in (10, 20, 30):
        lst.push_front(v)

    # 头插三次：30 → 20 → 10
    assert list(lst) == [30, 20, 10]
    assert len(lst) == 3

    lst.reverse()
    assert list(lst) == [10, 20, 30]
