#ifndef ALGODS_ALGO_DP_H
#define ALGODS_ALGO_DP_H

/* Header guard: it stops the same header being #included twice, which would define
   everything twice. */

#include <stdbool.h> /* bool lives here */
#include <stddef.h>  /* size_t lives here */

/*
 * Dynamic programming in C.
 *
 * Every function here solves its problem by *tabulation*: it allocates a table, fills
 * that table from the smallest subproblem upwards, and reads the answer off the last
 * cell. The table is what makes the runtime polynomial - each subproblem is solved once
 * and stored, instead of being recomputed by the exponential blow-up of naive recursion.
 *
 * C arrays do not carry their own length, which is why every signature takes
 * "a pointer to the first element + how many elements there are". The const on a
 * pointer promises the function will not modify the data; the compiler enforces it.
 *
 * C has no exceptions, so an error can only be signalled through the return value:
 * every function returns bool and hands its answer back through a pointer
 * out-parameter. false means "the input was rejected or memory ran out", and in that
 * case the out-parameter is left untouched, so a caller that ignores the return value
 * cannot accidentally read a half-written answer.
 */

/*
 * coin_change: the minimum number of coins that add up to exactly `amount`, written
 * into *out_min_coins. Each coin value may be used any number of times.
 *
 * Returns false when amount is negative or when the table cannot be allocated.
 * A legal amount that no combination of the coins can reach writes -1, because
 * "impossible" is an answer, not an error.
 */
bool coin_change(const int *coins, size_t n_coins, int amount, int *out_min_coins);

/*
 * longest_common_subsequence: the length of the longest subsequence that appears in
 * both sequences, written into *out_length. A subsequence keeps the original order but
 * may skip elements; "AB" is a subsequence of "ACB", "BA" is not.
 *
 * Returns false only when the table cannot be allocated. An empty sequence against
 * anything has length 0, which is a real answer rather than an error.
 */
bool longest_common_subsequence(const int *a, size_t n_a, const int *b, size_t n_b,
                                int *out_length);

/*
 * knapsack_01: the maximum total value of a subset of items whose total weight is at
 * most `capacity`, written into *out_value. Each item may be taken at most once - that
 * is the "0/1" in the name: an item is either in the subset or it is not.
 *
 * Returns false when capacity is negative or when the table cannot be allocated.
 * Zero capacity, or no items at all, gives 0.
 */
bool knapsack_01(const int *weights, const int *values, size_t n_items, int capacity,
                 int *out_value);

#endif /* ALGODS_ALGO_DP_H */
