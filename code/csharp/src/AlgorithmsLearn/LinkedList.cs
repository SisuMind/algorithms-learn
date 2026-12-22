using System;
using System.Collections.Generic;

namespace AlgorithmsLearn;

#region type
/// <summary>
/// 链表节点：一个值 + 指向下一个节点的引用（末尾节点指向 null）。
///
/// C# 的类本身是引用类型，所以 Next 存的是引用而不是对象副本，
/// 不需要像 C 那样手动 malloc / free —— 垃圾回收器负责回收没人引用的节点。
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
/// 单向链表：只持有头指针，长度单独计数。
///
/// 和数组的区别：数组能 O(1) 按下标访问，但中间插入/删除要搬动元素；
/// 链表按下标访问是 O(n)，但插入/删除只改指针。
/// </summary>
public class LinkedList<T>
{
    private Node<T>? _head;
    // 单独存长度，让 Count 是 O(1)。代价是每次增删都要同步更新它。
    private int _count;
#endregion type

    #region core
    /// <summary>
    /// 头插：让新节点指向原来的头，再把头指针移过去。O(1)。
    ///
    /// 只改一个指针，不碰其他节点，所以和链表有多长无关。
    /// </summary>
    public void PushFront(T value)
    {
        _head = new Node<T>(value, _head);
        _count++;
    }

    /// <summary>
    /// 头删：弹出并返回头节点的值。O(1)。空链表抛 InvalidOperationException。
    /// </summary>
    public T PopFront()
    {
        Node<T>? node = _head;
        if (node is null)
        {
            throw new InvalidOperationException("pop from empty list");
        }

        _head = node.Next; // 头指针后移，原节点脱离链表
        _count--;
        // 剩下的节点没人引用了，垃圾回收器会回收，不需要手动释放。
        return node.Value;
    }

    /// <summary>
    /// 原地反转：一趟遍历改写 Next 指针。O(n) 时间、O(1) 额外空间。
    /// </summary>
    public void Reverse()
    {
        Node<T>? prev = null;
        Node<T>? curr = _head;
        while (curr is not null)
        {
            // 关键一步：改 curr.Next 之前必须先把原来的后继存下来，
            // 否则指针一改，后面的节点就再也找不到了。
            Node<T>? next = curr.Next;
            curr.Next = prev; // 指针掉头
            prev = curr;
            curr = next;
        }

        // 循环结束时 curr 是 null，prev 停在原来的尾巴上——它就是新链表的头。
        _head = prev;
    }
    #endregion core

    /// <summary>
    /// 返回第一个等于 value 的节点的下标，找不到返回 -1。O(n)。
    ///
    /// 链表没有下标访问，要找第 k 个元素只能从头走 k 步。
    /// </summary>
    public int Find(T value)
    {
        int index = 0;
        Node<T>? curr = _head;
        while (curr is not null)
        {
            // EqualityComparer<T>.Default 同时处理值类型和引用类型，
            // 而且不会像直接调用 Equals 那样把值类型装箱。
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
