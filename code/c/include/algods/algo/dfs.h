#ifndef ALGODS_ALGO_DFS_H
#define ALGODS_ALGO_DFS_H

/* Header guard: it stops the same header being #included twice, which would define everything twice. */
#include <stdbool.h>
#include <stddef.h>

/*
 * Depth-first search over a graph given as an adjacency list.
 *
 * The whole algorithm in one sentence: go as deep as you can, and only when you
 * hit a dead end do you back up and try the next branch. Picture a maze: at every
 * junction you take the first corridor you have not walked yet, and you only walk
 * back when you run out of corridors.
 *
 * C has no vectors, so the graph arrives in three pieces:
 *
 *   n:    how many vertices there are; they are numbered 0 .. n-1
 *   adj:  adj[v] points at the out-neighbours of vertex v, in insertion order
 *   deg:  deg[v] says how many neighbours adj[v] actually holds
 *
 * That is the same shape the other five languages pass as a list of lists; here
 * it is just spelled out, because C has to be told the length of every row.
 */

/*
 * dfs_recursive: depth-first search by calling itself. Writes the visit order
 * into out_order, which the caller must size to hold at least n entries, and
 * writes how many vertices were reached into *out_len.
 *
 * Only the vertices reachable from start are reported, so a disconnected graph
 * gives back just the component start sits in.
 *
 * C has no exceptions, so an error can only be signalled through a return value:
 * returns false when start is not a vertex id or when memory runs out, and in
 * that case out_order / *out_len are left untouched.
 */
bool dfs_recursive(size_t n, const int *const *adj, const size_t *deg, size_t start,
                   int *out_order, size_t *out_len);

/*
 * dfs_iterative: the same search driven by an explicit stack instead of the call
 * stack, producing exactly the same visit order.
 *
 * The explicit stack is why this version exists: a graph that is one long chain
 * of a million vertices would make the recursive version recurse a million
 * levels deep and overflow the call stack.
 *
 * Same contract as dfs_recursive: out_order must hold at least n entries, and
 * false means start was not a vertex id or memory ran out.
 */
bool dfs_iterative(size_t n, const int *const *adj, const size_t *deg, size_t start,
                   int *out_order, size_t *out_len);

#endif /* ALGODS_ALGO_DFS_H */
