using System;

namespace AlgorithmsLearn;

#region type
/// <summary>
/// Queue: a linear data structure with first-in, first-out (FIFO) ordering.
///
/// "First in, first out" means the element put in first is the first one taken out.
/// Picture the queue at a shop counter — newcomers join at the back, and the person at the
/// front is served and leaves first.
///
/// The underlying storage is a ring buffer: a fixed-length array plus the index of the
/// front element and a count of live slots. Nothing is ever shifted, so Enqueue and
/// Dequeue are both O(1).
/// </summary>
public class Queue<T>
{
    // The capacity the array starts with. Not 1, because growing is expensive and a queue
    // that grows on every other Enqueue would defeat the point of an amortized O(1).
    private const int InitialCapacity = 8;

    // Length of this array is the capacity; only _count slots starting at _head are live.
    // It cannot be readonly, because Grow replaces it with a bigger array.
    private T[] _buffer;

    // Index of the front element, i.e. what Dequeue returns next.
    private int _head;

    // How many slots are currently in use.
    private int _count;

    public Queue()
    {
        _buffer = new T[InitialCapacity];
        _head = 0;
        _count = 0;
    }
#endregion type

    #region core
    /// <summary>
    /// Enqueue: add a value at the back of the queue. Amortized O(1).
    ///
    /// Most calls write a single slot. Only when the array is full does it allocate a bigger
    /// one and copy every live element across, and that single call is O(n). But growth
    /// doubles the capacity, so n enqueues in a row copy about 2n elements in total, which
    /// averages out to O(1) per enqueue — that is what "amortized" means.
    /// </summary>
    public void Enqueue(T value)
    {
        // Grow only when every slot is taken. The test is against the capacity, not against
        // "head is at the end": a ring buffer is full when all slots are in use, wherever
        // head happens to be pointing.
        if (_count == _buffer.Length)
        {
            Grow();
        }

        // The back index is where the next element goes. The modulo is what makes this a
        // ring: once it runs past the end of the array it wraps to the start, reusing the
        // slots that earlier dequeues freed.
        int back = (_head + _count) % _buffer.Length;
        _buffer[back] = value;

        // Bump the counter last, so nothing ever sees a count that includes an unwritten slot.
        _count++;
    }

    /// <summary>
    /// Dequeue: remove and return the front element. O(1). Throws InvalidOperationException when empty.
    ///
    /// The emptiness check has to come first, otherwise we would hand back a slot holding
    /// stale data from an earlier round of the ring.
    /// </summary>
    public T Dequeue()
    {
        if (_count == 0)
        {
            throw new InvalidOperationException("dequeue from empty queue");
        }

        T value = _buffer[_head];

        // This is the whole trick: instead of shifting every remaining element down by one
        // (O(n)), we only move the head index forward, and the modulo wraps it back to 0
        // when it falls off the end of the array.
        _head = (_head + 1) % _buffer.Length;
        _count--;
        return value;
    }

    /// <summary>
    /// Look at the front element without removing it. O(1). Throws InvalidOperationException when empty.
    ///
    /// Difference from Dequeue: Front only reads, so head does not move and the length of
    /// the queue is unchanged.
    /// </summary>
    public T Front()
    {
        if (_count == 0)
        {
            throw new InvalidOperationException("front on empty queue");
        }

        return _buffer[_head];
    }

    /// <summary>
    /// Replace the array with one twice as big. O(n), but it happens rarely.
    ///
    /// Growing a ring buffer is not the same as growing a plain dynamic array. A plain
    /// dynamic array always starts at index 0 and can be copied straight across. A ring
    /// buffer may be split into two runs — one from head to the end, one from 0 to head - 1
    /// — and copying that layout as-is would leave the front of the queue in the middle of
    /// the new array. So we walk the elements in logical order (front to back) and write
    /// them from index 0, which "unrolls" the ring; head becomes 0 again.
    /// </summary>
    private void Grow()
    {
        // Never zero: the constructor allocates InitialCapacity slots and only Grow changes
        // the capacity, so the modulo below can never divide by zero.
        int oldCapacity = _buffer.Length;
        T[] bigger = new T[oldCapacity * 2];

        // i is the position in the NEW array, so it is also the logical distance from the
        // front; (head + i) % oldCapacity maps that back onto the old layout.
        for (int i = 0; i &lt; _count; i++)
        {
            bigger[i] = _buffer[(_head + i) % oldCapacity];
        }

        _buffer = bigger;
        _head = 0;
    }
    #endregion core

    // Compared with 0 rather than with the capacity: a ring buffer may have plenty of free
    // slots and still be empty.
    public bool IsEmpty => _count == 0;

    public int Count => _count;
}
