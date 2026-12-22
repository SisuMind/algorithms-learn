using System;
using Xunit;

namespace AlgorithmsLearn.Tests;

public class SortingTests
{
    [Fact]
    public void AllThreeSortPlainNumbers()
    {
        #region usage
        int[] a = { 5, 2, 9, 1, 5, 6 };
        Sorting.InsertionSort(a);

        int[] b = { 5, 2, 9, 1, 5, 6 };
        Sorting.SelectionSort(b);

        int[] c = { 5, 2, 9, 1, 5, 6 };
        Sorting.MergeSort(c);
        #endregion usage

        int[] expected = { 1, 2, 5, 5, 6, 9 };
        Assert.Equal(expected, a);
        Assert.Equal(expected, b);
        Assert.Equal(expected, c);
    }

    [Fact]
    public void EdgeCases()
    {
        int[] empty = Array.Empty<int>();
        Sorting.InsertionSort(empty);
        Sorting.SelectionSort(empty);
        Sorting.MergeSort(empty);
        Assert.Empty(empty);

        int[] one = { 42 };
        Sorting.MergeSort(one);
        Assert.Equal(new[] { 42 }, one);

        int[] descending = { 5, 4, 3, 2, 1 };
        Sorting.InsertionSort(descending);
        Assert.Equal(new[] { 1, 2, 3, 4, 5 }, descending);

        int[] equal = { 7, 7, 7, 7 };
        Sorting.SelectionSort(equal);
        Assert.Equal(new[] { 7, 7, 7, 7 }, equal);
    }

    [Fact]
    public void InsertionAndMergeAreStable()
    {
        // (key, label): equal keys must keep their original relative order.
        // Labels are deliberately NOT ascending within each key group, so a sort
        // that compared the whole tuple would fail this test.
        (int key, int label)[] records = { (2, 30), (1, 40), (2, 10), (1, 20), (2, 50) };
        var expected = new[] { (1, 40), (1, 20), (2, 30), (2, 10), (2, 50) };

        var a = new (int key, int label)[records.Length];
        Array.Copy(records, a, records.Length);
        Sorting.InsertionSortBy(a, r => r.key);
        Assert.Equal(expected, a);

        var b = new (int key, int label)[records.Length];
        Array.Copy(records, b, records.Length);
        Sorting.MergeSortBy(b, r => r.key);
        Assert.Equal(expected, b);
    }

    [Fact]
    public void LargeInput()
    {
        int[] big = new int[300];
        for (int i = 0; i < big.Length; i++)
        {
            big[i] = big.Length - i;
        }
        Sorting.MergeSort(big);
        for (int i = 0; i < big.Length; i++)
        {
            Assert.Equal(i + 1, big[i]);
        }
    }
}
