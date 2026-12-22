using System;

namespace AlgorithmsLearn;

#region core
/// <summary>
/// Sorting: three comparison sorts that trade time against memory and stability.
///
/// All three reorder an int[] in ascending order in place. "Stable" means two
/// elements that compare equal keep the order they arrived in — invisible for
/// plain ints, which is why the generic overloads take a key selector so that
/// stability can be observed over records.
/// </summary>
public static class Sorting
{
    /// <summary>
    /// Insertion sort: grow a sorted prefix one element at a time.
    ///
    /// In place and stable. O(n^2) worst case, but only O(n) when the input is
    /// already sorted or nearly sorted.
    /// </summary>
    public static void InsertionSort(int[] a) => InsertionSortBy(a, x => x);

    /// <summary>
    /// Generic form. keyOf maps an element to the number compared on its behalf.
    /// </summary>
    public static void InsertionSortBy<T>(T[] a, Func<T, int> keyOf) where T : notnull
    {
        for (int i = 1; i < a.Length; i++)
        {
            T current = a[i];
            int currentKey = keyOf(current);
            int j = i - 1;
            /* Strictly greater, not >=: with >= equal elements would swap past
               each other and the sort would stop being stable. */
            while (j >= 0 && keyOf(a[j]) > currentKey)
            {
                a[j + 1] = a[j];
                j--;
            }
            a[j + 1] = current;
        }
    }

    /// <summary>
    /// Selection sort: repeatedly move the smallest remaining element to the front.
    ///
    /// In place, NOT stable (the swap can jump an element over equal ones),
    /// and always O(n^2) — even on already sorted input.
    /// </summary>
    public static void SelectionSort(int[] a) => SelectionSortBy(a, x => x);

    public static void SelectionSortBy<T>(T[] a, Func<T, int> keyOf) where T : notnull
    {
        for (int i = 0; i + 1 < a.Length; i++)
        {
            int best = i;
            for (int j = i + 1; j < a.Length; j++)
            {
                /* Strictly less keeps the earliest of two equal minima.
                   That does not make the sort stable — the swap below does. */
                if (keyOf(a[j]) < keyOf(a[best]))
                {
                    best = j;
                }
            }
            if (best != i)
            {
                (a[i], a[best]) = (a[best], a[i]);
            }
        }
    }

    /// <summary>
    /// Merge sort: split, sort both halves, merge them back together.
    ///
    /// NOT in place: O(n) scratch space. Stable and always O(n log n),
    /// whatever the input looks like.
    /// </summary>
    public static void MergeSort(int[] a) => MergeSortBy(a, x => x);

    public static void MergeSortBy<T>(T[] a, Func<T, int> keyOf) where T : notnull
    {
        if (a.Length < 2)
        {
            return;
        }
        /* One buffer for the whole sort, not one per recursive call. */
        T[] scratch = new T[a.Length];
        SortRange(a, scratch, 0, a.Length - 1, keyOf);
    }

    private static void SortRange<T>(T[] a, T[] scratch, int lo, int hi, Func<T, int> keyOf)
        where T : notnull
    {
        if (lo >= hi)
        {
            return;
        }
        /* lo + (hi-lo)/2 instead of (lo+hi)/2 avoids overflow. */
        int mid = lo + (hi - lo) / 2;
        SortRange(a, scratch, lo, mid, keyOf);
        SortRange(a, scratch, mid + 1, hi, keyOf);
        Merge(a, scratch, lo, mid, hi, keyOf);
    }

    private static void Merge<T>(T[] a, T[] scratch, int lo, int mid, int hi, Func<T, int> keyOf)
        where T : notnull
    {
        /* Copy the range out first: the merge writes into a while still reading it. */
        for (int i = lo; i <= hi; i++)
        {
            scratch[i] = a[i];
        }

        int left = lo;
        int right = mid + 1;
        int write = lo;
        while (left <= mid && right <= hi)
        {
            /* <= and not <: on a tie take from the LEFT half, which holds the
               elements that came first in the input. This one character is the
               whole difference between a stable and an unstable merge sort. */
            if (keyOf(scratch[left]) <= keyOf(scratch[right]))
            {
                a[write++] = scratch[left++];
            }
            else
            {
                a[write++] = scratch[right++];
            }
        }
        while (left <= mid)
        {
            a[write++] = scratch[left++];
        }
        while (right <= hi)
        {
            a[write++] = scratch[right++];
        }
    }
}
#endregion core
