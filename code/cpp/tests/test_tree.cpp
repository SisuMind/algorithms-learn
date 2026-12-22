#include "algods/ds/tree.hpp"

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
    algods::Tree t;

    // region usage
    /* Insert in a deliberately scrambled order. The tree rearranges them into its
       own shape; the sorted order only shows up when we walk it. */
    t.insert(5);
    t.insert(2);
    t.insert(8);
    t.insert(1);
    t.insert(9);

    /* in_order walks "left, self, right", which the invariant turns into ascending
       order: {1, 2, 5, 8, 9}. */
    std::vector<int> values = t.in_order();

    /* find uses the invariant to discard half the tree at every step. */
    bool present = t.find(8); // true
    bool absent = t.find(7);  // false

    /* min / max walk straight down one side, so they cost O(h). */
    int lo = t.min(); // 1
    int hi = t.max(); // 9
    // endregion usage

    CHECK(values.size() == 5);
    CHECK(values[0] == 1 && values[1] == 2 && values[2] == 5 && values[3] == 8 && values[4] == 9);
    CHECK(present);
    CHECK(!absent);
    CHECK(lo == 1);
    CHECK(hi == 9);
    CHECK(t.height() == 2);
    CHECK(t.size() == 5);
    CHECK(!t.empty());

    /* Inserting a value that is already present must not change the tree. */
    t.insert(5);
    CHECK(t.size() == 5);

    /* min / max on an empty tree must throw out_of_range rather than hand back a
       garbage value. */
    algods::Tree empty;
    CHECK(empty.empty());
    CHECK(empty.size() == 0);
    CHECK(empty.in_order().empty());
    CHECK(empty.height() == -1); /* -1, not 0: a single node has height 0 */
    CHECK(!empty.find(1));

    bool threw = false;
    try {
        empty.min();
    } catch (const std::out_of_range &) {
        threw = true;
    }
    CHECK(threw);

    threw = false;
    try {
        empty.max();
    } catch (const std::out_of_range &) {
        threw = true;
    }
    CHECK(threw);

    /*
     * The caveat that motivates balanced trees: already-sorted input makes every
     * new value the largest so far, so each one hangs off the right child of the
     * previous. The tree degenerates into a linked list and every O(h) operation
     * quietly becomes O(n).
     */
    algods::Tree chain;
    for (int i = 1; i <= 10; ++i) {
        chain.insert(i);
    }
    CHECK(chain.height() == 9); /* 10 nodes in one chain is 9 edges */
    CHECK(chain.size() == 10);
    const std::vector<int> sorted = chain.in_order();
    CHECK(sorted.size() == 10);
    for (std::size_t i = 0; i < sorted.size(); ++i) {
        CHECK(sorted[i] == static_cast<int>(i) + 1);
    }

    /* The destructor releases every node; nothing has to be freed by hand here. */
    std::printf("tree tests passed\n");
    return 0;
}
