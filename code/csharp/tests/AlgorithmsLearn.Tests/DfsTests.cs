using System;
using System.Collections.Generic;
using Xunit;

namespace AlgorithmsLearn.Tests;

public class DfsTests
{
    // A connected graph: 0 -> 1 -> 2 -> 0 is a cycle, plus a branch to 3.
    private static readonly IReadOnlyList<IReadOnlyList<int>> Cyclic = new[]
    {
        (IReadOnlyList<int>)new[] { 1, 3 },
        (IReadOnlyList<int>)new[] { 2 },
        (IReadOnlyList<int>)new[] { 0 },
        (IReadOnlyList<int>)Array.Empty<int>(),
    };

    [Fact]
    public void BothVersionsAgreeOnACyclicGraph()
    {
        #region usage
        int[] recursive = Dfs.Recursive(Cyclic, 0);
        int[] iterative = Dfs.Iterative(Cyclic, 0);
        #endregion usage

        // Visiting 0 first, then its first neighbour 1 and 1's neighbour 2,
        // then back to 3. The cycle must not cause a second visit of 0.
        Assert.Equal(new[] { 0, 1, 2, 3 }, recursive);
        Assert.Equal(recursive, iterative);
    }

    [Fact]
    public void OnlyReachableVerticesAreVisited()
    {
        var disconnected = new[]
        {
            (IReadOnlyList<int>)new[] { 1 },
            (IReadOnlyList<int>)Array.Empty<int>(),
            (IReadOnlyList<int>)new[] { 3 },
            (IReadOnlyList<int>)Array.Empty<int>(),
        };

        Assert.Equal(new[] { 2, 3 }, Dfs.Recursive(disconnected, 2));
        Assert.Equal(new[] { 2, 3 }, Dfs.Iterative(disconnected, 2));
    }

    [Fact]
    public void SingleVertexAndLastStart()
    {
        var single = new[] { (IReadOnlyList<int>)Array.Empty<int>() };
        Assert.Equal(new[] { 0 }, Dfs.Recursive(single, 0));

        Assert.Equal(new[] { 3 }, Dfs.Recursive(Cyclic, 3));
        Assert.Equal(new[] { 3 }, Dfs.Iterative(Cyclic, 3));
    }

    [Fact]
    public void InvalidStartThrows()
    {
        Assert.Throws<ArgumentOutOfRangeException>(() => Dfs.Recursive(Cyclic, -1));
        Assert.Throws<ArgumentOutOfRangeException>(() => Dfs.Recursive(Cyclic, 99));
        Assert.Throws<ArgumentOutOfRangeException>(() => Dfs.Iterative(Cyclic, 99));
    }
}
