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
        // 头插三次。头指针始终指向最新插入的节点，所以链表是 3 -> 2 -> 1。
        list.PushFront(1);
        list.PushFront(2);
        list.PushFront(3);

        // 弹出头节点：v 得到 3，链表剩下 2 -> 1。
        int v = list.PopFront(); // 3

        // 原地反转：2 -> 1 变成 1 -> 2。
        list.Reverse();
        #endregion usage

        Assert.Equal(3, v);
        Assert.Equal(2, list.Count);
        Assert.Equal(0, list.Find(1));
        Assert.Equal(1, list.Find(2));
        Assert.Equal(-1, list.Find(99)); // 找不到返回 -1

        Assert.Equal(1, list.PopFront());
        Assert.Equal(2, list.PopFront());
        Assert.Throws<InvalidOperationException>(() => list.PopFront());
        Assert.True(list.IsEmpty);
    }

    [Fact]
    public void ReverseEmptyAndSingle()
    {
        // 空表和单节点表的反转都应该是安全的空操作。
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
        // 泛型：同一份代码可以存 string。
        var names = new LinkedList<string>();
        names.PushFront("a");
        names.PushFront("b");
        names.Reverse(); // b -> a 反转成 a -> b
        Assert.Equal("a", names.PopFront());
        Assert.Equal(1, names.Count);
    }
}
