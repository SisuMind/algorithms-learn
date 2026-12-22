using System;
using System.Collections.Generic;
using Xunit;

namespace AlgorithmsLearn.Tests;

public class GraphTests
{
    [Fact]
    public void DirectedEdgesAndInsertionOrder()
    {
        var g = new Graph();
        Assert.True(g.IsEmpty);

        #region usage
        // Three vertices, so their ids are 0, 1, 2. AddVertex hands ids out in order.
        int a = g.AddVertex(); // 0
        int b = g.AddVertex(); // 1
        int c = g.AddVertex(); // 2

        g.AddEdge(a, b); // 0 -> 1
        g.AddEdge(a, c); // 0 -> 2
        g.AddEdge(b, c); // 1 -> 2

        // Adding the same edge a second time must change nothing.
        g.AddEdge(a, b);

        // Neighbours come back in insertion order: 1 was added before 2.
        IReadOnlyList<int> outNeighbors = g.Neighbors(a); // { 1, 2 }

        // The edge exists in one direction only — this is what "directed" means.
        Assert.True(g.HasEdge(a, b));
        Assert.False(g.HasEdge(b, a));
        #endregion usage

        Assert.Equal(2, outNeighbors.Count);
        Assert.Equal(b, outNeighbors[0]);
        Assert.Equal(c, outNeighbors[1]);
        Assert.Equal(3, g.VertexCount);
        Assert.Equal(3, g.EdgeCount); // still 3, not 4: the duplicate was ignored
        Assert.False(g.IsEmpty);
    }

    [Fact]
    public void DuplicateEdgeIsANoOp()
    {
        // Adding the same edge twice must not grow the neighbour list or the edge counter.
        var g = new Graph();
        int a = g.AddVertex();
        int b = g.AddVertex();

        g.AddEdge(a, b);
        int before = g.EdgeCount;
        g.AddEdge(a, b);
        g.AddEdge(a, b);

        Assert.Equal(before, g.EdgeCount);
        Assert.Equal(1, g.Neighbors(a).Count); // one entry, not three
        Assert.Equal(b, g.Neighbors(a)[0]);
    }

    [Fact]
    public void OutOfRangeVertexIdIsRejected()
    {
        // A vertex id that does not exist must throw rather than be silently ignored.
        var g = new Graph();
        g.AddVertex(); // only vertex 0 exists

        Assert.Throws<ArgumentOutOfRangeException>(() => g.AddEdge(0, 99));
        Assert.Throws<ArgumentOutOfRangeException>(() => g.AddEdge(-1, 0));
        Assert.Throws<ArgumentOutOfRangeException>(() => g.Neighbors(99));
        Assert.Throws<ArgumentOutOfRangeException>(() => g.HasEdge(0, 99));

        // Nothing was written by the failed calls.
        Assert.Equal(0, g.EdgeCount);
    }

    [Fact]
    public void UndirectedGraphIsTwoDirectedEdges()
    {
        // An undirected edge u-v is modelled as both u -> v and v -> u.
        var g = new Graph();
        int u = g.AddVertex();
        int v = g.AddVertex();

        g.AddEdge(u, v);
        g.AddEdge(v, u);

        Assert.True(g.HasEdge(u, v));
        Assert.True(g.HasEdge(v, u));
        Assert.Equal(2, g.EdgeCount); // two directed edges, not one
    }

    [Fact]
    public void IsolatedVertexHasNoNeighbors()
    {
        // A vertex with no outgoing edges is perfectly legal; its neighbour list is empty.
        var g = new Graph();
        int lonely = g.AddVertex();
        int other = g.AddVertex();
        g.AddEdge(other, lonely); // an incoming edge does not create an outgoing one

        Assert.Equal(0, g.Neighbors(lonely).Count);
        Assert.Equal(2, g.VertexCount);
        Assert.Equal(1, g.EdgeCount);
    }
}
