#include "algods/ds/stack.hpp"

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
    algods::Stack<int> s;

    // region usage
    /* Push 1, 2, 3 in order. The top of the stack is the last one pushed: 3. */
    s.push(1);
    s.push(2);
    s.push(3);

    /* peek only looks, it does not remove anything, so the top is still 3. */
    int top = s.peek(); // 3

    /* pop takes the top off and returns it, in exactly the reverse of the push
       order: 3, 2, 1. */
    int v = s.pop(); // 3
    v = s.pop();     // 2
    v = s.pop();     // 1
    // endregion usage

    CHECK(top == 3);
    CHECK(v == 1);
    CHECK(s.empty());
    CHECK(s.size() == 0);

    /* pop / peek on an empty stack must throw out_of_range rather than hand back
       a garbage value. */
    bool threw = false;
    try {
        s.pop();
    } catch (const std::out_of_range &) {
        threw = true;
    }
    CHECK(threw);

    threw = false;
    try {
        s.peek();
    } catch (const std::out_of_range &) {
        threw = true;
    }
    CHECK(threw);

    /* Template instantiation: the same code serving a different element type. */
    algods::Stack<std::string> names;
    names.push("a");
    names.push("b");
    CHECK(names.pop() == "b");
    CHECK(names.size() == 1);

    std::printf("stack tests passed\n");
    return 0;
}
