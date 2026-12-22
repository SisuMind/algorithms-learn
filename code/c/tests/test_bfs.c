#include "algods/algo/bfs.h"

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
 * One test case in one call: run both functions on a graph and compare against the
 * visit order and the distances we expect. Returns 0 when everything matches and 1
 * on the first mismatch, printing which array went wrong.
 */
static int check_graph(size_t n, const int *const *adj, const size_t *deg, size_t start,
                       const int *want_order, size_t want_len, const int *want_dist) {
    int order[MAX_N];
    int dist[MAX_N];
    size_t len = 0;

    if (n > MAX_N) {
        fprintf(stderr, "graph too big for the fixed test buffers\n");
        return 1;
    }
    if (!bfs(n, adj, deg, start, order, &len)) {
        fprintf(stderr, "bfs refused start %zu\n", start);
        return 1;
    }
    if (len != want_len) {
        fprintf(stderr, "bfs reached %zu vertices, expected %zu\n", len, want_len);
        return 1;
    }
    for (size_t i = 0; i < len; i++) {
        if (order[i] != want_order[i]) {
            fprintf(stderr, "order[%zu] = %d, expected %d\n", i, order[i], want_order[i]);
            return 1;
        }
    }
    if (!bfs_distances(n, adj, deg, start, dist)) {
        fprintf(stderr, "bfs_distances refused start %zu\n", start);
        return 1;
    }
    for (size_t i = 0; i < n; i++) {
        if (dist[i] != want_dist[i]) {
            fprintf(stderr, "dist[%zu] = %d, expected %d\n", i, dist[i], want_dist[i]);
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
    const int n0[] = {1, 2};
    const int n1[] = {3};
    const int n2[] = {3, 4};
    const int n3[] = {5};
    const int n4[] = {5};
    const int *const adj[] = {n0, n1, n2, n3, n4, NULL}; /* NULL stands for "no neighbours" */
    const size_t deg[] = {2, 1, 2, 1, 1, 0};
    size_t n = 6;

    /* C has no way to carry a value out alongside the return value: the function
       reports success with bool and brings the result back through pointers. */
    int order[MAX_N];
    size_t len = 0;
    bfs(n, adj, deg, 0, order, &len); /* order = 0 1 2 3 4 5, len = 6 */

    int dist[MAX_N];
    bfs_distances(n, adj, deg, 0, dist); /* dist = 0 1 1 2 2 3 */
    // endregion usage

    CHECK(len == 6);
    for (size_t i = 0; i < 6; i++) {
        CHECK(order[i] == (int)i);
    }
    CHECK(dist[0] == 0);
    CHECK(dist[1] == 1);
    CHECK(dist[2] == 1);
    CHECK(dist[3] == 2);
    CHECK(dist[4] == 2);
    CHECK(dist[5] == 3);

    /* An out-of-range start must be refused, not clamped to the last vertex. */
    CHECK(!bfs(n, adj, deg, 6, order, &len));
    CHECK(!bfs_distances(n, adj, deg, 6, dist));

    /* The last vertex is a valid start; here it has no out-neighbours at all. */
    const int want_order_last[] = {5};
    const int want_dist_last[] = {-1, -1, -1, -1, -1, 0};
    CHECK(check_graph(n, adj, deg, 5, want_order_last, 1, want_dist_last) == 0);

    /* Disconnected: 0 <-> 1 is one component, 3 <-> 4 another, 2 is alone.
       The vertices BFS never reaches must carry BFS_UNREACHABLE. */
    const int d0[] = {1};
    const int d1[] = {0};
    const int d3[] = {4};
    const int d4[] = {3};
    const int *const adj_dis[] = {d0, d1, NULL, d3, d4};
    const size_t deg_dis[] = {1, 1, 0, 1, 1};

    const int want_order_dis[] = {0, 1};
    const int want_dist_dis[] = {0, 1, BFS_UNREACHABLE, BFS_UNREACHABLE, BFS_UNREACHABLE};
    CHECK(check_graph(5, adj_dis, deg_dis, 0, want_order_dis, 2, want_dist_dis) == 0);

    /* The other component only shows up when the start is inside it. */
    const int want_order_dis2[] = {3, 4};
    const int want_dist_dis2[] = {BFS_UNREACHABLE, BFS_UNREACHABLE, BFS_UNREACHABLE, 0, 1};
    CHECK(check_graph(5, adj_dis, deg_dis, 3, want_order_dis2, 2, want_dist_dis2) == 0);

    /* A cycle: 0 -> 1 -> 2 -> 0. Marking on enqueue is what stops this looping for ever. */
    const int c0[] = {1};
    const int c1[] = {2};
    const int c2[] = {0};
    const int *const adj_cycle[] = {c0, c1, c2};
    const size_t deg_cycle[] = {1, 1, 1};

    const int want_order_cycle[] = {0, 1, 2};
    const int want_dist_cycle[] = {0, 1, 2};
    CHECK(check_graph(3, adj_cycle, deg_cycle, 0, want_order_cycle, 3, want_dist_cycle) == 0);

    const int want_order_cycle2[] = {1, 2, 0};
    const int want_dist_cycle2[] = {2, 0, 1};
    CHECK(check_graph(3, adj_cycle, deg_cycle, 1, want_order_cycle2, 3, want_dist_cycle2) == 0);

    /* The smallest possible graph: one vertex, no edges. */
    const int *const adj_one[] = {NULL};
    const size_t deg_one[] = {0};
    const int want_order_one[] = {0};
    const int want_dist_one[] = {0};
    CHECK(check_graph(1, adj_one, deg_one, 0, want_order_one, 1, want_dist_one) == 0);

    /* The payoff: vertex 4 has two paths from 0, one of length 3 and one of length 2.
       A search that followed the first path it happened to find would report 3. */
    const int s0[] = {1, 2};
    const int s1[] = {3};
    const int s2[] = {4};
    const int s3[] = {4};
    const int *const adj_short[] = {s0, s1, s2, s3, NULL};
    const size_t deg_short[] = {2, 1, 1, 1, 0};

    const int want_order_short[] = {0, 1, 2, 3, 4};
    const int want_dist_short[] = {0, 1, 1, 2, 2};
    CHECK(check_graph(5, adj_short, deg_short, 0, want_order_short, 5, want_dist_short) == 0);

    printf("bfs tests passed\n");
    return 0;
}
