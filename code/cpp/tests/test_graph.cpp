#include "algods/ds/graph.hpp"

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
    algods::Graph g;
    CHECK(g.is_empty());

    // region usage
    /* Three vertices, so their ids are 0, 1, 2. add_vertex hands ids out in order. */
    int a = static_cast<int>(g.add_vertex()); // 0
    int b = static_cast<int>(g.add_vertex()); // 1
    int c = static_cast<int>(g.add_vertex()); // 2

    g.add_edge(a, b); // 0 -> 1
    g.add_edge(a, c); // 0 -> 2
    g.add_edge(b, c); // 1 -> 2

    /* Adding the same edge a second time must change nothing. */
    g.add_edge(a, b);

    /* Neighbours come back in insertion order: 1 was added before 2. */
    const std::vector<int> &out = g.neighbors(a); // {1, 2}

    /* The edge exists in one direction only — this is what "directed" means. */
    bool has = g.has_edge(a, b); // true
    has = g.has_edge(b, a);      // false
    // endregion usage

    CHECK(a == 0 && b == 1 && c == 2);
    CHECK(out.size() == 2);
    CHECK(out[0] == 1 && out[1] == 2);
    CHECK(has == false);
    CHECK(g.vertex_count() == 3);
    CHECK(g.edge_count() == 3); /* still 3, not 4: the duplicate was ignored */
    CHECK(!g.is_empty());

    /* Adding the same edge again must not grow the neighbour list or the counter. */
    std::size_t before = g.edge_count();
    g.add_edge(a, b);
    g.add_edge(a, b);
    CHECK(g.edge_count() == before);
    CHECK(g.neighbors(a).size() == 2); /* one entry per distinct neighbour */

    /* An out-of-range vertex id must throw rather than be silently ignored. */
    bool threw = false;
    try {
        g.add_edge(0, 99);
    } catch (const std::out_of_range &) {
        threw = true;
    }
    CHECK(threw);

    threw = false;
    try {
        g.neighbors(-1);
    } catch (const std::out_of_range &) {
        threw = true;
    }
    CHECK(threw);

    threw = false;
    try {
        g.has_edge(0, 99);
    } catch (const std::out_of_range &) {
        threw = true;
    }
    CHECK(threw);
    CHECK(g.edge_count() == before); /* the failed calls wrote nothing */

    /* An undirected edge u-v is modelled as both u -> v and v -> u. */
    algods::Graph und;
    int u = static_cast<int>(und.add_vertex());
    int v = static_cast<int>(und.add_vertex());
    und.add_edge(u, v);
    und.add_edge(v, u);
    CHECK(und.has_edge(u, v));
    CHECK(und.has_edge(v, u));
    CHECK(und.edge_count() == 2); /* two directed edges, not one */

    /* An isolated vertex is legal: its neighbour list is empty. */
    algods::Graph iso;
    int lonely = static_cast<int>(iso.add_vertex());
    int other = static_cast<int>(iso.add_vertex());
    iso.add_edge(other, lonely); /* an incoming edge, not an outgoing one */
    CHECK(iso.neighbors(lonely).empty());
    CHECK(iso.vertex_count() == 2);
    CHECK(iso.edge_count() == 1);

    std::printf("graph tests passed\n");
    return 0;
}
