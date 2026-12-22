"""栈（Stack）的用法示例与测试。

栈最重要的性质是「后进先出」：先 push 的元素，最后才会被 pop 出来。
"""

from algods.ds.stack import Stack


def test_lifo_order() -> None:
    s = Stack()

    # region usage
    # 依次入栈 1、2、3。栈顶是最后放进去的 3。
    s.push(1)
    s.push(2)
    s.push(3)

    # peek 只看不动，所以栈顶还是 3。
    assert s.peek() == 3

    # pop 把栈顶拿出来并返回。顺序正好和 push 相反：3、2、1。
    assert s.pop() == 3
    assert s.pop() == 2
    assert s.pop() == 1
    # endregion usage

    # 三个元素都弹完了，栈应当为空。
    assert s.is_empty()
    assert len(s) == 0


def test_pop_on_empty_raises() -> None:
    """对空栈 pop / peek 必须抛 IndexError，而不是返回垃圾值。"""
    s = Stack()
    try:
        s.pop()
    except IndexError:
        pass  # 预期行为
    else:  # pragma: no cover - 走到这里说明实现有误
        raise AssertionError("expected IndexError")

    try:
        s.peek()
    except IndexError:
        pass
    else:  # pragma: no cover
        raise AssertionError("expected IndexError")


def test_peek_does_not_remove() -> None:
    """peek 是「只读」的，不能改变栈的长度。"""
    s = Stack()
    s.push(7)
    assert s.peek() == 7
    assert len(s) == 1  # 元素还在
    assert s.pop() == 7  # 这时才真的被拿走
