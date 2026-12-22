#include "algods/algo/dp.h"

#include <limits.h> /* INT_MAX lives here */
#include <stdint.h> /* SIZE_MAX lives here */
#include <stdlib.h> /* malloc / free come from here */

/*
 * Dynamic programming by tabulation. Each function allocates one table, fills it from
 * the smallest subproblem to the largest, and reads the answer out of the table. No
 * recursion, so no stack frames pile up and no subproblem is ever solved twice.
 *
 * The two rules that keep the tables honest:
 *   1. The order of the loops is the algorithm. Changing it does not slow the code down,
 *      it silently computes a different problem.
 *   2. Every allocated table is freed on every return path, including the paths taken
 *      when something fails halfway. A leak in a failure path is the easiest kind of
 *      bug to ship, because the happy path hides it.
 */

// region core
bool coin_change(const int *coins, size_t n_coins, int amount, int *out_min_coins) {
    /* A negative target has no meaning: no combination of positive coins can add up to
       it, and amount + 1 would index a table that was never sized for it. Rejecting
       here keeps every later cast from size_t to int well defined. */
    if (amount < 0) {
        return false;
    }

    /*
     * table[s] = the fewest coins that make exactly s, or INT_MAX when s is not
     * reachable yet.
     *
     * INT_MAX rather than amount + 1 as the "unreachable" marker: adding 1 to INT_MAX
     * would overflow, and amount + 1 overflows too when amount is already INT_MAX.
     * We only ever add 1 to a cell that is NOT INT_MAX, so no addition can overflow.
     */
    size_t table_len = (size_t)amount + 1;
    int *table = malloc(table_len * sizeof(int));
    if (table == NULL) {
        /* Nothing was allocated, so there is nothing to release on this path. */
        return false;
    }

    /* Building the whole table from scratch costs the same as filling it lazily, and it
       removes any chance of reading a cell that was never initialised. */
    for (size_t s = 0; s < table_len; s++) {
        table[s] = INT_MAX;
    }
    /* The one cell we know without doing any work: making 0 needs 0 coins. Every other
       cell gets its value from smaller cells, and this is the bottom of that chain. */
    table[0] = 0;

    /*
     * Smallest subproblem first. For each sum s we try every coin that fits, and take
     * the best "one more coin on top of the answer for s - coin". Because s - coin is
     * strictly smaller than s and we go upwards, table[s - coin] is already final when
     * we read it. Looping the other way round would read a cell that is still INT_MAX.
     */
    for (size_t s = 1; s < table_len; s++) {
        for (size_t i = 0; i < n_coins; i++) {
            int coin = coins[i];
            /* A coin worth 0 or less can never make progress and would index outside
               the table, so skip it instead of trusting the caller. */
            if (coin <= 0) {
                continue;
            }
            if ((size_t)coin > s) {
                continue;
            }
            size_t rest = s - (size_t)coin;
            if (table[rest] == INT_MAX) {
                /* That remainder cannot be made at all, so this coin leads nowhere. */
                continue;
            }
            if (table[rest] + 1 < table[s]) {
                table[s] = table[rest] + 1;
            }
        }
    }

    /* Read the answer out of the last cell, then release the table before returning.
       Freeing after the read is fine: table[amount] is already copied into a local. */
    int best = table[amount];
    free(table);

    /* Impossible is an answer, not an error: the function still returns true. */
    *out_min_coins = (best == INT_MAX) ? -1 : best;
    return true;
}

bool longest_common_subsequence(const int *a, size_t n_a, const int *b, size_t n_b,
                                int *out_length) {
    /*
     * rows x cols grid where row i / column j means "the first i elements of a against
     * the first j elements of b". The extra row and column of zeros are the base case:
     * an empty prefix shares nothing with anything.
     *
     * One flat allocation instead of rows separate mallocs: a single free covers the
     * whole grid, so there is no chance of forgetting one of the rows on a failure
     * path. The cast of n_a + 1 happens before the multiplication, so the count cannot
     * overflow while we are still in the checked range.
     */
    size_t rows = n_a + 1;
    size_t cols = n_b + 1;
    /* The multiplication below can wrap around on huge inputs and hand us a table that
       is far smaller than we asked for, which would look like a random heap corruption
       later. Checked against SIZE_MAX before we allocate, not after. */
    if (cols != 0 && rows > SIZE_MAX / (cols * sizeof(int))) {
        return false;
    }
    int *table = malloc(rows * cols * sizeof(int));
    if (table == NULL) {
        return false;
    }

    /* Base cases: row 0 and column 0 are all zeros, which calloc-free code has to write
       by hand. Doing it first means the main loop never has to special-case i == 0 or
       j == 0. */
    for (size_t j = 0; j < cols; j++) {
        table[j] = 0;
    }
    for (size_t i = 0; i < rows; i++) {
        table[i * cols] = 0;
    }

    /*
     * Fill in reading order. The three cells a cell depends on (up-left, up, left) are
     * all written before it, so any order that visits rows top-down and columns
     * left-to-right works. Reading a cell that has not been written yet would just read
     * uninitialised memory, and that mistake is invisible in a small test.
     */
    for (size_t i = 1; i < rows; i++) {
        for (size_t j = 1; j < cols; j++) {
            if (a[i - 1] == b[j - 1]) {
                /* The two last elements match, so they can both be used: the best
                   answer here is the answer for the two shorter prefixes, plus 1.
                   This is the only branch that grows the subsequence. */
                table[i * cols + j] = table[(i - 1) * cols + (j - 1)] + 1;
            } else {
                /* The last elements differ, so at least one of them must be dropped.
                   We cannot tell which, so try both and keep the better one - that
                   "try both, keep the best" is the whole of the recurrence. */
                int drop_a = table[(i - 1) * cols + j];
                int drop_b = table[i * cols + (j - 1)];
                table[i * cols + j] = (drop_a > drop_b) ? drop_a : drop_b;
            }
        }
    }

    /* The bottom-right cell covers both whole sequences, so that is the answer. */
    int best = table[(rows - 1) * cols + (cols - 1)];
    free(table);

    *out_length = best;
    return true;
}

bool knapsack_01(const int *weights, const int *values, size_t n_items, int capacity,
                 int *out_value) {
    /* Same reason as coin_change: a negative capacity cannot be indexed, and rejecting
       it early keeps the table length meaningful. */
    if (capacity < 0) {
        return false;
    }

    /*
     * One row instead of the full items x capacity grid. table[c] = the best value
     * reachable with capacity c, considering the items processed so far. The old row
     * is overwritten in place, which is where the downward loop below earns its keep.
     */
    size_t table_len = (size_t)capacity + 1;
    int *table = malloc(table_len * sizeof(int));
    if (table == NULL) {
        return false;
    }

    /* With no items chosen yet, every capacity is worth 0. Filling the whole row up
       front means the loop below never reads an uninitialised cell. */
    for (size_t c = 0; c < table_len; c++) {
        table[c] = 0;
    }

    for (size_t i = 0; i < n_items; i++) {
        int w = weights[i];
        int v = values[i];
        /* A negative weight would make c - w point outside the table, so skip it instead
           of trusting the caller. A weight of 0 is fine: the item is free, and it is
           still added at most once because the loop below runs downward. */
        if (w < 0) {
            continue;
        }
        if (w > capacity) {
            continue;
        }
        /*
         * DOWNWARD on purpose. table[c - w] must still hold the value from BEFORE this
         * item was considered, otherwise the same item gets added twice and this
         * quietly becomes the *unbounded* knapsack, which allows every item any number
         * of times. Going upwards reads cells this very loop already rewrote, so the
         * item can be picked again and again; going downwards reads only the old row.
         * The bug is silent - the code still runs, the answer is just wrong.
         */
        for (int c = capacity; c >= w; c--) {
            int with_item = table[c - w] + v;
            if (with_item > table[c]) {
                table[c] = with_item;
            }
        }
    }

    /* capacity is the largest column, so table[capacity] already holds the best value
       for "at most capacity" - no need to scan the row for a maximum. */
    int best = table[capacity];
    free(table);

    *out_value = best;
    return true;
}
// endregion core
