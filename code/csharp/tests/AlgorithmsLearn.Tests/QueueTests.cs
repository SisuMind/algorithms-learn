using System;
using Xunit;

namespace AlgorithmsLearn.Tests;

public class QueueTests
{
    [Fact]
    public void FifoOrder()
    {
        var q = new Queue<int>();

        #region usage
        // Enqueue 1, 2, 3 one after another. The front of the queue is the 1 that went in first.
        q.Enqueue(1);
        q.Enqueue(2);
        q.Enqueue(3);

        // Front only looks and does not modify anything, so the front is still 1.
        int front = q.Front(); // 1

        // Dequeue takes the front off and returns it, in exactly the Enqueue order: 1, 2, 3.
        int v = q.Dequeue();  // 1
        v = q.Dequeue();      // 2
        v = q.Dequeue();      // 3
        #endregion usage

        Assert.Equal(1, front);
        Assert.Equal(3, v);
        Assert.True(q.IsEmpty);
        Assert.Equal(0, q.Count);
    }

    [Fact]
    public void DequeueOnEmptyThrows()
    {
        // Dequeue / Front on an empty queue must throw rather than return garbage.
        var q = new Queue<int>();
        Assert.Throws<InvalidOperationException>(() => q.Dequeue());
        Assert.Throws<InvalidOperationException>(() => q.Front());
    }

    [Fact]
    public void FrontDoesNotRemove()
    {
        var q = new Queue<int>();
        q.Enqueue(7);
        Assert.Equal(7, q.Front());
        Assert.Equal(1, q.Count); // the element is still there
        Assert.Equal(7, q.Dequeue()); // only now is it actually taken off
    }

    [Fact]
    public void WrapsAround()
    {
        // head must wrap past the end of the array and reuse the slots freed earlier.
        var q = new Queue<int>();

        // The array starts with 8 slots. Enqueueing 5 and dequeueing 5 moves head to index 5
        // while leaving every slot behind it free.
        for (int value = 0; value < 5; value++)
        {
            q.Enqueue(value);
        }

        for (int expected = 0; expected < 5; expected++)
        {
            Assert.Equal(expected, q.Dequeue());
        }

        Assert.True(q.IsEmpty);

        // The next 5 enqueues write at indices 5, 6, 7 and then wrap to 0, 1. A wrong modulo
        // would walk off the end of the array or overwrite elements that are still live.
        for (int value = 100; value < 105; value++)
        {
            q.Enqueue(value);
        }

        Assert.Equal(5, q.Count);
        for (int expected = 100; expected < 105; expected++)
        {
            Assert.Equal(expected, q.Dequeue());
        }

        Assert.True(q.IsEmpty);
    }

    [Fact]
    public void GrowsWhenFull()
    {
        // Filling the queue forces the array to double, and the order must survive the unrolling.
        var q = new Queue<int>();

        // Shift head away from index 0 first, so growth has to unroll a wrapped array rather
        // than the trivial case where everything already starts at index 0.
        q.Enqueue(-1);
        q.Enqueue(-2);
        Assert.Equal(-1, q.Dequeue());
        Assert.Equal(-2, q.Dequeue());

        // 100 elements need 8 -> 16 -> 32 -> 64 -> 128, so at least four grows happen.
        for (int value = 0; value < 100; value++)
        {
            q.Enqueue(value);
        }

        Assert.Equal(100, q.Count);

        // First in, first out: the dequeue order has to be 0, 1, ..., 99.
        for (int expected = 0; expected < 100; expected++)
        {
            Assert.Equal(expected, q.Dequeue());
        }

        Assert.True(q.IsEmpty);
    }

    [Fact]
    public void WorksForAnyType()
    {
        // Generics: the very same code can hold strings.
        var q = new Queue<string>();
        q.Enqueue("a");
        q.Enqueue("b");
        Assert.Equal("a", q.Front());
        Assert.Equal("a", q.Dequeue());
        Assert.Equal(1, q.Count);
    }
}
