#include "algods/ds/graph.h"

#include <stdlib.h> /* malloc / realloc / free all come from here */

/*
 * The neighbour list is the same shape as a dynamic array: one block plus a length
 * and a capacity. The functions below are file-local (static) because nothing outside
 * this file needs them — IntList is an implementation detail of Graph.
 */
static void int_list_init(IntList *l) {
    l->items = NULL;
    l->len = 0;
    l->cap = 0;
}

static void int_list_free(IntList *l) {
    /* free(NULL) is a safe no-op, so an empty list needs no special case. */
    free(l->items);
    /* Null the pointer so a later stray use cannot touch the freed memory (use-after-free). */
    l->items = NULL;
    l->len = 0;
    l->cap = 0;
}

/*
 * Grow. The capacity doubles rather than going up by 1 each time.
 *
 * Why double? Growing by 1 would mean one reallocation per neighbour, and every
 * reallocation copies the neighbours already stored, so filling a list of n
 * neighbours would cost 1 + 2 + ... + n ~ n^2/2. Doubling needs only log2(n)
 * reallocations and copies about 2n entries in total, so the cost amortised over
 * each push stays O(1).
 */
static bool int_list_grow(IntList *l) {
    size_t cap = l->cap == 0 ? 4 : l->cap * 2;

    /*
     * realloc returns NULL when it fails, but it does NOT free the original block.
     * So we cannot simply write l->items = realloc(l->items, ...) -- on failure
     * l->items would be overwritten with NULL and the original data would leak for good.
     * The right way is to catch the result in a temporary pointer and assign only on success.
     */
    int *items = realloc(l->items, cap * sizeof(int));
    if (items == NULL) {
        return false;
    }
    l->items = items;
    l->cap = cap;
    return true;
}

static bool int_list_contains(const IntList *l, int value) {
    /* A plain scan: there is no index to jump to, which is exactly the trade-off an
       adjacency list makes for using O(V + E) memory instead of O(V^2). */
    for (size_t i = 0; i < l->len; i++) {
        if (l->items[i] == value) {
            return true;
        }
    }
    return false;
}

static bool int_list_push(IntList *l, int value) {
    /* Grow only when it is full. Note the short-circuit of &&: while there is room,
       int_list_grow is never called. */
    if (l->len == l->cap && !int_list_grow(l)) {
        return false;
    }
    l->items[l->len++] = value;
    return true;
}

/*
 * Is v the id of a vertex that exists? The cast to size_t is only reached once we know
 * v is not negative, otherwise a negative id would wrap to a huge unsigned value and
 * slip past the comparison.
 */
static bool graph_valid(const Graph *g, int v) {
    return v >= 0 && (size_t)v < g->vertex_count;
}

void graph_init(Graph *g) {
    g->lists = NULL;
    g->vertex_count = 0;
    g->vertex_cap = 0;
    g->edge_count = 0;
}

void graph_free(Graph *g) {
    /* Free the inner blocks first. Doing it the other way round would lose the only
       pointers to them and leak one block per vertex. */
    for (size_t i = 0; i < g->vertex_count; i++) {
        int_list_free(&g->lists[i]);
    }
    free(g->lists);
    g->lists = NULL;
    g->vertex_count = 0;
    g->vertex_cap = 0;
    g->edge_count = 0;
}

// region core
bool graph_add_vertex(Graph *g, int *out_id) {
    if (g->vertex_count == g->vertex_cap) {
        /* Same doubling trick as int_list_grow, one level up: this array holds the
           per-vertex lists, and it has to grow as vertices are added. */
        size_t cap = g->vertex_cap == 0 ? 4 : g->vertex_cap * 2;
        IntList *lists = realloc(g->lists, cap * sizeof(IntList));
        if (lists == NULL) {
            return false; /* out of memory; the graph is untouched */
        }
        g->lists = lists;
        g->vertex_cap = cap;
    }

    /* The freshly grown slot holds garbage until we initialise it. Skipping this line
       would leave a wild pointer inside the new vertex and crash on the first free. */
    int_list_init(&g->lists[g->vertex_count]);

    /* The id is simply "how many vertices existed before this call". */
    if (out_id != NULL) {
        *out_id = (int)g->vertex_count;
    }
    g->vertex_count++;
    return true;
}

bool graph_add_edge(Graph *g, int from, int to) {
    if (!graph_valid(g, from) || !graph_valid(g, to)) {
        return false; /* an out-of-range id is rejected, never silently ignored */
    }
    IntList *out = &g->lists[from];

    /* De-duplicate. Without this check a repeated add_edge would store the same
       neighbour twice and every traversal would visit that vertex twice. */
    if (int_list_contains(out, to)) {
        return true; /* already there: nothing to do, and edge_count must not move */
    }
    if (!int_list_push(out, to)) {
        return false;
    }
    g->edge_count++;
    return true;
}

bool graph_has_edge(const Graph *g, int from, int to, bool *out) {
    if (!graph_valid(g, from) || !graph_valid(g, to)) {
        return false;
    }
    *out = int_list_contains(&g->lists[from], to);
    return true;
}

bool graph_neighbors(const Graph *g, int v, const int **out, size_t *out_len) {
    if (!graph_valid(g, v)) {
        return false;
    }
    /* Hand back a borrowed pointer into the graph's own storage rather than a copy:
       the caller only reads it, and copying would cost O(degree) for no benefit. */
    *out = g->lists[v].items;
    *out_len = g->lists[v].len;
    return true;
}
// endregion core

bool graph_is_empty(const Graph *g) {
    return g->vertex_count == 0;
}

size_t graph_vertex_count(const Graph *g) {
    return g->vertex_count;
}

size_t graph_edge_count(const Graph *g) {
    return g->edge_count;
}
