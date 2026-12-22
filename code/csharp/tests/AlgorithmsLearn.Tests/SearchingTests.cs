using System.Collections.Generic;
using Xunit;

namespace AlgorithmsLearn.Tests;

public class SearchingTests
{
    // The shared sample array: sorted ascending, which is what binary search requires.
    private static readonly int[] Sorted = { 1, 3, 5, 7, 9, 11 };

    [Fact]
    public void UsageSample()
    {
        #region usage
        // Binary search is only allowed to touch data that is already sorted ascending.
        int[] a = { 1, 3, 5, 7, 9, 11 };

        // LinearSearch looks at every element, so it does not care about the order.
        int first = Searching.LinearSearch(a, 7);

        // BinarySearch halves the candidate range each step: 6 elements need at most 3.
        int second = Searching.BinarySearch(a, 7);
        int missing = Searching.BinarySearch(a, 4);

        // The recursive version gives exactly the same answers.
        int third = Searching.BinarySearchRecursive(a, 7);
        #endregion usage

        Assert.Equal(3, first);
        Assert.Equal(3, second);
        Assert.Equal(-1, missing);
        Assert.Equal(3, third);
    }

    // One table of cases, checked against all three functions. The very same cases are
    // used by the Python, C, C++, Rust and TypeScript suites.
    private static List<(int[] A, int Target, int Expected)> Cases() => new()
    {
        (Sorted, 1, 0),            // present at the first position
        (Sorted, 11, 5),           // present at the last position
        (Sorted, 7, 3),            // present in the middle
        (Sorted, 0, -1),           // absent and smaller than everything
        (Sorted, 99, -1),          // absent and larger than everything
        (Sorted, 4, -1),           // absent, sitting between two present values
        (new int[0], 7, -1),       // empty input
        (new[] { 42 }, 42, 0),     // single element, hit
        (new[] { 42 }, 7, -1),     // single element, miss
    };

    [Fact]
    public void LinearSearchHandlesEveryCase()
    {
        foreach ((int[] a, int target, int expected) in Cases())
        {
            Assert.Equal(expected, Searching.LinearSearch(a, target));
        }
    }

    [Fact]
    public void BinarySearchHandlesEveryCase()
    {
        foreach ((int[] a, int target, int expected) in Cases())
        {
            Assert.Equal(expected, Searching.BinarySearch(a, target));
        }
    }

    [Fact]
    public void BinarySearchRecursiveHandlesEveryCase()
    {
        foreach ((int[] a, int target, int expected) in Cases())
        {
            Assert.Equal(expected, Searching.BinarySearchRecursive(a, target));
        }
    }

    [Fact]
    public void LinearSearchWorksOnUnsortedInput()
    {
        // LinearSearch makes no ordering assumption, so an unsorted array is fine.
        int[] unsorted = { 5, 1, 4, 2, 3 };
        Assert.Equal(3, Searching.LinearSearch(unsorted, 2));
    }

    [Fact]
    public void BinarySearchOnUnsortedInputIsSilentlyWrong()
    {
        // The headline caveat: no exception, no error, just a wrong answer. It discards
        // half of the array on every comparison, which is only sound when the array is
        // sorted; here it walks straight past the 2 at index 3. The exact wrong answer
        // is not a contract — the point is that nothing complains.
        int[] unsorted = { 5, 1, 4, 2, 3 };
        Assert.Equal(3, Searching.LinearSearch(unsorted, 2));
        Assert.Equal(-1, Searching.BinarySearch(unsorted, 2));
    }

    [Fact]
    public void DuplicatesReturnSomeMatchingIndex()
    {
        // With duplicates binary search promises *an* index holding the target, not the first.
        int[] a = { 1, 2, 2, 2, 2, 3 };
        int hit = Searching.BinarySearch(a, 2);
        Assert.NotEqual(-1, hit);
        Assert.Equal(2, a[hit]);
    }

    [Fact]
    public void HandlesLargeSortedArray()
    {
        // A few thousand elements, so an off-by-one or an overflow shows up immediately.
        // Only the two binary searches run here: LinearSearch once per element would be
        // O(n^2) and would dominate the whole test run.
        var big = new int[4096];
        for (int i = 0; i < big.Length; i++)
        {
            big[i] = i * 2;
        }

        for (int i = 0; i < big.Length; i++)
        {
            Assert.Equal(i, Searching.BinarySearch(big, big[i]));
            Assert.Equal(i, Searching.BinarySearchRecursive(big, big[i]));
        }

        // Values that are not there: every odd number falls between two present values,
        // and 4096 * 2 is just past the end.
        for (int odd = 1; odd < 4096 * 2; odd += 2)
        {
            Assert.Equal(-1, Searching.BinarySearch(big, odd));
        }

        Assert.Equal(-1, Searching.BinarySearch(big, 4096 * 2));
    }
}
