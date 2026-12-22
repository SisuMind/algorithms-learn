#include "algods/algo/dfs.h"

#include <stdlib.h> /* malloc / calloc / realloc / free all come from here */

/*
 * Depth-first search: go as deep as you can, and only when you hit a dead end do
 * you back up and try the next branch. Picture a maze -- at every junction you
 * take the first corridor you have not walked yet, and you only walk back when
 * that corridor runs out.
 *
 * Both functions below must produce exactly the same visit order, so the
 * iterative one has to reproduce two things the recursion gets for free:
 * neighbours are taken front to back, and a vertex is recorded the first time it
 * is reached rather than the first time it is scheduled.
 */

/* Everything the recursive helper needs, bundled so it takes one pointer
   instead of four arguments on every call. */
typedef struct {
    const int *const *adj;
    const size_t *deg;
    bool *visited;
    int *order;
    size_t count;
} DfsCtx;

/*
 * The recursive step: record v, then dive into each unvisited neighbour.
 *
 * Marking visited before recursing is what makes the search terminate. Drop that
 * one line and a graph containing 0 -> 1 -> 2 -> 0 walks that loop until the
 * process runs out of stack.
 */
static void dfs_visit(DfsCtx *ctx, size_t v) {
    ctx->visited[v] = true;
    ctx->order[ctx->count++] = (int)v;

    const int *neighbours = ctx->adj[v];
    size_t d = ctx->deg[v];
    /* Neighbours are taken in insertion order, front to back. That is what gives
       DFS its "first corridor, then second corridor" shape. */
    for (size_t i = 0; i < d; i++) {
        int w = neighbours[i];
        /* A well-formed adjacency list never points outside 0 .. n-1. Skipping
           such an edge keeps a malformed input from reading foreign memory. */
        if (w < 0) {
            continue;
        }
        if (!ctx->visited[(size_t)w]) {
            dfs_visit(ctx, (size_t)w);
        }
    }
}

/* A growable stack of vertex ids, used only by the iterative version. */
typedef struct {
    size_t *data;
    size_t len;
    size_t cap;
} VertexStack;

/*
 * Push one vertex. Returns false when memory runs out, and guarantees the stack
 * is left exactly as it was.
 *
 * The capacity doubles rather than growing by one each time: growing by one
 * would copy the whole stack on every push, making n pushes cost O(n^2) in total.
 */
static bool vstack_push(VertexStack *s, size_t v) {
    if (s->len == s->cap) {
        size_t cap = s->cap == 0 ? 8 : s->cap * 2;
        /* realloc returns NULL when it fails but does NOT free the original
           block, so the result has to be caught in a temporary and assigned only
           on success -- otherwise the only pointer to that memory is lost. */
        size_t *data = realloc(s->data, cap * sizeof(size_t));
        if (data == NULL) {
            return false;
        }
        s->data = data;
        s->cap = cap;
    }
    s->data[s->len++] = v;
    return true;
}

/* free(NULL) is a safe no-op, so an unused stack needs no special case. */
static void vstack_free(VertexStack *s) {
    free(s->data);
    s->data = NULL;
    s->len = 0;
    s->cap = 0;
}

// region core
bool dfs_recursive(size_t n, const int *const *adj, const size_t *deg, size_t start,
                   int *out_order, size_t *out_len) {
    /* Reject a start that is not a vertex id before touching the graph at all. */
    if (start >= n) {
        return false;
    }

    /* visited is sized n and allocated in one go: that costs O(V) once and lets
       every "have I seen this vertex?" question be answered in one step. Scanning
       a list of seen vertices instead would be O(V) per question and would turn
       the whole search into O(V * (V + E)). calloc also zeroes it, so no vertex
       starts out marked. */
    bool *visited = calloc(n, sizeof(bool));
    if (visited == NULL) {
        return false;
    }

    DfsCtx ctx = {adj, deg, visited, out_order, 0};
    dfs_visit(&ctx, start);

    free(visited); /* forget this line and every call leaks n bytes */
    *out_len = ctx.count;
    return true;
}

bool dfs_iterative(size_t n, const int *const *adj, const size_t *deg, size_t start,
                   int *out_order, size_t *out_len) {
    /* Same guard as the recursive version, for the same reason. */
    if (start >= n) {
        return false;
    }

    bool *visited = calloc(n, sizeof(bool));
    if (visited == NULL) {
        return false;
    }

    /*
     * The stack cannot be sized n and left at that. A vertex is marked visited
     * when it is POPPED, not when it is pushed, so the same vertex can
     * legitimately sit on the stack several times -- once per edge that pointed
     * at it before it was reached. A growable stack handles that without us
     * having to add up the edges first.
     */
    VertexStack stack = {NULL, 0, 0};
    bool ok = vstack_push(&stack, start);
    size_t count = 0;

    while (ok && stack.len > 0) {
        /* --stack.len decrements first and then reads, so this is the top. */
        size_t v = stack.data[--stack.len];

        /* A duplicate copy of a vertex we have already expanded. Not an error --
           it is exactly what happens when two different edges pointed at the
           same not-yet-visited vertex. */
        if (visited[v]) {
            continue;
        }
        visited[v] = true;
        out_order[count++] = (int)v;

        /*
         * Neighbours are pushed in REVERSE order. A stack hands back the last
         * thing pushed, so pushing a, b, c would expand c first while the
         * recursion above expands a first. Walking the row backwards puts a on
         * top, and the two orders then match exactly.
         */
        const int *neighbours = adj[v];
        size_t d = deg[v];
        for (size_t i = d; i-- > 0;) {
            int w = neighbours[i];
            /* A well-formed adjacency list never points outside 0 .. n-1. */
            if (w < 0) {
                continue;
            }
            /* Skipping vertices already known to be visited keeps the stack from
               filling with entries that would only be thrown away on pop. */
            if (visited[(size_t)w]) {
                continue;
            }
            if (!vstack_push(&stack, (size_t)w)) {
                ok = false;
                break;
            }
        }
    }

    /* Both allocations must be released on every path, including the failure
       one, or a long-running service leaks on each bad input. */
    vstack_free(&stack);
    free(visited);

    if (!ok) {
        return false;
    }
    *out_len = count;
    return true;
}
// endregion core
