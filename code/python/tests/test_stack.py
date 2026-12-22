"""栈（Stack）：后进先出（LIFO）的线性数据结构。

用 Python list 实现的栈，栈顶对应列表末尾。
"""

from algods.ds.stack import Stack


def test_lifo_order() -> None:
    s = Stack()

    # region usage
    s.push(1)
    s.push(2)
    s.push(3)

    assert s.peek() == 3
    assert s.pop() == 3
    assert s.pop() == 2
    assert s.pop() == 1
    # endregion usage

    assert s.is_empty()
    assert len(s) == 0


def test_pop_on_empty_raises() -> None:
    s = Stack()
    try:
        s.pop()
    except IndexError:
        pass
    else:  # pragma: no cover - 走这里说明实现有误
        raise AssertionError("expected IndexError")


def test_peek_does_not_remove() -> None:
    s = Stack()
    s.push(7)
    assert s.peek() == 7
    assert len(s) == 1
