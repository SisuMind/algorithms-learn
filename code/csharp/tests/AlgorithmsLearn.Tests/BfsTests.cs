using System;
using Xunit;

namespace AlgorithmsLearn.Tests;

public class BfsTests
{
    [Fact]
    public void ConnectedGraph()
    {
        #region usage
        // A six-vertex graph, written as an adjacency list: adj[v] is the list of
        // vertices you can step to from v.
        //
        //   0 -> 1, 2     1 -> 3     2 -> 3, 4     3 -> 5     4 -> 5     5 -> (nothing)
        int[][] adj =
        {
            new[] { 1, 2 },
            new[] { 3 },
            new[] { 3, 4 },
            new[] { 5 },
            new[] { 5 },
            Array.Empty<int>(),
        };

        // BFS takes everything at distance 1 before anything at distance 2, so it visits
        // 0, then 0's neighbours 1 and 2, then 3 and 4, and finally 5.
        int[] order = Bfs.Search(adj, 0); // 0 1 2 3 4 5

        // The same search also reports how many edges away each vertex is.
        int[] dist = Bfs.Distances(adj, 0); // 0 1 1 2 2 3
        #endregion usage

        Assert.Equal(new[] { 0, 1, 2, 3, 4, 5 }, order);
        Assert.Equal(new[] { 0, 1, 1, 2, 2, 3 }, dist);
    }

    [Fact]
    public void DisconnectedGraphReportsUnreachable()
    {
        // 0 <-> 1 is one component, 3 <-> 4 is another, and 2 is all on its own.
        int[][] adj =
        {
            new[] { 1 },
            new[] { 0 },
            Array.Empty<int>(),
            new[] { 4 },
            new[] { 3 },
        };

        // Starting at 0 only ever reaches 0 and 1; the other three are never touched.
        Assert.Equal(new[] { 0, 1 }, Bfs.Search(adj, 0));
        Assert.Equal(
            new[] { 0, 1, Bfs.Unreachable, Bfs.Unreachable, Bfs.Unreachable },
            Bfs.Distances(adj, 0));

        // The other component only shows up when the start is inside it.
        Assert.Equal(new[] { 3, 4 }, Bfs.Search(adj, 3));
        Assert.Equal(
            new[] { Bfs.Unreachable, Bfs.Unreachable, Bfs.Unreachable, 0, 1 },
            Bfs.Distances(adj, 3));
    }

    [Fact]
    public void CycleIsVisitedOnlyOnce()
    {
        // 0 -> 1 -> 2 -> 0 is a three-step loop.
        int[][] adj = { new[] { 1 }, new[] { 2 }, new[] { 0 } };

        Assert.Equal(new[] { 0, 1, 2 }, Bfs.Search(adj, 0));
        Assert.Equal(new[] { 0, 1, 2 }, Bfs.Distances(adj, 0));

        // Starting in the middle rotates the visit order but keeps the distances honest.
        Assert.Equal(new[] { 1, 2, 0 }, Bfs.Search(adj, 1));
        Assert.Equal(new[] { 2, 0, 1 }, Bfs.Distances(adj, 1));
    }

    [Fact]
    public void SingleVertexWithoutEdges()
    {
        // The smallest possible graph: one vertex and nothing else.
        int[][] adj = { Array.Empty<int>() };
        Assert.Equal(new[] { 0 }, Bfs.Search(adj, 0));
        Assert.Equal(new[] { 0 }, Bfs.Distances(adj, 0));
    }

    [Fact]
    public void StartAtTheLastVertex()
    {
        // The last index is a valid start, and here it is a dead end.
        int[][] adj =
        {
            new[] { 1, 2 },
            new[] { 3 },
            new[] { 3, 4 },
            new[] { 5 },
            new[] { 5 },
            Array.Empty<int>(),
        };

        Assert.Equal(new[] { 5 }, Bfs.Search(adj, 5));
        Assert.Equal(
            new[] { Bfs.Unreachable, Bfs.Unreachable, Bfs.Unreachable, Bfs.Unreachable, Bfs.Unreachable, 0 },
            Bfs.Distances(adj, 5));
    }

    [Fact]
    public void OutOfRangeStartThrows()
    {
        // A start that is not a vertex id must be refused, never silently clamped.
        int[][] adj = { new[] { 1 }, new[] { 0 } };

        Assert.Throws<ArgumentOutOfRangeException>(() => Bfs.Search(adj, 2));
        Assert.Throws<ArgumentOutOfRangeException>(() => Bfs.Search(adj, -1));
        Assert.Throws<ArgumentOutOfRangeException>(() => Bfs.Distances(adj, 2));
        Assert.Throws<ArgumentOutOfRangeException>(() => Bfs.Distances(adj, -1));
    }

    [Fact]
    public void ShortestDistanceBeatsLongerPath()
    {
        // Vertex 4 has two paths from 0: one of length 3 (0 -> 1 -> 3 -> 4) and one of
        // length 2 (0 -> 2 -> 4). A search that followed the first path it happened to
        // find would report 3.
        int[][] adj =
        {
            new[] { 1, 2 },
            new[] { 3 },
            new[] { 4 },
            new[] { 4 },
            Array.Empty<int>(),
        };

        Assert.Equal(new[] { 0, 1, 1, 2, 2 }, Bfs.Distances(adj, 0));
        Assert.Equal(new[] { 0, 1, 2, 3, 4 }, Bfs.Search(adj, 0));
    }
}
