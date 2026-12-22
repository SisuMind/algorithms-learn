using System;
using System.Collections.Generic;

namespace AlgorithmsLearn;

#region type
/// <summary>
/// Stack: a linear data structure with last-in, first-out (LIFO) ordering.
///
/// "Last in, first out" means the element put in last is the first one taken out.
/// Picture a pile of plates — you can only place a new plate on top, and only take one from the top.
///
/// The underlying storage here is List&lt;T&gt; (a dynamic array); the top of the stack is the end of the list.
/// </summary>
public class Stack<T>
{
    private readonly List<T> _items = new();
#endregion type

    #region core
    /// <summary>
    /// Push: put an element on top of the stack. Amortized O(1).
    ///
    /// List.Add is O(1) almost every time; only when the backing storage is full and must grow does every
    /// element get copied across, and that single call is O(n). But growth doubles the capacity, so n pushes
    /// in a row cost O(n) in total, which averages out to O(1) per push — that is what "amortized" means.
    /// </summary>
    public void Push(T value) => _items.Add(value);

    /// <summary>
    /// Pop: remove and return the top element. O(1). Throws InvalidOperationException when empty.
    ///
    /// The emptiness check has to come first. Indexing an empty list throws ArgumentOutOfRangeException,
    /// whose message gives no hint that a stack was involved, so we throw a clearer exception ourselves.
    /// </summary>
    public T Pop()
    {
        if (_items.Count == 0)
        {
            throw new InvalidOperationException("pop from empty stack");
        }

        T top = _items[^1];              // [^1] is "the first one counted from the end", i.e. the top
        _items.RemoveAt(_items.Count - 1); // then take it off
        return top;
    }

    /// <summary>
    /// Look at the top without popping. O(1). Throws InvalidOperationException when empty.
    ///
    /// Difference from Pop: Peek only looks, it does not touch anything, so the stack length is unchanged.
    /// </summary>
    public T Peek()
    {
        if (_items.Count == 0)
        {
            throw new InvalidOperationException("peek from empty stack");
        }

        return _items[^1];
    }
    #endregion core

    public bool IsEmpty => _items.Count == 0;

    public int Count => _items.Count;
}
