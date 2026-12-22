namespace AlgorithmsLearn;

/// <summary>
/// Quicksort: an in-place sorting algorithm built on a single "partition" step.
///
/// Quicksort never moves elements one position at a time. It picks one element as the <b>pivot</b>,
/// rearranges the array so that everything &lt;= the pivot ends up on its left and everything
/// &gt; the pivot ends up on its right, and then sorts the two sides independently. The pivot is
/// then already in its final position and never moves again.
///
/// This implementation uses the <b>Lomuto partition scheme</b>, which always takes the LAST element
/// of the range as the pivot. It is the easiest scheme to read and to reproduce from memory, which
/// is why it is taught first — but it is not the fastest one.
///
/// Everything happens inside the array that is passed in, so the only extra memory is the
/// recursion stack.
/// </summary>
public static class Quicksort
{
    #region core
    /// <summary>
    /// Partition a[lo..hi] around the pivot a[hi] and return the pivot's final index.
    ///
    /// Afterwards, with p being the returned index:
    /// <list type="bullet">
    /// <item>every element in a[lo..p-1] is &lt;= the pivot</item>
    /// <item>a[p] is the pivot itself, already in its final sorted position</item>
    /// <item>every element in a[p+1..hi] is &gt; the pivot</item>
    /// </list>
    ///
    /// Two indices walk the range: i is the <b>boundary</b> (everything before it has already been
    /// confirmed to be &lt;= the pivot) and j is the <b>scan index</b> (it looks at each element of
    /// the range exactly once, from lo up to hi - 1).
    ///
    /// The scan stops at hi - 1 on purpose: a[hi] is the pivot, so scanning it would compare the
    /// pivot against itself and then swap it with itself.
    ///
    /// Precondition: lo &lt;= hi and hi is a valid index. On a range with one element nothing is
    /// swapped and lo is returned.
    /// </summary>
    public static int Partition(int[] a, int lo, int hi)
    {
        // The pivot is the last element of the range.
        int pivot = a[hi];

        // i starts at lo: before the loop nothing has been examined, so the stretch of
        // "confirmed <= pivot" elements is empty, and an empty stretch starts at lo.
        int i = lo;

        for (int j = lo; j < hi; j++)
        {
            if (a[j] <= pivot)
            {
                // Move this small element to the end of the "<= pivot" stretch. When i == j this
                // exchanges an element with itself, which is a harmless no-op — and keeping it
                // means no `if (i != j)` branch, which is the main reason this scheme is so short.
                // C# has tuple deconstruction assignment, so no temporary variable is needed.
                (a[i], a[j]) = (a[j], a[i]);

                // Only now has the stretch actually grown, so the boundary moves right.
                i++;
            }
        }

        // Drop the pivot into the gap at i. Just before this swap a[lo..i-1] holds the
        // "<= pivot" elements, a[i..hi-1] the "> pivot" ones, and a[hi] still holds the pivot;
        // swapping a[i] with a[hi] puts the pivot exactly between the two stretches. Leaving this
        // final swap out is the most common bug in a hand-written quicksort: the partition looks
        // plausible, but the pivot never reaches its final position.
        (a[i], a[hi]) = (a[hi], a[i]);

        return i;
    }

    /// <summary>
    /// Sort a[lo..hi] in place. <see cref="Sort"/> only supplies the initial bounds.
    /// </summary>
    private static void QuicksortRange(int[] a, int lo, int hi)
    {
        // A stretch with fewer than two elements is already sorted. This guard is also what
        // stops the recursion — without it the calls would run past the ends of the array.
        if (lo >= hi)
        {
            return;
        }

        int p = Partition(a, lo, hi);

        // The pivot at p is already final, so it is excluded from both sides: the calls are
        // [lo, p-1] and [p+1, hi]. Including p would recurse on a one-element stretch forever.
        // The two `if`s are not optional: when p == lo the left stretch would be inverted.
        if (p > lo)
        {
            QuicksortRange(a, lo, p - 1);
        }

        if (p < hi)
        {
            QuicksortRange(a, p + 1, hi);
        }
    }

    /// <summary>
    /// Sort the whole array ascending, in place. Average O(n log n), worst case O(n^2).
    ///
    /// The array is modified in place and nothing is returned; a caller that needs to keep the
    /// original has to copy it first.
    ///
    /// The method is called Sort rather than Quicksort because C# does not allow a member to
    /// have the same name as the type that contains it.
    /// </summary>
    public static void Sort(int[] a)
    {
        // a.Length - 1 is the index of the last element, so an empty array has to be handled
        // before the subtraction — otherwise the range would be inverted.
        if (a.Length < 2)
        {
            return;
        }

        QuicksortRange(a, 0, a.Length - 1);
    }
    #endregion core
}
