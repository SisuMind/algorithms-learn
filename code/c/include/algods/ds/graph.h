#ifndef ALGODS_DS_GRAPH_H
#define ALGODS_DS_GRAPH_H

/* Header guard: it stops the same header being #included twice, which would define everything twice. */
#include <stdbool.h>
#include <stddef.h>

// region type
/*
 * C has no classes and no generics, so a graph here is two structs plus a set of functions.
 *
 * An adjacency list means "every vertex owns a growable list of the vertices it points at":
 *
 *   IntList: one vertex's out-neighbours. items is a heap block, len is how many
 *            neighbours are stored, cap is how many it could hold before growing.
 *   Graph:   lists points at an array of IntList, one per vertex; vertex_count is how many
 *            of those slots are in use; vertex_cap is how many slots the array can hold.
 *            edge_count is a separate counter so graph_edge_count() is O(1).
 *
 * Vertex ids are the indices into that array, so they run 0, 1, 2, ... and are never reused.
 * Ids are plain int rather than size_t so that a negative id can be rejected explicitly
 * instead of wrapping round to an enormous unsigned value.
 */
typedef struct {
    int *items;
    size_t len;
    size_t cap;
} IntList;

typedef struct {
    IntList *lists;
    size_t vertex_count;
    size_t vertex_cap;
    size_t edge_count;
} Graph;

/* Init: no memory is allocated, so an empty graph has lists == NULL. */
void graph_init(Graph *g);

/*
 * Free: release every neighbour list first, then the outer array.
 * The order matters — once the outer array is gone there is no way left to reach the
 * inner blocks, and they would leak. After this the Graph must not be used again
 * unless it is re-initialised.
 */
void graph_free(Graph *g);

/*
 * Add a vertex with no edges. On success returns true and writes the new id to *out_id.
 * Returns false only when memory runs out, and leaves the graph exactly as it was.
 */
bool graph_add_vertex(Graph *g, int *out_id);

/*
 * Add the directed edge from -> to. Adding an edge that already exists is a no-op,
 * so a neighbour list never accumulates duplicates.
 * Returns false when either id is out of range, or when memory runs out.
 */
bool graph_add_edge(Graph *g, int from, int to);

/*
 * Whether the directed edge from -> to exists, written to *out.
 * C has no exceptions, so an error can only be signalled through a return value:
 * false means "the question does not make sense, one of the ids is out of range"
 * and *out is left untouched.
 */
bool graph_has_edge(const Graph *g, int from, int to, bool *out);

/*
 * The out-neighbours of v, in insertion order.
 * On success *out points at the graph's own storage and *out_len is how many there are.
 * The pointer is borrowed: it stays valid until the next graph_add_vertex or graph_free,
 * and it must not be modified or freed by the caller.
 */
bool graph_neighbors(const Graph *g, int v, const int **out, size_t *out_len);

bool graph_is_empty(const Graph *g);
size_t graph_vertex_count(const Graph *g);
size_t graph_edge_count(const Graph *g);
// endregion type

#endif /* ALGODS_DS_GRAPH_H */
