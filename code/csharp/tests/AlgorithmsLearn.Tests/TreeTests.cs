using System;
using Xunit;

namespace AlgorithmsLearn.Tests;

public class TreeTests
{
    [Fact]
    public void InsertFindAndInOrder()
    {
        #region usage
        var tree = new Tree();
        tree.Insert(5);
        tree.Insert(2);
        tree.Insert(9);
        tree.Insert(1);
        tree.Insert(5); // duplicate: no-op

        bool found = tree.Find(9);
        int smallest = tree.Min();
        int[] ascending = tree.InOrder();
        #endregion usage

        Assert.True(found);
        Assert.False(tree.Find(100));
        Assert.Equal(1, smallest);
        Assert.Equal(9, tree.Max());
        Assert.Equal(new[] { 1, 2, 5, 9 }, ascending);
        Assert.Equal(4, tree.Count); // the duplicate was not added
    }

    [Fact]
    public void EmptyTreeHasHeightMinusOne()
    {
        var tree = new Tree();
        Assert.True(tree.IsEmpty);
        Assert.Equal(-1, tree.Height());
        Assert.Throws<InvalidOperationException>(() => tree.Min());
        Assert.Throws<InvalidOperationException>(() => tree.Max());
    }

    [Fact]
    public void SortedInsertionProvesDegenerateCase()
    {
        // Inserting 1..n in order produces a chain, so height is n-1 and every
        // operation degrades to O(n). The test demonstrates the caveat rather
        // than merely describing it.
        var tree = new Tree();
        for (int i = 1; i <= 10; i++)
        {
            tree.Insert(i);
        }
        Assert.Equal(9, tree.Height());
        Assert.Equal(10, tree.Count);
    }

    [Fact]
    public void HeightOfBalancedTree()
    {
        var tree = new Tree();
        foreach (int v in new[] { 5, 2, 8, 1, 3, 7, 9 })
        {
            tree.Insert(v);
        }
        Assert.Equal(2, tree.Height());
        Assert.Equal(new[] { 1, 2, 3, 5, 7, 8, 9 }, tree.InOrder());
    }
}
