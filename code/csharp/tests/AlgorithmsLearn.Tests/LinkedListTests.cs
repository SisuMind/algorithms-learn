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
        // Push at the front three times. The head pointer always points at the node inserted most recently, so the list reads 3 -> 2 -> 1.
        list.PushFront(1);
        list.PushFront(2);
        list.PushFront(3);

        // Pop the head node: v gets 3, and the list is left as 2 -> 1.
        int v = list.PopFront(); // 3

        // Reverse in place: 2 -> 1 becomes 1 -> 2.
        list.Reverse();
        #endregion usage

        Assert.Equal(3, v);
        Assert.Equal(2, list.Count);
        Assert.Equal(0, list.Find(1));
        Assert.Equal(1, list.Find(2));
        Assert.Equal(-1, list.Find(99)); // not found, so -1

        Assert.Equal(1, list.PopFront());
        Assert.Equal(2, list.PopFront());
        Assert.Throws<InvalidOperationException>(() => list.PopFront());
        Assert.True(list.IsEmpty);
    }

    [Fact]
    public void ReverseEmptyAndSingle()
    {
        // Reversing an empty list and a single-node list should both be safe no-ops.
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
        // Generics: the very same code can hold strings.
        var names = new LinkedList<string>();
        names.PushFront("a");
        names.PushFront("b");
        names.Reverse(); // b -> a is reversed into a -> b
        Assert.Equal("a", names.PopFront());
        Assert.Equal(1, names.Count);
    }
}
