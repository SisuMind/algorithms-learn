#include "algods/algo/dfs.h"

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

/* Every test graph below has at most this many vertices. */
#define MAX_N 8

/*
 * One test case in one call: run BOTH searches on a graph and compare each against
 * the visit order we expect. Returns 0 when everything matches and 1 on the first
 * mismatch, printing which array went wrong.
 */
static int check_graph(size_t n, const int *const *adj, const size_t *deg, size_t start,
                       const int *want_order, size_t want_len) {
    int order[MAX_N];
    size_t len = 0;

    if (n > MAX_N) {
        fprintf(stderr, "graph too big for the fixed test buffers\n");
        return 1;
    }
    if (!dfs_recursive(n, adj, deg, start, order, &len)) {
        fprintf(stderr, "dfs_recursive refused start %zu\n", start);
        return 1;
    }
    if (len != want_len) {
        fprintf(stderr, "dfs_recursive reached %zu vertices, expected %zu\n", len, want_len);
        return 1;
    }
    for (size_t i = 0; i < len; i++) {
        if (order[i] != want_order[i]) {
            fprintf(stderr, "dfs_recursive order[%zu] = %d, expected %d\n", i, order[i],
                    want_order[i]);
            return 1;
        }
    }

    /* The iterative version exists for stack depth, not for a different answer,
       so it is held to exactly the same expectation. */
    len = 0;
    if (!dfs_iterative(n, adj, deg, start, order, &len)) {
        fprintf(stderr, "dfs_iterative refused start %zu\n", start);
        return 1;
    }
    if (len != want_len) {
        fprintf(stderr, "dfs_iterative reached %zu vertices, expected %zu\n", len, want_len);
        return 1;
    }
    for (size_t i = 0; i < len; i++) {
        if (order[i] != want_order[i]) {
            fprintf(stderr, "dfs_iterative order[%zu] = %d, expected %d\n", i, order[i],
                    want_order[i]);
            return 1;
        }
    }
    return 0;
}

int main(void) {
    // region usage
    /*
     * A six-vertex graph, written as an adjacency list. C has no vectors, so the
     * graph arrives as three pieces: n, one row per vertex, and one length per row.
     *
     *   0 -> 1, 2     1 -> 3     2 -> 3, 4     3 -> 5     4 -> 5     5 -> (nothing)
     */
    static const int n0[] = {1, 2};
    static const int n1[] = {3};
    static const int n2[] = {3, 4};
    static const int n3[] = {5};
    static const int n4[] = {5};
    static const int *const adj[] = {n0, n1, n2, n3, n4, NULL};
    static const size_t deg[] = {2, 1, 2, 1, 1, 0};

    /* Start at vertex 0 and dive. DFS does not look at 0's second neighbour (2)
       until it has completely finished with the first one (1): 0 -> 1 -> 3 -> 5. */
    int order[MAX_N];
    size_t len = 0;
    bool ok = dfs_recursive(6, adj, deg, 0, order, &len);
    /* order is now 0, 1, 3, 5, 2, 4 and len is 6. */

    /* The explicit-stack version produces exactly the same order. */
    int order2[MAX_N];
    size_t len2 = 0;
    bool ok2 = dfs_iterative(6, adj, deg, 0, order2, &len2);
    // endregion usage

    CHECK(ok);
    CHECK(ok2);
    CHECK(len == 6);
    CHECK(len2 == 6);
    for (size_t i = 0; i < 6; i++) {
        CHECK(order[i] == order2[i]);
    }

    static const int want_connected[] = {0, 1, 3, 5, 2, 4};
    if (check_graph(6, adj, deg, 0, want_connected, 6) != 0) {
        return 1;
    }

    /* The last index is a valid start, and here it is a dead end. */
    static const int want_last[] = {5};
    if (check_graph(6, adj, deg, 5, want_last, 1) != 0) {
        return 1;
    }

    /*
     * A disconnected graph: 0 <-> 1 is one component, 3 <-> 4 is another, and 2
     * is all on its own. Starting at 0 must never touch the other three.
     */
    static const int d0[] = {1};
    static const int d1[] = {0};
    static const int d3[] = {4};
    static const int d4[] = {3};
    static const int *const disc_adj[] = {d0, d1, NULL, d3, d4};
    static const size_t disc_deg[] = {1, 1, 0, 1, 1};

    static const int want_disc0[] = {0, 1};
    if (check_graph(5, disc_adj, disc_deg, 0, want_disc0, 2) != 0) {
        return 1;
    }
    /* The other component only shows up when the start is inside it. */
    static const int want_disc3[] = {3, 4};
    if (check_graph(5, disc_adj, disc_deg, 3, want_disc3, 2) != 0) {
        return 1;
    }
    /* Vertex 2 has no edges at all, so the answer is a single vertex. */
    static const int want_disc2[] = {2};
    if (check_graph(5, disc_adj, disc_deg, 2, want_disc2, 1) != 0) {
        return 1;
    }

    /*
     * A cycle. Without the visited check the search would walk 0 -> 1 -> 2 -> 0
     * for ever and never return, so this is the case that catches a missing one.
     */
    static const int c0[] = {1};
    static const int c1[] = {2};
    static const int c2[] = {0};
    static const int *const cyc_adj[] = {c0, c1, c2};
    static const size_t cyc_deg[] = {1, 1, 1};

    static const int want_cyc0[] = {0, 1, 2};
    if (check_graph(3, cyc_adj, cyc_deg, 0, want_cyc0, 3) != 0) {
        return 1;
    }
    /* Starting in the middle just rotates the visit order. */
    static const int want_cyc1[] = {1, 2, 0};
    if (check_graph(3, cyc_adj, cyc_deg, 1, want_cyc1, 3) != 0) {
        return 1;
    }
    /* Vertex 2's only neighbour is 0, already visited, so that edge is ignored. */
    static const int want_cyc2[] = {2, 0, 1};
    if (check_graph(3, cyc_adj, cyc_deg, 2, want_cyc2, 3) != 0) {
        return 1;
    }

    /* The smallest possible graph: one vertex and nothing else. */
    static const int *const single_adj[] = {NULL};
    static const size_t single_deg[] = {0};
    static const int want_single[] = {0};
    if (check_graph(1, single_adj, single_deg, 0, want_single, 1) != 0) {
        return 1;
    }

    /*
     * A start that is not a vertex id must be refused, and the output must be
     * left untouched rather than half-written. n is unsigned in C, so the only
     * out-of-range values are >= n.
     */
    int untouched[MAX_N];
    size_t untouched_len = 42;
    CHECK(!dfs_recursive(3, cyc_adj, cyc_deg, 3, untouched, &untouched_len));
    CHECK(!dfs_iterative(3, cyc_adj, cyc_deg, 3, untouched, &untouched_len));
    CHECK(untouched_len == 42);
    CHECK(!dfs_recursive(3, cyc_adj, cyc_deg, 99, untouched, &untouched_len));
    CHECK(!dfs_iterative(3, cyc_adj, cyc_deg, 99, untouched, &untouched_len));
    CHECK(untouched_len == 42);

    /*
     * DFS finds *a* path, not the shortest one. Here 0 -> 2 -> 4 is two edges and
     * 0 -> 1 -> 3 -> 4 is three, and DFS dives into the first neighbour and walks
     * the long way round.
     */
    static const int s0[] = {1, 2};
    static const int s1[] = {3};
    static const int s2[] = {4};
    static const int s3[] = {4};
    static const int *const short_adj[] = {s0, s1, s2, s3, NULL};
    static const size_t short_deg[] = {2, 1, 1, 1, 0};
    static const int want_short[] = {0, 1, 3, 4, 2};
    if (check_graph(5, short_adj, short_deg, 0, want_short, 5) != 0) {
        return 1;
    }

    printf("dfs tests passed\n");
    return 0;
}
