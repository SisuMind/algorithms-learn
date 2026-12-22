#include "algods/algo/bfs.h"

#include <stdlib.h> /* malloc / calloc / free all come from here */

/*
 * Breadth-first search: explore a graph one ring at a time. Start at one vertex,
 * look at all of its neighbours, then all of *their* neighbours, and so on.
 * Picture a stone dropped in a pond -- everything the same distance from the
 * centre is touched by the same ripple.
 *
 * The whole difference from a depth-first search is the container the pending
 * vertices wait in: a queue here (first in, first out), so the search goes wide.
 */

// region core
bool bfs(size_t n, const int *const *adj, const size_t *deg, size_t start,
         int *out_order, size_t *out_len) {
    /* Reject a start that is not a vertex id before touching the graph at all. */
    if (start >= n) {
        return false;
    }

    /*
     * Both arrays are sized n on purpose. Because a vertex is marked visited the
     * moment it goes INTO the queue, it can never be enqueued twice, so at most
     * n entries ever exist. Marking on dequeue instead would let the same vertex
     * in once per incoming edge and the queue could swell to O(E) -- that is the
     * classic BFS bug.
     */
    bool *visited = calloc(n, sizeof(bool));
    int *queue = malloc(n * sizeof(int));
    if (visited == NULL || queue == NULL) {
        /* free(NULL) is a safe no-op, so one call covers whichever one failed. */
        free(visited);
        free(queue);
        return false;
    }

    /*
     * The queue is an array plus two indices instead of a shifting array:
     *   head = the slot the next dequeue reads from
     *   tail = the first free slot the next enqueue writes to
     * Copying the remaining elements down after every dequeue would be O(n) per
     * step and quietly turn the whole search into O(V^2).
     */
    size_t head = 0;
    size_t tail = 0;
    visited[start] = true;
    queue[tail++] = start;

    size_t count = 0;
    while (head < tail) {
        /* Take the vertex that has been waiting longest. Everything enqueued later
           sits behind it, so vertices come out in non-decreasing distance from
           the start: first the whole distance-1 ring, then distance 2, ... */
        int v = queue[head++];
        out_order[count++] = v;

        const int *neighbours = adj[v];
        size_t d = deg[v];
        for (size_t i = 0; i < d; i++) {
            int w = neighbours[i];
            /* A well-formed adjacency list never points outside 0 .. n-1. Skipping
               such an edge keeps a malformed input from reading foreign memory. */
            if (w < 0 || (size_t)w >= n) {
                continue;
            }
            if (visited[w]) {
                continue;
            }
            /* Mark first, then enqueue. The two have to happen together, because
               the mark is exactly what stops the next edge enqueuing w again. */
            visited[w] = true;
            queue[tail++] = w;
        }
    }

    *out_len = count;
    free(visited);
    free(queue);
    return true;
}

bool bfs_distances(size_t n, const int *const *adj, const size_t *deg, size_t start,
                   int *out_dist) {
    if (start >= n) {
        return false;
    }

    int *queue = malloc(n * sizeof(int));
    if (queue == NULL) {
        return false;
    }

    /* Here the distance array doubles as the visited array: BFS_UNREACHABLE means
       "not seen yet", so no separate visited array is needed. */
    for (size_t i = 0; i < n; i++) {
        out_dist[i] = BFS_UNREACHABLE;
    }
    out_dist[start] = 0;

    size_t head = 0;
    size_t tail = 0;
    queue[tail++] = start;

    while (head < tail) {
        int v = queue[head++];
        const int *neighbours = adj[v];
        size_t d = deg[v];
        for (size_t i = 0; i < d; i++) {
            int w = neighbours[i];
            if (w < 0 || (size_t)w >= n) {
                continue;
            }
            if (out_dist[w] != BFS_UNREACHABLE) {
                continue;
            }
            /* The first time we reach w is through v, and the queue guarantees v is
               at the smallest possible distance, so out_dist[v] + 1 is the length
               of a shortest path. That argument only works because every edge costs
               the same; a weighted graph needs Dijkstra instead. */
            out_dist[w] = out_dist[v] + 1;
            queue[tail++] = w;
        }
    }

    free(queue);
    return true;
}
// endregion core
