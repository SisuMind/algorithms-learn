using System;
using System.Collections.Generic;

namespace AlgorithmsLearn;

#region type
/// <summary>
/// Heap: a binary min-heap of ints stored in one flat list.
///
/// A heap keeps the smallest element permanently reachable at index 0, so "give me the minimum" is
/// a single list read. The price is that the list is NOT sorted: it only obeys the heap property,
/// "every parent is smaller than or equal to both of its children". That weaker promise is exactly
/// what makes Push and Pop cheap (O(log n) each) instead of the O(n) it would cost to keep a fully
/// sorted list.
///
/// There are no node objects and no pointers at all. The tree shape is implicit in the indices:
///
///   parent(i) = (i - 1) / 2      (integer division)
///   left(i)   = 2 * i + 1
///   right(i)  = 2 * i + 2
///
/// so the element at index 0 is the root, and therefore always the minimum. Because the shape is
/// fixed by the indices, the tree is always perfectly balanced (filled level by level, left to
/// right), which is why its height is only log2(n) and every walk from root to leaf is O(log n).
/// </summary>
public class Heap
{
    // The whole state of the heap is this one list; there is no separate tree structure anywhere.
    // It is readonly because the list object is never replaced, only its contents change, so the
    // compiler can catch a stray reassignment.
    private readonly List<int> _data = new();
#endregion type

    #region core
    /// <summary>
    /// Push: append a value at the end and sift it up into place. O(log n).
    ///
    /// The new value goes to the very end of the list, which is the next free leaf of the implicit
    /// tree. Appending keeps the shape of the tree perfect, but the new value may now be smaller
    /// than its parent, which breaks the heap property — so we walk it up towards the root until it
    /// is not smaller any more.
    /// </summary>
    public void Push(int value)
    {
        _data.Add(value);

        // Sift up starting from the element we just appended, which sits at index Count - 1.
        // Computing the index from the length (rather than hard-coding 0) is what makes Push work
        // on a non-empty heap too.
        SiftUp(_data.Count - 1);
    }

    /// <summary>
    /// Pop: remove and return the minimum. O(log n). Throws InvalidOperationException when empty.
    ///
    /// The minimum is index 0, so removing it leaves a hole at the root. We fill that hole with the
    /// LAST element of the list: that element sits in the bottom-right leaf, and moving it to the
    /// root keeps the tree perfectly shaped. It is almost certainly too big to be a root though, so
    /// it has to be sifted back down.
    /// </summary>
    public int Pop()
    {
        // The emptiness check has to come first, otherwise we would read a slot that was never
        // written and hand back a meaningless number.
        if (_data.Count == 0)
        {
            throw new InvalidOperationException("pop from empty heap");
        }

        int smallest = _data[0];

        // Take the last element off the list; this also shrinks the list by one.
        int last = _data[_data.Count - 1];
        _data.RemoveAt(_data.Count - 1);

        // Careful: when the heap held exactly one element, the element we just removed IS the
        // minimum and the list is now empty. Writing index 0 here would be an out-of-range write,
        // so this guard is not optional.
        if (_data.Count > 0)
        {
            _data[0] = last;
            SiftDown(0);
        }

        return smallest;
    }

    /// <summary>
    /// Peek: read the minimum without removing it. O(1). Throws InvalidOperationException when empty.
    ///
    /// Difference from Pop: Peek only looks and does not touch anything, so the size of the heap is
    /// unchanged. This is the whole point of a heap — the minimum is always one list read away.
    /// </summary>
    public int Peek()
    {
        if (_data.Count == 0)
        {
            throw new InvalidOperationException("peek from empty heap");
        }

        // Index 0 is the root of the implicit tree, i.e. the minimum.
        return _data[0];
    }

    /// <summary>
    /// Sift up: move the element at index i towards the root until its parent is smaller than or
    /// equal to it. O(log n).
    ///
    /// The loop stops at i == 0 because index 0 has no parent. Subtracting 1 from i is only safe
    /// while i &gt; 0, which is exactly what the loop condition guarantees — without it,
    /// (0 - 1) / 2 would silently produce a bogus negative index.
    /// </summary>
    private void SiftUp(int i)
    {
        while (i > 0)
        {
            // Integer division: both children of a node share the one parent computed here.
            int parent = (i - 1) / 2;

            // ">=" rather than ">": an equal child is not a violation of the heap property, and
            // swapping equal elements would be pointless work.
            if (_data[i] >= _data[parent])
            {
                return;
            }

            int swap = _data[i];
            _data[i] = _data[parent];
            _data[parent] = swap;

            // Keep walking from the parent, because the value may still be smaller than the
            // grandparent.
            i = parent;
        }
    }

    /// <summary>
    /// Sift down: move the element at index i towards the leaves until it is smaller than or equal
    /// to both of its children. O(log n).
    ///
    /// The child we swap with must be the SMALLER of the two. Swapping with the larger one would
    /// put a value at index i that is bigger than the smaller child still sitting below it, which
    /// breaks the heap property outright — and the bug only shows up later, as a wrong Pop order.
    /// </summary>
    private void SiftDown(int i)
    {
        int n = _data.Count;

        while (true)
        {
            int left = 2 * i + 1;

            // No left child means no children at all: the list is filled level by level, so a
            // missing left child implies a missing right child.
            if (left >= n)
            {
                return;
            }

            int right = left + 1;
            int smallest = left;

            // The right child only exists when right < n; reading it otherwise would be an
            // out-of-range read.
            if (right < n && _data[right] < _data[left])
            {
                smallest = right;
            }

            // Already smaller than or equal to the smaller child, so smaller than or equal to both
            // children: done.
            if (_data[smallest] >= _data[i])
            {
                return;
            }

            int swap = _data[i];
            _data[i] = _data[smallest];
            _data[smallest] = swap;

            i = smallest;
        }
    }
    #endregion core

    // Compared with 0 rather than with any capacity: a list-backed heap has no unused slots to
    // reason about, it is empty exactly when it holds no element.
    public bool IsEmpty => _data.Count == 0;

    public int Count => _data.Count;
}
