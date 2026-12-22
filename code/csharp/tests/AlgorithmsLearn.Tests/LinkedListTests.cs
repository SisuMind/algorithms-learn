using System;
using Xunit;

namespace AlgorithmsLearn.Tests;

public class LinkedListTests
{
    [Fact]
    public void PushAndPopFront()
    {
        var list = new LinkedList<int>();

        #region usage
        list.PushFront(1);
        list.PushFront(2);
        list.PushFront(3); // 头插：3 -> 2 -> 1

        int v = list.PopFront(); // 3，剩 2 -> 1

        list.Reverse(); // 反转：1 -> 2
        #endregion usage

        Assert.Equal(3, v);
        Assert.Equal(2, list.Count);
        Assert.Equal(0, list.Find(1));
        Assert.Equal(1, list.Find(2));
        Assert.Equal(-1, list.Find(99));

        Assert.Equal(1, list.PopFront());
        Assert.Equal(2, list.PopFront());
        Assert.Throws<InvalidOperationException>(() => list.PopFront());
        Assert.True(list.IsEmpty);
    }

    [Fact]
    public void ReverseEmptyAndSingle()
    {
        var empty = new LinkedList<int>();
        empty.Reverse();
        Assert.True(empty.IsEmpty);

        var single = new LinkedList<int>();
        single.PushFront(7);
        single.Reverse();
        Assert.Equal(1, single.Count);
        Assert.Equal(0, single.Find(7));
    }

    [Fact]
    public void WorksForAnyType()
    {
        var names = new LinkedList<string>();
        names.PushFront("a");
        names.PushFront("b");
        names.Reverse(); // b -> a 反转成 a -> b
        Assert.Equal("a", names.PopFront());
        Assert.Equal(1, names.Count);
    }
}
