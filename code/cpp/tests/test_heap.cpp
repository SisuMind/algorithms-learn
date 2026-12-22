#include "algods/ds/heap.hpp"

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
    algods::Heap h;

    // region usage
    /* Push in a deliberately scrambled order. A heap does not sort on insert; it
       only guarantees that the minimum sits at index 0. */
    h.push(5);
    h.push(3);
    h.push(8);
    h.push(1);

    /* peek only looks, it does not remove anything, so the minimum is still 1. */
    int top = h.peek(); // 1

    /* pop always returns the smallest element left: 1, then 3. */
    int v = h.pop(); // 1
    v = h.pop();     // 3
    // endregion usage

    CHECK(top == 1);
    CHECK(v == 3);

    /* Draining the rest proves the heap property really holds everywhere. */
    CHECK(h.pop() == 5);
    CHECK(h.pop() == 8);
    CHECK(h.is_empty());
    CHECK(h.size() == 0);

    /* pop / peek on an empty heap must throw out_of_range rather than hand back
       a garbage value. */
    bool threw = false;
    try {
        h.pop();
    } catch (const std::out_of_range &) {
        threw = true;
    }
    CHECK(threw);

    threw = false;
    try {
        h.peek();
    } catch (const std::out_of_range &) {
        threw = true;
    }
    CHECK(threw);

    /* Duplicates and negative values must not confuse the comparisons. */
    const std::vector<int> mixed = {0, -1, 7, -1, 0, 0, -7};
    for (int value : mixed) {
        h.push(value);
    }
    CHECK(h.size() == mixed.size());
    CHECK(h.peek() == -7);
    CHECK(h.pop() == -7);
    CHECK(h.pop() == -1);
    CHECK(h.pop() == -1);
    CHECK(h.pop() == 0);
    CHECK(h.pop() == 0);
    CHECK(h.pop() == 0);
    CHECK(h.pop() == 7);
    CHECK(h.is_empty());

    /* The strongest check: push a scrambled list, drain it, and confirm the order
       is ascending. If any parent were bigger than a child, this would come out wrong. */
    for (int i = 0; i < 100; i++) {
        h.push((i * 37) % 100);
    }
    CHECK(h.size() == 100);
    for (int i = 0; i < 100; i++) {
        CHECK(h.pop() == i);
    }
    CHECK(h.is_empty());

    std::printf("heap tests passed\n");
    return 0;
}
