using System;
using System.Collections.Generic;

namespace AlgorithmsLearn;

#region type
/// <summary>
/// Graph: vertices joined by edges, stored as an adjacency list.
///
/// A graph is the most general structure in this tutorial. An array, a linked list and a tree all
/// hand you a canonical order and a single "next" element; a graph hands you neither. A vertex is
/// identified only by its id, and the only question you can ask about it is "which vertices does
/// this one point at?".
///
/// This implementation is a directed graph over the vertex ids 0 .. n-1, so the edge 0 -&gt; 1 does
/// not imply the edge 1 -&gt; 0.
///
/// Storage is an adjacency list: one growable list of out-neighbours per vertex. The alternative,
/// an adjacency matrix, would be a V x V grid of booleans that answers "is there an edge?" in O(1)
/// but costs O(V^2) memory even when the graph has almost no edges.
/// </summary>
public class Graph
{
    // _adjacency[v] holds the ids of the vertices that v points at, in the order the edges were
    // added. The vertex id *is* the index into this outer list, so ids run 0, 1, 2, ... and are
    // never reused.
    private readonly List<List<int>> _adjacency = new();

    // A counter, so EdgeCount is O(1) instead of summing every list.
    private int _edges;
#endregion type

    /// <summary>
    /// Throw unless v is the id of an existing vertex.
    ///
    /// Every public method that takes a vertex id calls this first. Without it a bad id would either
    /// produce a confusing index error from deep inside the list, or — worse — silently do nothing,
    /// and the caller would believe the edge had been added.
    /// </summary>
    private void Check(int v)
    {
        if (v < 0 || v >= _adjacency.Count)
        {
            throw new ArgumentOutOfRangeException(nameof(v), v, "vertex id out of range");
        }
    }

    #region core
    /// <summary>
    /// Append a new vertex with no edges and return its id. O(1).
    ///
    /// The id is simply "how many vertices existed before this call", which is what makes
    /// _adjacency[id] a valid lookup afterwards.
    /// </summary>
    public int AddVertex()
    {
        _adjacency.Add(new List<int>());
        return _adjacency.Count - 1;
    }

    /// <summary>
    /// Add the directed edge from -&gt; to. O(degree of from).
    ///
    /// Adding an edge that already exists is a no-op. Without the HasEdge check below a repeated
    /// AddEdge would append a second copy of the same neighbour, and then every traversal would
    /// visit that vertex twice.
    /// </summary>
    public void AddEdge(int from, int to)
    {
        Check(from);
        Check(to);

        if (HasEdge(from, to))
        {
            return;
        }

        _adjacency[from].Add(to);
        _edges++;
    }

    /// <summary>
    /// Whether the directed edge from -&gt; to exists. O(degree of from).
    ///
    /// There is no index to jump to: we scan from's neighbour list. That scan is the price an
    /// adjacency list pays for using only O(V + E) memory.
    /// </summary>
    public bool HasEdge(int from, int to)
    {
        Check(from);
        Check(to);

        return _adjacency[from].Contains(to);
    }

    /// <summary>
    /// The out-neighbours of v, in the order the edges were added. O(1) to obtain.
    ///
    /// The list is handed back through IReadOnlyList&lt;int&gt;, so the caller can read the
    /// neighbours but cannot add to them behind the class's back.
    /// </summary>
    public IReadOnlyList<int> Neighbors(int v)
    {
        Check(v);

        return _adjacency[v];
    }
    #endregion core

    public int VertexCount => _adjacency.Count;

    public int EdgeCount => _edges;

    /// <summary>
    /// Whether the graph has no vertices at all.
    ///
    /// Note that "empty" means "no vertices". A graph with vertices but no edges is not empty, it
    /// just has EdgeCount == 0.
    /// </summary>
    public bool IsEmpty => _adjacency.Count == 0;
}
