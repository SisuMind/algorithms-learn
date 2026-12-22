using System;
using System.Collections.Generic;

namespace AlgorithmsLearn;

/// <summary>
/// Depth-first search (DFS): go as deep as possible, then back up.
///
/// The graph is a plain adjacency list: adj[v] holds the out-neighbours of v,
/// and vertices are numbered 0 .. adj.Count - 1.
///
/// The visited set is mandatory. Without it, a cycle makes the search loop
/// forever. Both versions below return the order in which vertices were first
/// visited, and both only reach vertices reachable from start.
///
/// The whole difference from BFS is the pending container: a stack here
/// (last in, first out) goes deep; a queue goes wide.
/// </summary>
public static class Dfs
{
    #region core
    /// <summary>
    /// Recursive DFS from <paramref name="start"/>: the vertices in the order
    /// they are first visited. Time O(V + E), space O(V) plus call depth.
    /// </summary>
    /// <exception cref="ArgumentOutOfRangeException">start is not a vertex id.</exception>
    public static int[] Recursive(IReadOnlyList<IReadOnlyList<int>> adj, int start)
    {
        if (start < 0 || start >= adj.Count)
        {
            throw new ArgumentOutOfRangeException(nameof(start), "start vertex out of range");
        }

        var visited = new bool[adj.Count];
        var order = new List<int>();
        Visit(adj, start, visited, order);
        return order.ToArray();
    }

    private static void Visit(
        IReadOnlyList<IReadOnlyList<int>> adj,
        int vertex,
        bool[] visited,
        List<int> order)
    {
        // Mark on entry, not on exit: with a cycle, waiting until the end would
        // let the search come back to this vertex forever.
        visited[vertex] = true;
        order.Add(vertex);

        foreach (int next in adj[vertex])
        {
            // Out-of-range neighbours in the input are skipped rather than
            // throwing — the graph is data, and a malformed edge should not
            // crash a traversal.
            if (next >= 0 && next < adj.Count && !visited[next])
            {
                Visit(adj, next, visited, order);
            }
        }
    }

    /// <summary>
    /// Iterative DFS with an explicit stack. Same visit order as Recursive.
    /// Time O(V + E), space O(V). No recursion, so a deep graph cannot overflow
    /// the call stack.
    /// </summary>
    public static int[] Iterative(IReadOnlyList<IReadOnlyList<int>> adj, int start)
    {
        if (start < 0 || start >= adj.Count)
        {
            throw new ArgumentOutOfRangeException(nameof(start), "start vertex out of range");
        }

        var visited = new bool[adj.Count];
        var order = new List<int>();
        var stack = new Stack<int>();
        stack.Push(start);

        while (stack.Count > 0)
        {
            int vertex = stack.Pop();
            if (visited[vertex])
            {
                continue;
            }
            visited[vertex] = true;
            order.Add(vertex);

            // Push in reverse so the first neighbour is popped first, which
            // makes this produce exactly the recursive version's order.
            IReadOnlyList<int> neighbours = adj[vertex];
            for (int i = neighbours.Count - 1; i >= 0; i--)
            {
                int next = neighbours[i];
                if (next >= 0 && next < adj.Count && !visited[next])
                {
                    stack.Push(next);
                }
            }
        }

        return order.ToArray();
    }
    #endregion core
}
