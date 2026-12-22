#include "algods/algo/dp.h"

#include <stdio.h>

/*
 * We do not use assert from <assert.h>: a Release build defines NDEBUG and compiles the
 * assertions away entirely, which would turn the tests into an empty run.
 * So we define our own CHECK, which prints where it failed and returns 1.
 */
#define CHECK(cond)                                                              \
    do {                                                                         \
        if (!(cond)) {                                                           \
            fprintf(stderr, "CHECK failed: %s (%s:%d)\n", #cond, __FILE__, __LINE__); \
            return 1;                                                            \
        }                                                                        \
    } while (0)

int main(void) {
    // region usage
    /* Coin change: fewest coins that make an exact amount. Coins may be reused. */
    const int coins[] = {1, 3, 4};
    int min_coins = -1;
    /* Returns false only on a bad amount or out-of-memory; -1 is a real answer. */
    bool ok = coin_change(coins, 3, 6, &min_coins); /* min_coins = 2 (3 + 3) */

    /* Longest common subsequence: how long a sequence both share, order preserved. */
    const int a[] = {1, 2, 3, 4, 5};
    const int b[] = {2, 4, 5, 6};
    int lcs_len = -1;
    longest_common_subsequence(a, 5, b, 4, &lcs_len); /* lcs_len = 3 (2, 4, 5) */

    /* 0/1 knapsack: best value whose total weight stays within the capacity. */
    const int weights[] = {2, 3, 4};
    const int values[] = {3, 4, 5};
    int best_value = -1;
    knapsack_01(weights, values, 3, 5, &best_value); /* best_value = 7 (2 + 3) */
    // endregion usage

    CHECK(ok);
    CHECK(min_coins == 2);
    CHECK(lcs_len == 3);
    CHECK(best_value == 7);

    /* ---- coin_change ---- */

    /* Making 0 always needs 0 coins, even with no coins at all to choose from. */
    int out = -1;
    CHECK(coin_change(coins, 3, 0, &out));
    CHECK(out == 0);
    CHECK(coin_change(NULL, 0, 0, &out));
    CHECK(out == 0);

    /* Empty coin set against a positive amount: impossible, so -1 rather than false. */
    CHECK(coin_change(NULL, 0, 7, &out));
    CHECK(out == -1);

    /* An amount no combination can reach: every coin is even, the target is odd. */
    const int evens[] = {2, 4};
    CHECK(coin_change(evens, 2, 7, &out));
    CHECK(out == -1);

    /* A target smaller than the smallest coin is also unreachable. */
    const int big_coins[] = {5, 7};
    CHECK(coin_change(big_coins, 2, 3, &out));
    CHECK(out == -1);

    /*
     * The case greedy gets wrong. Greedy takes the largest coin that fits: 4 + 1 + 1 =
     * 6, three coins. The optimum is 3 + 3 = 6, two coins. This is exactly why the
     * table tries every coin at every sum instead of committing to one choice.
     */
    CHECK(coin_change(coins, 3, 6, &out));
    CHECK(out == 2);

    /* Standard sample: amount 11 from {1, 2, 5} is 5 + 5 + 1. */
    const int us_coins[] = {1, 2, 5};
    CHECK(coin_change(us_coins, 3, 11, &out));
    CHECK(out == 3);

    /* A single denomination: the answer is amount / coin when it divides exactly. */
    const int fives[] = {5};
    CHECK(coin_change(fives, 1, 20, &out));
    CHECK(out == 4);
    CHECK(coin_change(fives, 1, 22, &out));
    CHECK(out == -1);

    /* A negative amount is rejected, and the out-parameter is left untouched. */
    out = 12345;
    CHECK(!coin_change(coins, 3, -1, &out));
    CHECK(out == 12345);

    /* ---- longest_common_subsequence ---- */

    /* An empty sequence shares nothing with anything, including another empty one. */
    int len = -1;
    CHECK(longest_common_subsequence(NULL, 0, a, 5, &len));
    CHECK(len == 0);
    CHECK(longest_common_subsequence(a, 5, NULL, 0, &len));
    CHECK(len == 0);
    CHECK(longest_common_subsequence(NULL, 0, NULL, 0, &len));
    CHECK(len == 0);

    /* Identical sequences: the subsequence is the whole thing. */
    CHECK(longest_common_subsequence(a, 5, a, 5, &len));
    CHECK(len == 5);

    /* Disjoint sequences: nothing in common, so 0. */
    const int c[] = {7, 8, 9};
    CHECK(longest_common_subsequence(a, 5, c, 3, &len));
    CHECK(len == 0);

    /* A common subsequence does not have to be contiguous. 1, 4, 5 skips elements of
       the first sequence, which is what makes this a subsequence and not a substring. */
    const int d[] = {1, 4, 5};
    CHECK(longest_common_subsequence(a, 5, d, 3, &len));
    CHECK(len == 3);

    /* Order matters: 1, 2 appears in a but not in the reversed copy of it. */
    const int reversed[] = {5, 4, 3, 2, 1};
    CHECK(longest_common_subsequence(a, 5, reversed, 5, &len));
    CHECK(len == 1);

    /* The textbook sample: "ABCBDAB" against "BDCABA" is 4. */
    const int x[] = {1, 2, 3, 2, 4, 1, 2};
    const int y[] = {2, 4, 3, 1, 2, 1};
    CHECK(longest_common_subsequence(x, 7, y, 6, &len));
    CHECK(len == 4);

    /* A longer table, so an off-by-one in the grid indexing shows up as a wrong count. */
    static int p[64];
    static int q[64];
    for (int i = 0; i < 64; i++) {
        p[i] = i;
        q[i] = 63 - i;
    }
    CHECK(longest_common_subsequence(p, 64, q, 64, &len));
    CHECK(len == 1);

    /* ---- knapsack_01 ---- */

    /* Zero capacity or no items: nothing can be taken, so the value is 0. */
    int value = -1;
    CHECK(knapsack_01(weights, values, 3, 0, &value));
    CHECK(value == 0);
    CHECK(knapsack_01(NULL, NULL, 0, 10, &value));
    CHECK(value == 0);

    /*
     * Taking the single most valuable item is wrong here. Item 2 (weight 4, value 5)
     * leaves room for nothing else, giving 5. Items 0 and 1 together weigh 5 and are
     * worth 7. Greedy by value picks the wrong answer, the table does not.
     */
    CHECK(knapsack_01(weights, values, 3, 5, &value));
    CHECK(value == 7);

    /* A capacity larger than the total weight means everything fits. */
    CHECK(knapsack_01(weights, values, 3, 100, &value));
    CHECK(value == 12);

    /* Capacity below every weight: the subset is empty. */
    CHECK(knapsack_01(weights, values, 3, 1, &value));
    CHECK(value == 0);

    /*
     * The unbounded-knapsack trap. With capacity 6 and one item of weight 2 worth 3,
     * taking it three times would give 9. A 0/1 knapsack may take it once, so the answer
     * is 3. An upward capacity loop produces 9 and fails this check.
     */
    const int one_w[] = {2};
    const int one_v[] = {3};
    CHECK(knapsack_01(one_w, one_v, 1, 6, &value));
    CHECK(value == 3);

    /* Weights 1..4, values 1, 3, 4, 5, capacity 8: the best subset is items
       1+3+4 (weight 8, value 10). Items 2+4 would only be worth 8. */
    const int tw[] = {1, 2, 3, 4};
    const int tv[] = {1, 3, 4, 5};
    CHECK(knapsack_01(tw, tv, 4, 8, &value));
    CHECK(value == 10);

    /* A negative capacity is rejected and the out-parameter is left untouched. */
    value = 12345;
    CHECK(!knapsack_01(weights, values, 3, -1, &value));
    CHECK(value == 12345);

    printf("dp tests passed\n");
    return 0;
}
