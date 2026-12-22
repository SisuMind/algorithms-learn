using System;
using Xunit;

namespace AlgorithmsLearn.Tests;

public class QuicksortTests
{
    /// <summary>True when the array is in ascending order.</summary>
    private static bool IsSorted(int[] a)
    {
        for (int i = 1; i < a.Length; i++)
        {
            if (a[i - 1] > a[i])
            {
                return false;
            }
        }

        return true;
    }

    [Fact]
    public void SortsASmallArray()
    {
        int[] a = { 5, 2, 8, 1, 9, 3 };

        #region usage
        // Sort works in place and returns nothing, so we assert on the very array we handed
        // in. An implementation that returned a new array would fail here.
        Quicksort.Sort(a);
        Assert.Equal(new[] { 1, 2, 3, 5, 8, 9 }, a);

        // Partition is the whole algorithm in one step. Here it splits [0..4] around the
        // pivot 3, which is the last element of that range.
        int[] b = { 5, 2, 8, 1, 3 };
        int p = Quicksort.Partition(b, 0, 4);

        Assert.Equal(2, p);    // the pivot came to rest at index 2
        Assert.Equal(3, b[p]); // and that element is the pivot itself

        for (int i = 0; i < p; i++)
        {
            Assert.True(b[i] <= 3); // everything on its left is <= 3
        }

        for (int i = p + 1; i < 5; i++)
        {
            Assert.True(b[i] > 3);  // everything on its right is > 3
        }
        #endregion usage
    }

    [Fact]
    public void HandlesAnEmptyArray()
    {
        // An empty array has nothing to sort; the call must simply do nothing.
        int[] a = Array.Empty<int>();
        Quicksort.Sort(a);
        Assert.Empty(a);
    }

    [Fact]
    public void HandlesASingleElement()
    {
        int[] a = { 42 };
        Quicksort.Sort(a);
        Assert.Equal(new[] { 42 }, a);
    }

    [Fact]
    public void HandlesAnAlreadySortedArray()
    {
        // A sorted array is the worst case for a last-element pivot: every split is 0 / n-1.
        int[] a = { 1, 2, 3, 4, 5, 6, 7, 8 };
        Quicksort.Sort(a);
        Assert.True(IsSorted(a));
        Assert.Equal(new[] { 1, 2, 3, 4, 5, 6, 7, 8 }, a);
    }

    [Fact]
    public void HandlesAReverseSortedArray()
    {
        // Reverse-sorted input is the other worst case.
        int[] a = { 8, 7, 6, 5, 4, 3, 2, 1 };
        Quicksort.Sort(a);
        Assert.True(IsSorted(a));
        Assert.Equal(new[] { 1, 2, 3, 4, 5, 6, 7, 8 }, a);
    }

    [Fact]
    public void HandlesManyEqualElements()
    {
        // Many equal elements make Lomuto degenerate to n-1 / 0 every time.
        int[] a = new int[12];
        Array.Fill(a, 7);
        Quicksort.Sort(a);
        Assert.Equal(new int[12] { 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7 }, a);
    }

    [Fact]
    public void HandlesDuplicates()
    {
        // Duplicates must end up adjacent, and no element may be lost.
        int[] a = { 3, 1, 3, 2, 1, 3, 2, 1 };
        Quicksort.Sort(a);
        Assert.Equal(new[] { 1, 1, 1, 2, 2, 3, 3, 3 }, a);
    }

    [Fact]
    public void HandlesAFewHundredElements()
    {
        // Big enough that a wrong partition actually shows up.
        const int n = 400;
        int[] a = new int[n];
        for (int i = 0; i < n; i++)
        {
            // A stride coprime with n visits every index exactly once, so this is a
            // scrambled permutation of 0..n without pulling in a random number generator.
            a[i] = (i * 173 + 29) % n;
        }

        // Reference order only, produced by the standard library.
        int[] expected = (int[])a.Clone();
        Array.Sort(expected);

        Quicksort.Sort(a);

        Assert.Equal(expected, a);
    }

    [Fact]
    public void PartitionPutsThePivotInItsFinalSortedPosition()
    {
        // The returned index must already hold the value that belongs there in the fully
        // sorted array.
        int[] a = { 9, 4, 7, 1, 8, 2, 6, 3, 5 };
        int[] expected = (int[])a.Clone();
        Array.Sort(expected);

        int p = Quicksort.Partition(a, 0, a.Length - 1);

        Assert.Equal(expected[p], a[p]);
        for (int i = 0; i < p; i++)
        {
            Assert.True(a[i] <= a[p]);
        }

        for (int i = p + 1; i < a.Length; i++)
        {
            Assert.True(a[i] > a[p]);
        }
    }

    [Fact]
    public void PartitionOnASubrangeLeavesTheRestUntouched()
    {
        int[] a = { 100, 5, 2, 8, 1, 3, 200 };

        int p = Quicksort.Partition(a, 1, 5);

        Assert.InRange(p, 1, 5);
        Assert.Equal(100, a[0]); // outside the range on the left, untouched
        Assert.Equal(200, a[6]); // outside the range on the right, untouched
        for (int i = 1; i < p; i++)
        {
            Assert.True(a[i] <= a[p]);
        }

        for (int i = p + 1; i < 6; i++)
        {
            Assert.True(a[i] > a[p]);
        }
    }
}
