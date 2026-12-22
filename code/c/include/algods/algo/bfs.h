#ifndef ALGODS_ALGO_BFS_H
#define ALGODS_ALGO_BFS_H

/* Header guard: it stops the same header being #included twice, which would define everything twice. */
#include <stdbool.h>
#include <stddef.h>

/*
 * Breadth-first search over a graph given as an adjacency list.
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

/* The distance reported for a vertex that has no path from the start vertex. */
#define BFS_UNREACHABLE (-1)

/*
 * bfs: write the visit order into out_order, which the caller must size to hold
 * at least n entries, and write how many vertices were reached into *out_len.
 *
 * C has no exceptions, so an error can only be signalled through a return value:
 * returns false when start is not a vertex id or when memory runs out, and in
 * that case out_order / *out_len are left untouched.
 */
bool bfs(size_t n, const int *const *adj, const size_t *deg, size_t start,
         int *out_order, size_t *out_len);

/*
 * bfs_distances: write into out_dist (caller-sized to n entries) the hop distance
 * from start to every vertex, or BFS_UNREACHABLE for the ones that cannot be reached.
 * Returns false when start is not a vertex id or when memory runs out.
 */
bool bfs_distances(size_t n, const int *const *adj, const size_t *deg, size_t start,
                   int *out_dist);

#endif /* ALGODS_ALGO_BFS_H */
