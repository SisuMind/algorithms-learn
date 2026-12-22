#include "algods/algo/dfs.hpp"

#include <cstdio>
#include <stdexcept>
#include <vector>

/*
 * Deliberately not <cassert>'s assert: a Release build defines NDEBUG and compiles
 * the assertions away entirely, which would turn these tests into an empty run.
 * So we define our own CHECK, which prints the location and returns 1 on failure.
 */
#define CHECK(cond)                                                                  \
    do {                                                                             \
        if (!(cond)) {                                                               \
            std::fprintf(stderr, "CHECK failed: %s (%s:%d)\n", #cond, __FILE__, __LINE__); \
            return 1;                                                                \
        }                                                                            \
    } while (0)

/* One test case in one call: run BOTH searches on a graph and compare each
   against the visit order we expect. */
static int check_graph(const std::vector<std::vector<int>> &adj, int start,
                       const std::vector<int> &want) {
    const std::vector<int> recursive = algods::dfs_recursive(adj, start);
    if (recursive != want) {
        std::fprintf(stderr, "dfs_recursive from %d did not match\n", start);
        return 1;
    }
    /* The iterative version exists for stack depth, not for a different answer,
       so it is held to exactly the same expectation. */
    const std::vector<int> iterative = algods::dfs_iterative(adj, start);
    if (iterative != want) {
        std::fprintf(stderr, "dfs_iterative from %d did not match\n", start);
        return 1;
    }
    return 0;
}

int main() {
    // region usage
    // A six-vertex graph, written as an adjacency list: adj[v] is the list of
    // vertices you can step to from v.
    //
    //   0 -> 1, 2     1 -> 3     2 -> 3, 4     3 -> 5     4 -> 5     5 -> (nothing)
    std::vector<std::vector<int>> adj = {{1, 2}, {3}, {3, 4}, {5}, {5}, {}};

    // Start at vertex 0 and dive. DFS does not look at 0's second neighbour (2)
    // until it has completely finished with the first one (1): 0 -> 1 -> 3 -> 5.
    std::vector<int> order = algods::dfs_recursive(adj, 0);
    // order is now 0, 1, 3, 5, 2, 4.

    // The explicit-stack version produces exactly the same order.
    std::vector<int> order2 = algods::dfs_iterative(adj, 0);
    // endregion usage

    CHECK(order == (std::vector<int>{0, 1, 3, 5, 2, 4}));
    CHECK(order == order2);

    /* The last index is a valid start, and here it is a dead end. */
    if (check_graph(adj, 5, {5}) != 0) {
        return 1;
    }

    /*
     * A disconnected graph: 0 <-> 1 is one component, 3 <-> 4 is another, and 2
     * is all on its own. Starting at 0 must never touch the other three.
     */
    std::vector<std::vector<int>> disc = {{1}, {0}, {}, {4}, {3}};
    if (check_graph(disc, 0, {0, 1}) != 0) {
        return 1;
    }
    /* The other component only shows up when the start is inside it. */
    if (check_graph(disc, 3, {3, 4}) != 0) {
        return 1;
    }
    /* Vertex 2 has no edges at all, so the answer is a single vertex. */
    if (check_graph(disc, 2, {2}) != 0) {
        return 1;
    }

    /*
     * A cycle. Without the visited check the search would walk 0 -> 1 -> 2 -> 0
     * for ever and never return, so this is the case that catches a missing one.
     */
    std::vector<std::vector<int>> cyc = {{1}, {2}, {0}};
    if (check_graph(cyc, 0, {0, 1, 2}) != 0) {
        return 1;
    }
    /* Starting in the middle just rotates the visit order. */
    if (check_graph(cyc, 1, {1, 2, 0}) != 0) {
        return 1;
    }
    /* Vertex 2's only neighbour is 0, already visited, so that edge is ignored. */
    if (check_graph(cyc, 2, {2, 0, 1}) != 0) {
        return 1;
    }

    /* The smallest possible graph: one vertex and nothing else. */
    std::vector<std::vector<int>> single = {{}};
    if (check_graph(single, 0, {0}) != 0) {
        return 1;
    }

    /* A start that is not a vertex id must be refused, never silently clamped. */
    for (const int bad : {-1, 3, 99}) {
        bool threw = false;
        try {
            algods::dfs_recursive(cyc, bad);
        } catch (const std::out_of_range &) {
            threw = true;
        }
        CHECK(threw);

        threw = false;
        try {
            algods::dfs_iterative(cyc, bad);
        } catch (const std::out_of_range &) {
            threw = true;
        }
        CHECK(threw);
    }

    /*
     * DFS finds *a* path, not the shortest one. Here 0 -> 2 -> 4 is two edges and
     * 0 -> 1 -> 3 -> 4 is three, and DFS dives into the first neighbour and walks
     * the long way round.
     */
    std::vector<std::vector<int>> shortest = {{1, 2}, {3}, {4}, {4}, {}};
    if (check_graph(shortest, 0, {0, 1, 3, 4, 2}) != 0) {
        return 1;
    }

    /* Every graph, every start: the two versions must never disagree. */
    for (const auto &g : {adj, disc, cyc, single, shortest}) {
        for (int s = 0; s < static_cast<int>(g.size()); s++) {
            if (algods::dfs_recursive(g, s) != algods::dfs_iterative(g, s)) {
                std::fprintf(stderr, "versions disagree from %d\n", s);
                return 1;
            }
        }
    }

    std::printf("dfs tests passed\n");
    return 0;
}
