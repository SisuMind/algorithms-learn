using System;
using System.Collections.Generic;

namespace AlgorithmsLearn;

/// <summary>
/// Breadth-first search (BFS): explore a graph one ring at a time.
///
/// Start at one vertex, look at all of its neighbours, then all of *their* neighbours,
/// and so on. Picture a stone dropped in a pond: the ripples spread outwards, and
/// everything the same distance from the centre is touched by the same ripple.
///
/// The graph is a plain adjacency list, not a graph object: adj[v] holds the
/// out-neighbours of vertex v, and vertices are numbered 0 .. adj.Count - 1.
///
/// The whole difference between BFS and a depth-first search is the container the
/// pending vertices wait in: a queue here (first in, first out), so the search goes
/// wide; a depth-first search uses a stack (last in, first out) and goes deep.
/// </summary>
public static class Bfs
{
    #region core
    /// <summary>
    /// The distance reported for a vertex that has no path from the start vertex.
    /// -1 is safe: a real hop count is never negative, so it cannot collide.
    /// </summary>
    public const int Unreachable = -1;

    /// <summary>
    /// Breadth-first search from <paramref name="start"/>: the vertices in the order
    /// they are reached. Time O(V + E), space O(V).
    /// </summary>
    /// <exception cref="ArgumentOutOfRangeException">start is not a vertex id.</exception>
    public static int[] Search(IReadOnlyList<IReadOnlyList<int>> adj, int start)
    {
        // Reject a start that is not a vertex id before touching the graph at all.
        // The built-in exception for an out-of-range index would fire much later and
        // would not mention the start vertex, so we throw a clearer one ourselves.
        if (start < 0 || start >= adj.Count)
        {
            throw new ArgumentOutOfRangeException(nameof(start), "start vertex out of range");
        }

        // visited[v] means "v has already been put in the queue". Allocating the whole
        // array up front costs O(V) and lets us test a vertex in one step, instead of
        // scanning a list of seen vertices (which would be O(V) per test).
        var visited = new bool[adj.Count];

        // Mark the start visited at the moment it goes INTO the queue, not when it comes
        // out. Marking on dequeue is the classic BFS bug: a vertex would then be enqueued
        // once per incoming edge, the queue could swell to O(E) entries, and a dense graph
        // would silently turn a linear search into a quadratic one.
        visited[start] = true;

        // Queue<int> is a real FIFO: Enqueue adds at the back and Dequeue takes from the
        // front, both in O(1). List.RemoveAt(0) would shift every remaining element over,
        // so each dequeue would be O(n) and the whole search would degrade to O(V^2).
        var queue = new Queue<int>();
        queue.Enqueue(start);
        var order = new List<int>();

        while (queue.Count > 0)
        {
            // Take the vertex that has been waiting longest. Everything enqueued later sits
            // behind it, so vertices come out in non-decreasing distance from the start:
            // first the whole distance-1 ring, then distance 2, and so on.
            int v = queue.Dequeue();
            order.Add(v);

            foreach (int w in adj[v])
            {
                // A well-formed adjacency list never points outside 0 .. n-1. Skipping such
                // an edge keeps a malformed input from throwing deep inside the loop.
                if (w < 0 || w >= adj.Count)
                {
                    continue;
                }
                if (visited[w])
                {
                    continue;
                }
                // Mark first, then enqueue. The two have to happen together, because the
                // mark is exactly what stops the next edge enqueuing w again.
                visited[w] = true;
                queue.Enqueue(w);
            }
        }

        return order.ToArray();
    }

    /// <summary>
    /// The hop distance from <paramref name="start"/> to every vertex, or
    /// <see cref="Unreachable"/> for the ones that cannot be reached.
    /// Time O(V + E), space O(V).
    /// </summary>
    /// <exception cref="ArgumentOutOfRangeException">start is not a vertex id.</exception>
    public static int[] Distances(IReadOnlyList<IReadOnlyList<int>> adj, int start)
    {
        if (start < 0 || start >= adj.Count)
        {
            throw new ArgumentOutOfRangeException(nameof(start), "start vertex out of range");
        }

        // Here the distance array doubles as the visited array: Unreachable means "not seen
        // yet", so no separate visited array is needed.
        var dist = new int[adj.Count];
        Array.Fill(dist, Unreachable);
        dist[start] = 0;

        var queue = new Queue<int>();
        queue.Enqueue(start);

        while (queue.Count > 0)
        {
            int v = queue.Dequeue();
            foreach (int w in adj[v])
            {
                if (w < 0 || w >= adj.Count)
                {
                    continue;
                }
                if (dist[w] != Unreachable)
                {
                    continue;
                }
                // The first time we reach w is through v, and the queue guarantees v is at
                // the smallest possible distance, so dist[v] + 1 is the length of a shortest
                // path. That argument only works because every edge costs the same; a
                // weighted graph needs Dijkstra instead.
                dist[w] = dist[v] + 1;
                queue.Enqueue(w);
            }
        }

        return dist;
    }
    #endregion core
}
