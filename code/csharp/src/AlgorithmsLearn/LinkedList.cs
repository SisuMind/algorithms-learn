using System;
using System.Collections.Generic;

namespace AlgorithmsLearn;

#region type
public sealed class Node<T>
{
    public T Value { get; }
    public Node<T>? Next { get; set; }

    public Node(T value, Node<T>? next = null)
    {
        Value = value;
        Next = next;
    }
}

public class LinkedList<T>
{
    private Node<T>? _head;
    private int _count;
#endregion type

    #region core
    public void PushFront(T value)
    {
        _head = new Node<T>(value, _head);
        _count++;
    }

    public T PopFront()
    {
        Node<T>? node = _head;
        if (node is null)
        {
            throw new InvalidOperationException("pop from empty list");
        }

        _head = node.Next;
        _count--;
        return node.Value;
    }

    public void Reverse()
    {
        Node<T>? prev = null;
        Node<T>? curr = _head;
        while (curr is not null)
        {
            Node<T>? next = curr.Next; // 先存住后继，否则改 Next 就找不到路了
            curr.Next = prev;
            prev = curr;
            curr = next;
        }

        _head = prev;
    }
    #endregion core

    public int Find(T value)
    {
        int index = 0;
        Node<T>? curr = _head;
        while (curr is not null)
        {
            // EqualityComparer<T>.Default 同时处理值类型和引用类型，也不会装箱
            if (EqualityComparer<T>.Default.Equals(curr.Value, value))
            {
                return index;
            }

            curr = curr.Next;
            index++;
        }

        return -1;
    }

    public bool IsEmpty => _head is null;

    public int Count => _count;
}
