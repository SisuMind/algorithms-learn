using System;
using System.Collections.Generic;

namespace AlgorithmsLearn;

#region type
/// <summary>
/// 栈：后进先出（LIFO）的线性数据结构。
///
/// 「后进先出」的意思是：最后放进去的元素，最先被拿出来。
/// 想象一摞盘子——只能把新盘子放在最上面，也只能从最上面拿走。
///
/// 这里的底层存储是 List&lt;T&gt;（动态数组），栈顶对应列表末尾。
/// </summary>
public class Stack<T>
{
    private readonly List<T> _items = new();
#endregion type

    #region core
    /// <summary>
    /// 入栈：把元素放到栈顶。均摊 O(1)。
    ///
    /// List.Add 绝大多数时候是 O(1)，只有装满需要扩容时才要把元素整体拷一遍，
    /// 那一次是 O(n)。但扩容是翻倍进行的，所以连续 n 次入栈的总代价是 O(n)，
    /// 平摊到每次仍是 O(1)——这就是「均摊」。
    /// </summary>
    public void Push(T value) => _items.Add(value);

    /// <summary>
    /// 出栈：弹出并返回栈顶元素。O(1)。栈空时抛 InvalidOperationException。
    ///
    /// 必须先判空。空列表取下标会抛 ArgumentOutOfRangeException，
    /// 那个信息很难看出是栈的问题，所以这里主动抛一个更清楚的异常。
    /// </summary>
    public T Pop()
    {
        if (_items.Count == 0)
        {
            throw new InvalidOperationException("pop from empty stack");
        }

        T top = _items[^1];              // [^1] 是「从末尾数第一个」，也就是栈顶
        _items.RemoveAt(_items.Count - 1); // 再把它移除
        return top;
    }

    /// <summary>
    /// 查看栈顶但不出栈。O(1)。栈空时抛 InvalidOperationException。
    ///
    /// 和 Pop 的区别：Peek 只看不动，栈的长度不变。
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
