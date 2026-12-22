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
        s.Push(1);
        s.Push(2);
        s.Push(3);

        int top = s.Peek(); // 3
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
        Assert.Equal(1, s.Count);
    }

    [Fact]
    public void WorksForAnyType()
    {
        var s = new Stack<string>();
        s.Push("a");
        s.Push("b");
        Assert.Equal("b", s.Pop());
        Assert.Equal(1, s.Count);
    }
}
