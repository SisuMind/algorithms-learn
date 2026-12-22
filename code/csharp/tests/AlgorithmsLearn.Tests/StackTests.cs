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
        // Push 1, 2, 3 one after another. The top of the stack is the 3 that went in last.
        s.Push(1);
        s.Push(2);
        s.Push(3);

        // Peek only looks and does not modify anything, so the top is still 3.
        int top = s.Peek(); // 3

        // Pop takes the top off and returns it. The order is exactly the reverse of Push: 3, 2, 1.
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
        // Pop / Peek on an empty stack must throw rather than return garbage.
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
        Assert.Equal(1, s.Count); // the element is still there
        Assert.Equal(7, s.Pop()); // only now is it actually taken off
    }

    [Fact]
    public void WorksForAnyType()
    {
        // Generics: the very same code can hold strings.
        var s = new Stack<string>();
        s.Push("a");
        s.Push("b");
        Assert.Equal("b", s.Pop());
        Assert.Equal(1, s.Count);
    }
}
