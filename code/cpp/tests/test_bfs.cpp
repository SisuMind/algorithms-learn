#include "algods/algo/bfs.hpp"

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

int main() {
    // region usage
    /*
     * A six-vertex graph, written as an adjacency list: adj[v] is the list of
     * vertices you can step to from v.
     *
     *   0 -> 1, 2     1 -> 3     2 -> 3, 4     3 -> 5     4 -> 5     5 -> (nothing)
     */
    const std::vector<std::vector<int>> adj = {{1, 2}, {3}, {3, 4}, {5}, {5}, {}};

    /* BFS takes everything at distance 1 before anything at distance 2, so it visits
       0, then 0's neighbours 1 and 2, then 3 and 4, and finally 5. */
    std::vector<int> order = algods::bfs(adj, 0); // 0 1 2 3 4 5

    /* The same search also reports how many edges away each vertex is. */
    std::vector<int> dist = algods::bfs_distances(adj, 0); // 0 1 1 2 2 3
    // endregion usage

    CHECK(order == std::vector<int>({0, 1, 2, 3, 4, 5}));
    CHECK(dist == std::vector<int>({0, 1, 1, 2, 2, 3}));

    /* An out-of-range start must be refused, not clamped to the last vertex. */
    bool threw = false;
    try {
        algods::bfs(adj, 6);
    } catch (const std::out_of_range &) {
        threw = true;
    }
    CHECK(threw);

    threw = false;
    try {
        algods::bfs_distances(adj, 6);
    } catch (const std::out_of_range &) {
        threw = true;
    }
    CHECK(threw);

    threw = false;
    try {
        algods::bfs(adj, -1);
    } catch (const std::out_of_range &) {
        threw = true;
    }
    CHECK(threw);

    /* The last vertex is a valid start; here it has no out-neighbours at all. */
    CHECK(algods::bfs(adj, 5) == std::vector<int>({5}));
    CHECK(algods::bfs_distances(adj, 5) ==
          std::vector<int>({-1, -1, -1, -1, -1, 0}));

    /* Disconnected: 0 <-> 1 is one component, 3 <-> 4 another, 2 is alone.
       The vertices BFS never reaches must carry kUnreachable. */
    const std::vector<std::vector<int>> disconnected = {{1}, {0}, {}, {4}, {3}};
    CHECK(algods::bfs(disconnected, 0) == std::vector<int>({0, 1}));
    CHECK(algods::bfs_distances(disconnected, 0) ==
          std::vector<int>({0, 1, algods::kUnreachable, algods::kUnreachable,
                            algods::kUnreachable}));

    /* The other component only shows up when the start is inside it. */
    CHECK(algods::bfs(disconnected, 3) == std::vector<int>({3, 4}));
    CHECK(algods::bfs_distances(disconnected, 3) ==
          std::vector<int>({algods::kUnreachable, algods::kUnreachable,
                            algods::kUnreachable, 0, 1}));

    /* A cycle: 0 -> 1 -> 2 -> 0. Marking on enqueue is what stops this looping for ever. */
    const std::vector<std::vector<int>> cycle = {{1}, {2}, {0}};
    CHECK(algods::bfs(cycle, 0) == std::vector<int>({0, 1, 2}));
    CHECK(algods::bfs_distances(cycle, 0) == std::vector<int>({0, 1, 2}));
    CHECK(algods::bfs(cycle, 1) == std::vector<int>({1, 2, 0}));
    CHECK(algods::bfs_distances(cycle, 1) == std::vector<int>({2, 0, 1}));

    /* The smallest possible graph: one vertex, no edges. */
    const std::vector<std::vector<int>> single = {{}};
    CHECK(algods::bfs(single, 0) == std::vector<int>({0}));
    CHECK(algods::bfs_distances(single, 0) == std::vector<int>({0}));

    /* The payoff: vertex 4 has two paths from 0, one of length 3 (0 -> 1 -> 3 -> 4)
       and one of length 2 (0 -> 2 -> 4). A search that followed the first path it
       happened to find would report 3. */
    const std::vector<std::vector<int>> two_paths = {{1, 2}, {3}, {4}, {4}, {}};
    CHECK(algods::bfs_distances(two_paths, 0) == std::vector<int>({0, 1, 1, 2, 2}));
    CHECK(algods::bfs(two_paths, 0) == std::vector<int>({0, 1, 2, 3, 4}));

    std::printf("bfs tests passed\n");
    return 0;
}
