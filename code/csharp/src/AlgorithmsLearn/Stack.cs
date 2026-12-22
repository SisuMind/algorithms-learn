using System;
using System.Collections.Generic;

namespace AlgorithmsLearn;

#region type
public class Stack<T>
{
    private readonly List<T> _items = new();
#endregion type

    #region core
    public void Push(T value) => _items.Add(value);

    public T Pop()
    {
        if (_items.Count == 0)
        {
            throw new InvalidOperationException("pop from empty stack");
        }

        T top = _items[^1];
        _items.RemoveAt(_items.Count - 1);
        return top;
    }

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
