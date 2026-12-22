using System;
using Xunit;

namespace AlgorithmsLearn.Tests;

public class StackTests
{
    [Fact]
    public void LifoOrder()
    {
        var s = new Stack<int>();

        #region usage
        // 依次入栈 1、2、3。栈顶是最后放进去的 3。
        s.Push(1);
        s.Push(2);
        s.Push(3);

        // Peek 只看不动，所以栈顶还是 3。
        int top = s.Peek(); // 3

        // Pop 把栈顶拿出来并返回。顺序正好和 Push 相反：3、2、1。
        int v = s.Pop();    // 3
        v = s.Pop();        // 2
        v = s.Pop();        // 1
        #endregion usage

        Assert.Equal(3, top);
        Assert.Equal(1, v);
        Assert.True(s.IsEmpty);
        Assert.Equal(0, s.Count);
    }

    [Fact]
    public void PopOnEmptyThrows()
    {
        // 空栈上 Pop / Peek 必须抛异常，而不是返回垃圾值。
        var s = new Stack<int>();
        Assert.Throws<InvalidOperationException>(() => s.Pop());
        Assert.Throws<InvalidOperationException>(() => s.Peek());
    }

    [Fact]
    public void PeekDoesNotRemove()
    {
        var s = new Stack<int>();
        s.Push(7);
        Assert.Equal(7, s.Peek());
        Assert.Equal(1, s.Count); // 元素还在
        Assert.Equal(7, s.Pop()); // 这时才真的被拿走
    }

    [Fact]
    public void WorksForAnyType()
    {
        // 泛型：同一份代码可以存 string。
        var s = new Stack<string>();
        s.Push("a");
        s.Push("b");
        Assert.Equal("b", s.Pop());
        Assert.Equal(1, s.Count);
    }
}
