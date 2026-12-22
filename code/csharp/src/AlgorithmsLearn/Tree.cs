using System;
using System.Collections.Generic;

namespace AlgorithmsLearn;

#region type
/// <summary>
/// A binary search tree node: a value plus left and right child references.
///
/// A C# class is a reference type, so the children are references rather than
/// copies of whole subtrees. The garbage collector reclaims nodes once nothing
/// points at them, so there is no free/delete to write.
/// </summary>
public sealed class TreeNode
{
    public int Value { get; }
    public TreeNode? Left { get; set; }
    public TreeNode? Right { get; set; }

    public TreeNode(int value)
    {
        Value = value;
    }
}

/// <summary>
/// A binary search tree of int.
///
/// Invariant: everything in a node's left subtree is smaller than its value,
/// everything in the right subtree is larger. Inserting already-sorted data
/// breaks the *balance* (not the invariant) and produces a chain where every
/// operation degrades to O(n).
/// </summary>
public class Tree
{
    private TreeNode? _root;
    private int _count;
#endregion type

    #region core
    /// <summary>
    /// Insert a value. Inserting an existing value is a no-op.
    /// O(h) time where h is the tree height.
    /// </summary>
    public void Insert(int value)
    {
        if (_root is null)
        {
            _root = new TreeNode(value);
            _count++;
            return;
        }

        TreeNode node = _root;
        while (true)
        {
            if (value < node.Value)
            {
                if (node.Left is null)
                {
                    node.Left = new TreeNode(value);
                    _count++;
                    return;
                }
                node = node.Left;
            }
            else if (value > node.Value)
            {
                if (node.Right is null)
                {
                    node.Right = new TreeNode(value);
                    _count++;
                    return;
                }
                node = node.Right;
            }
            else
            {
                // Already present — the BST invariant gives no place to put a
                // duplicate, and this implementation treats it as a no-op.
                return;
            }
        }
    }

    /// <summary>Does the tree contain value? O(h) time.</summary>
    public bool Find(int value)
    {
        TreeNode? node = _root;
        while (node is not null)
        {
            if (value == node.Value)
            {
                return true;
            }
            node = value < node.Value ? node.Left : node.Right;
        }
        return false;
    }

    /// <summary>Smallest value. O(h) time. Throws on an empty tree.</summary>
    public int Min()
    {
        if (_root is null)
        {
            throw new InvalidOperationException("min of an empty tree");
        }
        TreeNode node = _root;
        while (node.Left is not null)
        {
            node = node.Left;
        }
        return node.Value;
    }

    /// <summary>Largest value. O(h) time. Throws on an empty tree.</summary>
    public int Max()
    {
        if (_root is null)
        {
            throw new InvalidOperationException("max of an empty tree");
        }
        TreeNode node = _root;
        while (node.Right is not null)
        {
            node = node.Right;
        }
        return node.Value;
    }

    /// <summary>
    /// All values in ascending order. An in-order walk of a BST is sorted
    /// because "left, self, right" visits smaller values first.
    /// </summary>
    public int[] InOrder()
    {
        var result = new List<int>();
        Walk(_root, result);
        return result.ToArray();
    }

    private static void Walk(TreeNode? node, List<int> result)
    {
        if (node is null)
        {
            return;
        }
        Walk(node.Left, result);
        result.Add(node.Value);
        Walk(node.Right, result);
    }

    /// <summary>
    /// Number of edges on the longest root-to-leaf path. An empty tree has
    /// height -1, matching the other languages in this tutorial.
    /// </summary>
    public int Height() => HeightOf(_root);

    private static int HeightOf(TreeNode? node)
    {
        if (node is null)
        {
            return -1;
        }
        return 1 + Math.Max(HeightOf(node.Left), HeightOf(node.Right));
    }
    #endregion core

    public bool IsEmpty => _root is null;

    public int Count => _count;
}
