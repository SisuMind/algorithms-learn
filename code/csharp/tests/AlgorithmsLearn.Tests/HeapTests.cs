using System;
using Xunit;

namespace AlgorithmsLearn.Tests;

public class HeapTests
{
    [Fact]
    public void DrainsInAscendingOrder()
    {
        #region usage
        var heap = new Heap();
        heap.Push(5);
        heap.Push(2);
        heap.Push(9);
        heap.Push(1);
        heap.Push(5);

        int first = heap.Pop(); // smallest
        int peek = heap.Peek(); // next smallest, without removing it
        #endregion usage

        Assert.Equal(1, first);
        Assert.Equal(2, peek);

        // Draining the whole heap is the strongest check that the heap
        // property actually holds: every Pop must return the current minimum.
        var drained = new System.Collections.Generic.List<int> { first };
        while (!heap.IsEmpty)
        {
            drained.Add(heap.Pop());
        }
        Assert.Equal(new[] { 1, 2, 5, 5, 9 }, drained);
        Assert.Equal(0, heap.Count);
    }

    [Fact]
    public void HandlesDuplicatesAndNegatives()
    {
        var heap = new Heap();
        int[] values = { -3, 7, -3, 0, 7, 1 };
        foreach (int v in values)
        {
            heap.Push(v);
        }

        var drained = new System.Collections.Generic.List<int>();
        while (!heap.IsEmpty)
        {
            drained.Add(heap.Pop());
        }
        Assert.Equal(new[] { -3, -3, 0, 1, 7, 7 }, drained);
    }

    [Fact]
    public void EmptyHeapThrows()
    {
        var heap = new Heap();
        Assert.True(heap.IsEmpty);
        Assert.Throws<InvalidOperationException>(() => heap.Pop());
        Assert.Throws<InvalidOperationException>(() => heap.Peek());
    }
}
