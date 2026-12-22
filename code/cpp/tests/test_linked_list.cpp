#include "algods/ds/linked_list.hpp"

#include <cstdio>
#include <stdexcept>
#include <string>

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
    algods::LinkedList<int> list;

    // region usage
    /* Push at the front three times. The head always points at the most recently
       inserted node, so the list reads 3 -> 2 -> 1. */
    list.push_front(1);
    list.push_front(2);
    list.push_front(3);

    /* Pop the head node: v becomes 3, and the list is left as 2 -> 1. */
    int v = list.pop_front(); // 3

    /* Reverse in place: 2 -> 1 becomes 1 -> 2. */
    list.reverse();
    // endregion usage

    CHECK(v == 3);
    CHECK(list.size() == 2);
    CHECK(list.find(1) == 0);
    CHECK(list.find(2) == 1);
    CHECK(list.find(99) == -1); /* not found returns -1 */

    CHECK(list.pop_front() == 1);
    CHECK(list.pop_front() == 2);
    CHECK(list.empty());

    /* Popping an empty list must throw out_of_range rather than hand back a
       garbage value. */
    bool threw = false;
    try {
        list.pop_front();
    } catch (const std::out_of_range &) {
        threw = true;
    }
    CHECK(threw);

    /* Reversing an empty list is a no-op. */
    list.reverse();
    CHECK(list.empty());

    /* Template instantiation: the same code serving a different element type. */
    algods::LinkedList<std::string> names;
    names.push_front("a");
    names.push_front("b");
    names.reverse(); /* b -> a reversed into a -> b */
    CHECK(names.pop_front() == "a");
    CHECK(names.size() == 1);

    /* On leaving scope ~LinkedList deletes the nodes one by one, so nothing has to
       be freed by hand. */
    std::printf("linked_list tests passed\n");
    return 0;
}
