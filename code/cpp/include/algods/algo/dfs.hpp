#pragma once
/* #pragma once is the modern spelling; it does the same job as an include-guard
   macro: it guarantees this file is compiled only once. */

#include <cstddef>
#include <stdexcept>
#include <vector>

namespace algods {

// region core
/*
 * Depth-first search: go as deep as you can, and only when you hit a dead end do
 * you back up and try the next branch. Picture a maze -- at every junction you
 * take the first corridor you have not walked yet, and you only walk back when
 * that corridor runs out.
 *
 * The graph arrives as an adjacency list, not as a graph object: adj[v] holds the
 * out-neighbours of vertex v in insertion order, and vertices are numbered
 * 0 .. adj.size() - 1.
 */
namespace detail {

/*
 * The recursive step: record v, then dive into each unvisited neighbour.
 *
 * Marking visited before recursing is what makes the search terminate. Drop that
 * one line and a graph containing 0 -> 1 -> 2 -> 0 walks that loop until the
 * process runs out of stack.
 */
inline void dfs_visit(const std::vector<std::vector<int>> &adj, std::size_t v,
                      std::vector<bool> &visited, std::vector<int> &order) {
    visited[v] = true;
    order.push_back(static_cast<int>(v));

    /* Neighbours are taken in insertion order, front to back. That is what gives
       DFS its "first corridor, then second corridor" shape. */
    for (const int w : adj[v]) {
        /* A well-formed adjacency list never points outside 0 .. n-1. Skipping
           such an edge keeps a malformed input from reading foreign memory. */
        if (w < 0 || static_cast<std::size_t>(w) >= adj.size()) {
            continue;
        }
        if (!visited[static_cast<std::size_t>(w)]) {
            dfs_visit(adj, static_cast<std::size_t>(w), visited, order);
        }
    }
}

} // namespace detail

/*
 * dfs_recursive: return the vertices in the order depth-first search first
 * reaches them. Only the vertices reachable from start are returned, so a
 * disconnected graph gives back just the component start sits in.
 *
 * Time complexity O(V + E), space O(V), where V is the number of vertices and
 * E the number of edges. Throws std::out_of_range when start is not a vertex id.
 */
inline std::vector<int> dfs_recursive(const std::vector<std::vector<int>> &adj, int start) {
    /* Reject a start that is not a vertex id before touching the graph at all.
       Without this check a negative start would be cast to a huge size_t and
       blow up on the first index, with a message that says nothing about which
       argument was actually wrong. C++ has exceptions, so an out-of-range start
       is a caller mistake and simply throws. */
    if (start < 0 || static_cast<std::size_t>(start) >= adj.size()) {
        throw std::out_of_range("start vertex out of range");
    }

    /* visited is sized n and allocated in one go: that costs O(V) once and lets
       every "have I seen this vertex?" question be answered in one step. Scanning
       a list of seen vertices instead would be O(V) per question and would turn
       the whole search into O(V * (V + E)). */
    std::vector<bool> visited(adj.size(), false);
    std::vector<int> order;

    detail::dfs_visit(adj, static_cast<std::size_t>(start), visited, order);
    return order;
}

/*
 * dfs_iterative: the same search driven by an explicit stack instead of the call
 * stack, producing exactly the same visit order.
 *
 * The explicit stack is why this version exists: a graph that is one long chain
 * of a million vertices would make the recursive version recurse a million
 * levels deep and overflow the call stack.
 *
 * Two details make the order come out identical to the recursive version:
 *
 *   1. Neighbours are pushed in REVERSE order. A stack hands back the last thing
 *      pushed, so pushing a, b, c would expand c first while the recursion above
 *      expands a first. Pushing c, then b, then a puts a on top.
 *   2. A vertex is marked visited when it is POPPED, not when it is pushed. The
 *      same vertex can therefore sit on the stack several times; the first copy
 *      to pop is the one that counts and the later copies are discarded.
 */
inline std::vector<int> dfs_iterative(const std::vector<std::vector<int>> &adj, int start) {
    /* Same guard as the recursive version, for the same reasons. */
    if (start < 0 || static_cast<std::size_t>(start) >= adj.size()) {
        throw std::out_of_range("start vertex out of range");
    }

    std::vector<bool> visited(adj.size(), false);
    std::vector<int> order;

    /* A vector used as a stack: push_back pushes, back() reads the top, pop_back
       removes it. All three are amortised O(1); using the front of the vector
       instead would shift every element and cost O(n) per step. */
    std::vector<std::size_t> stack;
    stack.push_back(static_cast<std::size_t>(start));

    while (!stack.empty()) {
        /* Copy the top out BEFORE pop_back, because pop_back returns nothing. */
        const std::size_t v = stack.back();
        stack.pop_back();

        /* A duplicate copy of a vertex we have already expanded. Not an error --
           it is exactly what happens when two different edges pointed at the
           same not-yet-visited vertex. */
        if (visited[v]) {
            continue;
        }
        visited[v] = true;
        order.push_back(static_cast<int>(v));

        /* Walk the row backwards so the first neighbour ends up on top. */
        const std::vector<int> &neighbours = adj[v];
        for (std::size_t i = neighbours.size(); i-- > 0;) {
            const int w = neighbours[i];
            /* A well-formed adjacency list never points outside 0 .. n-1. */
            if (w < 0 || static_cast<std::size_t>(w) >= adj.size()) {
                continue;
            }
            /* Skipping vertices already known to be visited keeps the stack from
               filling with entries that would only be thrown away on pop. */
            if (visited[static_cast<std::size_t>(w)]) {
                continue;
            }
            stack.push_back(static_cast<std::size_t>(w));
        }
    }

    return order;
}
// endregion core

} // namespace algods
