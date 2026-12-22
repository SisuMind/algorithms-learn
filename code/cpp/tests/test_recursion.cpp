#include "algods/algo/recursion.hpp"

#include <cstdio>
#include <stdexcept>
#include <vector>

/* Not <cassert>: Release builds define NDEBUG and compile assertions away. */
#define CHECK(cond)                                                                  \
    do {                                                                             \
        if (!(cond)) {                                                               \
            std::fprintf(stderr, "CHECK failed: %s (%s:%d)\n", #cond, __FILE__, __LINE__); \
            return 1;                                                                \
        }                                                                            \
    } while (0)

int main() {
    // region usage
    CHECK(algods::factorial(5) == 120);
    CHECK(algods::fibonacci(10) == 55);
    CHECK(algods::fibonacci_memo(10) == 55);
    CHECK(algods::power(2, 10) == 1024);

    std::vector<int> values{1, 2, 3, 4};
    CHECK(algods::sum_list(values) == 10);
    // endregion usage

    /* Base cases. */
    CHECK(algods::factorial(0) == 1);
    CHECK(algods::fibonacci(0) == 0);
    CHECK(algods::fibonacci(1) == 1);
    CHECK(algods::fibonacci_memo(0) == 0);
    CHECK(algods::power(7, 0) == 1);
    CHECK(algods::sum_list({}) == 0);

    /* Invalid input must throw, never recurse forever. */
    bool threw = false;
    try { algods::factorial(-1); } catch (const std::invalid_argument &) { threw = true; }
    CHECK(threw);

    threw = false;
    try { algods::fibonacci(-1); } catch (const std::invalid_argument &) { threw = true; }
    CHECK(threw);

    threw = false;
    try { algods::fibonacci_memo(-1); } catch (const std::invalid_argument &) { threw = true; }
    CHECK(threw);

    threw = false;
    try { algods::power(2, -1); } catch (const std::invalid_argument &) { threw = true; }
    CHECK(threw);

    /* Naive and memoised versions agree; no timing, just values. */
    for (int n = 0; n <= 20; ++n) {
        CHECK(algods::fibonacci(n) == algods::fibonacci_memo(n));
    }

    CHECK(algods::power(3, 5) == 243);
    CHECK(algods::power(-2, 3) == -8);

    std::printf("recursion tests passed\n");
    return 0;
}
