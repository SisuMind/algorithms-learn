#include "algods/algo/dp.hpp"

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
    std::vector<int> coins{1, 3, 4};

    /* Greedy would take 4 + 1 + 1 = 3 coins; the optimum is 3 + 3 = 2. */
    CHECK(algods::coin_change(coins, 6) == 2);
    CHECK(algods::coin_change(coins, 0) == 0);
    CHECK(algods::coin_change({2}, 3) == -1); /* impossible */
    // endregion usage

    CHECK(algods::coin_change({1, 2, 5}, 11) == 3);

    CHECK(algods::longest_common_subsequence({1, 2, 3}, {1, 2, 3}) == 3);
    CHECK(algods::longest_common_subsequence({}, {1, 2, 3}) == 0);
    CHECK(algods::longest_common_subsequence({1, 2, 3}, {}) == 0);
    CHECK(algods::longest_common_subsequence({1, 2, 3}, {4, 5, 6}) == 0);

    std::vector<int> weights{1, 3, 4};
    std::vector<int> values{15, 20, 30};
    /* Items 0+1 weigh 4 and are worth 35; item 2 alone is worth 30. */
    CHECK(algods::knapsack_01(weights, values, 4) == 35);
    CHECK(algods::knapsack_01(weights, values, 0) == 0);
    /* Each item at most once: one item of weight 3 cannot be taken 3 times. */
    CHECK(algods::knapsack_01({3}, {7}, 10) == 7);

    bool threw = false;
    try { algods::coin_change({1}, -1); } catch (const std::invalid_argument &) { threw = true; }
    CHECK(threw);

    threw = false;
    try { algods::knapsack_01({1}, {1}, -1); } catch (const std::invalid_argument &) { threw = true; }
    CHECK(threw);

    std::printf("dp tests passed\n");
    return 0;
}
