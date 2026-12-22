#include "algods/ds/graph.h"

#include <stdio.h>

/*
 * We do not use assert from <assert.h>: a Release build defines NDEBUG and compiles the
 * assertions away entirely, which would turn the tests into an empty run.
 * So we define our own CHECK, which prints where it failed and returns 1.
 */
#define CHECK(cond)                                                              \
    do {                                                                         \
        if (!(cond)) {                                                           \
            fprintf(stderr, "CHECK failed: %s (%s:%d)\n", #cond, __FILE__, __LINE__); \
            return 1;                                                            \
        }                                                                        \
    } while (0)

int main(void) {
    Graph g;
    graph_init(&g);
    CHECK(graph_is_empty(&g));

    // region usage
    /* Three vertices, so their ids are 0, 1, 2. C has no way to return a value
       alongside the bool, so the new id comes back through a pointer. */
    int a, b, c;
    graph_add_vertex(&g, &a); /* a == 0 */
    graph_add_vertex(&g, &b); /* b == 1 */
    graph_add_vertex(&g, &c); /* c == 2 */

    graph_add_edge(&g, a, b); /* 0 -> 1 */
    graph_add_edge(&g, a, c); /* 0 -> 2 */
    graph_add_edge(&g, b, c); /* 1 -> 2 */

    /* Adding the same edge a second time must change nothing. */
    graph_add_edge(&g, a, b);

    /* Neighbours come back in insertion order: 1 was added before 2.
       The pointer is borrowed from the graph, so we only read through it. */
    const int *out;
    size_t out_len;
    graph_neighbors(&g, a, &out, &out_len); /* out = {1, 2}, out_len = 2 */

    /* The edge exists in one direction only — this is what "directed" means. */
    bool has;
    graph_has_edge(&g, a, b, &has); /* has == true */
    graph_has_edge(&g, b, a, &has); /* has == false */
    // endregion usage

    CHECK(a == 0 && b == 1 && c == 2);
    CHECK(out_len == 2);
    CHECK(out[0] == 1 && out[1] == 2);
    CHECK(has == false);
    CHECK(graph_vertex_count(&g) == 3);
    CHECK(graph_edge_count(&g) == 3); /* still 3, not 4: the duplicate was ignored */
    CHECK(!graph_is_empty(&g));

    /* Adding the same edge again must not grow the neighbour list or the counter. */
    size_t before = graph_edge_count(&g);
    CHECK(graph_add_edge(&g, a, b));
    CHECK(graph_add_edge(&g, a, b));
    CHECK(graph_edge_count(&g) == before);
    CHECK(graph_neighbors(&g, a, &out, &out_len));
    CHECK(out_len == 2); /* one entry per distinct neighbour, not three */

    /* An out-of-range vertex id must be rejected, never silently ignored. */
    CHECK(!graph_add_edge(&g, 0, 99));
    CHECK(!graph_add_edge(&g, -1, 0));
    CHECK(!graph_add_edge(&g, 0, -1));
    CHECK(!graph_neighbors(&g, 99, &out, &out_len));
    CHECK(!graph_has_edge(&g, 0, 99, &has));
    CHECK(graph_edge_count(&g) == before); /* the failed calls wrote nothing */

    /* An undirected edge u-v is modelled as both u -> v and v -> u. */
    Graph und;
    graph_init(&und);
    int u, v;
    graph_add_vertex(&und, &u);
    graph_add_vertex(&und, &v);
    CHECK(graph_add_edge(&und, u, v));
    CHECK(graph_add_edge(&und, v, u));
    CHECK(graph_has_edge(&und, u, v, &has) && has);
    CHECK(graph_has_edge(&und, v, u, &has) && has);
    CHECK(graph_edge_count(&und) == 2); /* two directed edges, not one */
    graph_free(&und);

    /* An isolated vertex is legal: its neighbour list is empty. */
    Graph iso;
    graph_init(&iso);
    int lonely, other;
    graph_add_vertex(&iso, &lonely);
    graph_add_vertex(&iso, &other);
    CHECK(graph_add_edge(&iso, other, lonely)); /* an incoming edge, not an outgoing one */
    CHECK(graph_neighbors(&iso, lonely, &out, &out_len));
    CHECK(out_len == 0);
    graph_free(&iso);

    /* Push enough vertices to force a few grows of the outer array (4 -> 8 -> 16 -> 32). */
    Graph big;
    graph_init(&big);
    int id;
    for (int i = 0; i < 20; i++) {
        CHECK(graph_add_vertex(&big, &id));
        CHECK(id == i);
    }
    /* A chain 0 -> 1 -> 2 -> ... forces every neighbour list to grow too. */
    for (int i = 0; i + 1 < 20; i++) {
        CHECK(graph_add_edge(&big, i, i + 1));
    }
    CHECK(graph_vertex_count(&big) == 20);
    CHECK(graph_edge_count(&big) == 19);
    CHECK(graph_neighbors(&big, 0, &out, &out_len));
    CHECK(out_len == 1 && out[0] == 1);
    graph_free(&big);

    graph_free(&g); /* forget this line and the memory leaks */
    printf("graph tests passed\n");
    return 0;
}
