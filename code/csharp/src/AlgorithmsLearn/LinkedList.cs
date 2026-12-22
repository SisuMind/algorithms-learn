using System;
using System.Collections.Generic;

namespace AlgorithmsLearn;

#region type
/// <summary>
/// Linked list node: a value plus a reference to the next node (the last node points at null).
///
/// A C# class is itself a reference type, so Next holds a reference rather than a copy of the object,
/// and there is no manual malloc / free as in C — the garbage collector reclaims nodes nobody references.
/// </summary>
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

/// <summary>
/// Singly linked list: it keeps only a head pointer, and the length is counted separately.
///
/// Difference from an array: an array gives O(1) access by index, but inserting or deleting in the middle means
/// shifting elements around; a linked list takes O(n) to reach an index, but inserting or deleting only rewrites pointers.
/// </summary>
public class LinkedList<T>
{
    private Node<T>? _head;
    // The length is stored separately so that Count is O(1). The price is that every insert and delete must update it.
    private int _count;
#endregion type

    #region core
    /// <summary>
    /// Insert at the front: point the new node at the old head, then move the head pointer to it. O(1).
    ///
    /// Only one pointer changes and no other node is touched, so the cost is independent of how long the list is.
    /// </summary>
    public void PushFront(T value)
    {
        _head = new Node<T>(value, _head);
        _count++;
    }

    /// <summary>
    /// Delete at the front: remove and return the head node's value. O(1). Throws InvalidOperationException on an empty list.
    /// </summary>
    public T PopFront()
    {
        Node<T>? node = _head;
        if (node is null)
        {
            throw new InvalidOperationException("pop from empty list");
        }

        _head = node.Next; // the head pointer moves forward, and the old node leaves the list
        _count--;
        // The node that just left is no longer referenced, so the garbage collector reclaims it; nothing to free by hand.
        return node.Value;
    }

    /// <summary>
    /// Reverse in place: a single pass rewriting the Next pointers. O(n) time, O(1) extra space.
    /// </summary>
    public void Reverse()
    {
        Node<T>? prev = null;
        Node<T>? curr = _head;
        while (curr is not null)
        {
            // The crucial step: the original successor must be saved before curr.Next is overwritten,
            // otherwise the moment the pointer flips the rest of the list can never be found again.
            Node<T>? next = curr.Next;
            curr.Next = prev; // the pointer turns around
            prev = curr;
            curr = next;
        }

        // When the loop ends curr is null and prev has stopped on what used to be the tail — which is the head of the new list.
        _head = prev;
    }
    #endregion core

    /// <summary>
    /// Returns the index of the first node equal to value, or -1 when there is none. O(n).
    ///
    /// A linked list has no index access, so reaching the k-th element means walking k steps from the head.
    /// </summary>
    public int Find(T value)
    {
        int index = 0;
        Node<T>? curr = _head;
        while (curr is not null)
        {
            // EqualityComparer<T>.Default handles value types and reference types alike,
            // and unlike calling Equals directly it does not box a value type.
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
