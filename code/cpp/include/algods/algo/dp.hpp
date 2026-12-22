#pragma once

#include <algorithm>
#include <stdexcept>
#include <vector>

namespace algods {

// region core
/*
 * Dynamic programming: three problems solved by filling a table from the
 * smallest subproblem upwards (bottom-up tabulation).
 *
 * All three are templates so the tests can feed numbers and sequences alike.
 */

/*
 * Minimum number of coins summing to `amount`, or -1 if impossible. Unlimited
 * use of each coin. Time O(amount * n), space O(amount).
 */
inline int coin_change(const std::vector<int> &coins, int amount) {
    if (amount < 0) {
        throw std::invalid_argument("amount must be non-negative");
    }
    /* amount + 1 is a safe "unreachable" sentinel: the most coins ever needed
       is `amount` (all ones), so no real answer can equal amount + 1. */
    const int unreachable = amount + 1;
    std::vector<int> dp(static_cast<std::size_t>(amount) + 1, unreachable);
    dp[0] = 0; // zero coins make zero

    for (int a = 1; a <= amount; ++a) {
        for (int coin : coins) {
            if (coin <= a) {
                dp[static_cast<std::size_t>(a)] =
                    std::min(dp[static_cast<std::size_t>(a)],
                             dp[static_cast<std::size_t>(a - coin)] + 1);
            }
        }
    }

    return dp[static_cast<std::size_t>(amount)] == unreachable
               ? -1
               : dp[static_cast<std::size_t>(amount)];
}

/*
 * Length of the longest subsequence common to a and b. A subsequence keeps
 * order but may skip elements. Time and space O(|a| * |b|).
 */
inline int longest_common_subsequence(const std::vector<int> &a, const std::vector<int> &b) {
    /* dp[i][j] is the LCS of a[0..i) and b[0..j). Row 0 and column 0 start at
       zero because the LCS against an empty sequence is empty. */
    std::vector<std::vector<int>> dp(a.size() + 1, std::vector<int>(b.size() + 1, 0));

    for (std::size_t i = 1; i <= a.size(); ++i) {
        for (std::size_t j = 1; j <= b.size(); ++j) {
            if (a[i - 1] == b[j - 1]) {
                /* Matching elements: extend the answer for the prefixes before
                   them — the diagonal move in the table. */
                dp[i][j] = dp[i - 1][j - 1] + 1;
            } else {
                /* Skip the last element of one sequence. */
                dp[i][j] = std::max(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }

    return dp[a.size()][b.size()];
}

/*
 * Maximum total value of a subset with total weight at most capacity. Each
 * item may be taken once ("0/1"). Time O(n * capacity), space O(capacity).
 */
inline int knapsack_01(const std::vector<int> &weights, const std::vector<int> &values,
                       int capacity) {
    if (capacity < 0) {
        throw std::invalid_argument("capacity must be non-negative");
    }
    std::vector<int> dp(static_cast<std::size_t>(capacity) + 1, 0);

    for (std::size_t i = 0; i < weights.size(); ++i) {
        const int weight = weights[i];
        /* Walk DOWNWARDS. Going upwards would let this same item be added
           again within one pass — that is the unbounded knapsack. */
        for (int w = capacity; w >= weight; --w) {
            dp[static_cast<std::size_t>(w)] =
                std::max(dp[static_cast<std::size_t>(w)],
                         dp[static_cast<std::size_t>(w - weight)] + values[i]);
        }
    }

    return dp[static_cast<std::size_t>(capacity)];
}
// endregion core

} // namespace algods
