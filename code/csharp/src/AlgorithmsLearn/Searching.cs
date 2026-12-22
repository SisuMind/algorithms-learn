namespace AlgorithmsLearn;

#region core
/// <summary>
/// Searching: three ways to find a value in an array.
///
/// All three return the index of the target, or -1 when it is not there. -1 is a safe
/// sentinel because it can never be a real array index.
///
/// The one thing to remember about binary search: its precondition is that the input is
/// sorted. On unsorted data it does not throw — it silently returns a wrong answer.
/// </summary>
public static class Searching
{
    /// <summary>
    /// Linear search: compare every element in turn.
    ///
    /// Time O(n), space O(1). No ordering is assumed, so this is the only one of the
    /// three that is safe on arbitrary data.
    /// </summary>
    public static int LinearSearch(int[] a, int target)
    {
        for (int i = 0; i < a.Length; i++)
        {
            if (a[i] == target)
            {
                // Return on the first hit: nothing further right can change the answer.
                return i;
            }
        }

        // Ran off the end without a hit.
        return -1;
    }

    /// <summary>
    /// Iterative binary search.
    ///
    /// Precondition: a is sorted in ascending order. On unsorted data this returns a
    /// wrong answer instead of throwing, so keeping the input sorted is the caller's job.
    ///
    /// Time O(log n), space O(1) — no recursion, so the call stack cannot grow.
    /// </summary>
    public static int BinarySearch(int[] a, int target)
    {
        // lo and hi are inclusive bounds: the candidate range is a[lo..hi].
        int lo = 0;

        // hi is a.Length - 1, not a.Length: the range is closed on both ends, so an empty
        // array gives hi = -1 and the loop below simply never runs.
        int hi = a.Length - 1;

        // Loop invariant: if the target is in the array at all, it is inside a[lo..hi].
        // Each iteration shrinks that range; the loop stops once it is empty, i.e. once
        // lo is greater than hi.
        while (lo <= hi)
        {
            // lo + (hi - lo) / 2, NOT (lo + hi) / 2.
            //
            // With fixed-width integers lo + hi overflows when both are large. That is
            // not hypothetical: this exact bug sat in production binary searches for
            // years, and the symptom is a negative mid that indexes outside the array.
            // Subtracting first keeps every intermediate value inside lo..hi, so it
            // cannot overflow.
            int mid = lo + (hi - lo) / 2;
            int value = a[mid];

            if (value == target)
            {
                return mid;
            }

            if (value < target)
            {
                // Everything at or before mid is too small, so the answer can only be to
                // the right. mid + 1, not mid: we already compared a[mid], and leaving it
                // in the range is the classic off-by-one that makes the loop spin forever.
                lo = mid + 1;
            }
            else
            {
                // Same reasoning on the other side.
                hi = mid - 1;
            }
        }

        // The candidate range became empty without a hit.
        return -1;
    }

    /// <summary>
    /// Recursive binary search: same answers and same precondition as BinarySearch.
    ///
    /// Time O(log n). Space O(log n): every call keeps a stack frame alive, and the
    /// recursion is about log2(n) levels deep, so the call stack grows with the input.
    /// </summary>
    public static int BinarySearchRecursive(int[] a, int target)
    {
        // The public entry point only fixes the starting bounds.
        return BinarySearchRange(a, target, 0, a.Length - 1);
    }

    /// <summary>
    /// The recursive worker over the closed index range a[lo..hi].
    /// </summary>
    private static int BinarySearchRange(int[] a, int target, int lo, int hi)
    {
        // Base case: the candidate range is empty, so the target is not in the array.
        // Without this the recursion would never stop.
        if (lo > hi)
        {
            return -1;
        }

        // Same overflow-safe midpoint as the iterative version.
        int mid = lo + (hi - lo) / 2;
        int value = a[mid];

        if (value == target)
        {
            return mid;
        }

        if (value < target)
        {
            // Recurse into the right half only. Each level keeps a stack frame alive,
            // which is the O(log n) extra space the iterative version does not need.
            return BinarySearchRange(a, target, mid + 1, hi);
        }

        return BinarySearchRange(a, target, lo, mid - 1);
    }
}
#endregion core
