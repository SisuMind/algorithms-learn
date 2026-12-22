#pragma once
/* #pragma once is the modern spelling; it does the same job as an include-guard
   macro: it guarantees this file is compiled only once. */

#include <cstddef>
#include <queue>
#include <stdexcept>
#include <vector>

namespace algods {

// region core
/*
 * Breadth-first search: explore a graph one ring at a time. Start at one vertex,
 * look at all of its neighbours, then all of *their* neighbours, and so on.
 * Picture a stone dropped in a pond -- everything the same distance from the
 * centre is touched by the same ripple.
 *
 * The graph is a plain adjacency list: adj[v] holds the out-neighbours of v, and
 * vertices are numbered 0 .. adj.size() - 1.
 *
 * Both functions are marked `inline` because they live in a header: without it,
 * including this file from two translation units would define the function twice
 * and the linker would complain.
 */

/* The distance reported for a vertex that has no path from the start vertex.
   -1 is safe: a real hop count is never negative, so it cannot collide. */
constexpr int kUnreachable = -1;

inline std::vector<int> bfs(const std::vector<std::vector<int>> &adj, int start) {
    /* Reject a start that is not a vertex id before touching the graph at all.
       C++ has exceptions, so a bad argument is thrown rather than returned --
       far harder for a caller to ignore than a bool. */
    if (start < 0 || static_cast<std::size_t>(start) >= adj.size()) {
        throw std::out_of_range("start vertex out of range");
    }

    /* visited[v] means "v has already been put in the queue". Allocating the whole
       vector up front costs O(V) and lets us test a vertex in one step, instead of
       scanning a list of seen vertices (which would be O(V) per test). */
    std::vector<bool> visited(adj.size(), false);

    /* Mark the start visited at the moment it goes INTO the queue, not when it
       comes out. Marking on dequeue is the classic BFS bug: a vertex would then be
       enqueued once per incoming edge, the queue could swell to O(E) entries, and a
       dense graph would silently turn a linear search into a quadratic one. */
    visited[static_cast<std::size_t>(start)] = true;

    /* std::queue is a real FIFO container adapter: push() adds at the back and
       front() / pop() take from the front, both in O(1). Never use pop_front() on a
       vector for this -- it shifts every remaining element over, so each dequeue
       would be O(n) and the whole search would degrade to O(V^2). */
    std::queue<int> queue;
    queue.push(start);
    std::vector<int> order;

    while (!queue.empty()) {
        /* Take the vertex that has been waiting longest. Everything enqueued later
           sits behind it, so vertices come out in non-decreasing distance from the
           start: first the whole distance-1 ring, then distance 2, ... */
        int v = queue.front();
        queue.pop();
        order.push_back(v);

        for (int w : adj[static_cast<std::size_t>(v)]) {
            /* A well-formed adjacency list never points outside 0 .. n-1. Skipping
               such an edge keeps a malformed input from reading past the end. */
            if (w < 0 || static_cast<std::size_t>(w) >= adj.size()) {
                continue;
            }
            if (visited[static_cast<std::size_t>(w)]) {
                continue;
            }
            /* Mark first, then enqueue. The two have to happen together, because the
               mark is exactly what stops the next edge enqueuing w again. */
            visited[static_cast<std::size_t>(w)] = true;
            queue.push(w);
        }
    }

    return order;
}

inline std::vector<int> bfs_distances(const std::vector<std::vector<int>> &adj, int start) {
    if (start < 0 || static_cast<std::size_t>(start) >= adj.size()) {
        throw std::out_of_range("start vertex out of range");
    }

    /* Here the distance vector doubles as the visited vector: kUnreachable means
       "not seen yet", so no separate visited vector is needed. */
    std::vector<int> dist(adj.size(), kUnreachable);
    dist[static_cast<std::size_t>(start)] = 0;

    std::queue<int> queue;
    queue.push(start);

    while (!queue.empty()) {
        int v = queue.front();
        queue.pop();
        for (int w : adj[static_cast<std::size_t>(v)]) {
            if (w < 0 || static_cast<std::size_t>(w) >= adj.size()) {
                continue;
            }
            if (dist[static_cast<std::size_t>(w)] != kUnreachable) {
                continue;
            }
            /* The first time we reach w is through v, and the queue guarantees v is
               at the smallest possible distance, so dist[v] + 1 is the length of a
               shortest path. That argument only works because every edge costs the
               same; a weighted graph needs Dijkstra instead. */
            dist[static_cast<std::size_t>(w)] = dist[static_cast<std::size_t>(v)] + 1;
            queue.push(w);
        }
    }

    return dist;
}
// endregion core

} // namespace algods
