using System;

namespace AlgorithmsLearn;

#region core
/// <summary>
/// Dynamic programming (DP): solve a big problem by first solving every smaller version
/// of it and writing those answers into a table, then reading the answer to the big
/// problem out of the table.
///
/// The trick is that a small answer is only ever computed once and is then reused. A
/// naive recursive solution recomputes the same sub-problem again and again and turns
/// exponential; the table makes it polynomial.
///
/// All three functions here are *bottom-up tabulation*: we start from the smallest
/// sub-problem (the base case) and fill the table in an order where every entry only
/// depends on entries that are already final. There is no recursion and no call stack
/// to grow — the table is the whole state.
/// </summary>
public static class Dp
{
    /// <summary>
    /// Coin change: the fewest coins whose values add up to exactly
    /// <paramref name="amount"/>, or -1 when no combination of coins works.
    ///
    /// Every coin may be used any number of times, so this is the *unbounded* variant.
    ///
    /// Time O(amount * coins.Length), space O(amount).
    /// </summary>
    /// <exception cref="ArgumentOutOfRangeException">amount is negative.</exception>
    public static int CoinChange(int[] coins, int amount)
    {
        // A negative target has no meaning, and the table below is sized amount + 1, so
        // refusing early avoids allocating a nonsensical array.
        if (amount < 0)
        {
            throw new ArgumentOutOfRangeException(nameof(amount), "amount must not be negative");
        }

        // dp[x] = the fewest coins that add up to exactly x.
        //
        // The table is filled left to right, and an entry only ever reads entries to its
        // left. That ordering is what lets a plain double loop do the whole job: by the
        // time we reach x, every smaller answer is already final, so nothing has to be
        // recomputed and there is no recursion.
        var dp = new int[amount + 1];

        // "Impossible" marker. No real answer can exceed amount, because the smallest
        // usable coin is worth 1, so amount + 1 can never collide with a real answer.
        // Using it instead of int.MaxValue also keeps dp[x - coin] + 1 from overflowing.
        int impossible = amount + 1;
        Array.Fill(dp, impossible);

        // Base case: zero coins add up to zero. Without it nothing would ever become
        // reachable and every entry would stay marked impossible.
        dp[0] = 0;

        for (int x = 1; x <= amount; x++)
        {
            foreach (int coin in coins)
            {
                // Skip anything that is not usable here: a coin worth 0 or less can never
                // help, and a coin worth more than x cannot be part of a sum of x.
                // The check also stops x - coin from indexing outside the table.
                if (coin <= 0 || coin > x)
                {
                    continue;
                }

                // Two choices: leave this coin out and keep dp[x], or take it and pay one
                // coin on top of the best answer for the remainder x - coin. Taking the
                // minimum is what makes the result optimal instead of just "one way that
                // happens to work".
                int candidate = dp[x - coin] + 1;
                if (candidate < dp[x])
                {
                    dp[x] = candidate;
                }
            }
        }

        // Still marked impossible means no combination reached amount, so report -1.
        return dp[amount] > amount ? -1 : dp[amount];
    }

    /// <summary>
    /// Longest common subsequence: the length of the longest sequence that appears in
    /// both <paramref name="a"/> and <paramref name="b"/> in the same relative order,
    /// though not necessarily in adjacent positions.
    ///
    /// An empty sequence has nothing in common with anything, so it gives 0.
    ///
    /// Time O(a.Length * b.Length), space O(a.Length * b.Length).
    /// </summary>
    public static int LongestCommonSubsequence(int[] a, int[] b)
    {
        int n = a.Length;
        int m = b.Length;

        // table[i, j] = the answer for the first i elements of a and the first j
        // elements of b.
        //
        // The extra row and column of zeros stand for "the empty prefix": the common
        // subsequence of anything with an empty sequence has length 0. Building them into
        // the table means the loop below never has to special-case i == 0 or j == 0,
        // which is where the off-by-one bugs usually hide.
        var table = new int[n + 1, m + 1];

        for (int i = 1; i <= n; i++)
        {
            for (int j = 1; j <= m; j++)
            {
                if (a[i - 1] == b[j - 1])
                {
                    // The two last elements match, so they extend whatever was best
                    // before both of them — the diagonal entry.
                    //
                    // i - 1 and j - 1, not i and j: the table is one longer than each
                    // array, so table index 0 means "no elements at all".
                    table[i, j] = table[i - 1, j - 1] + 1;
                }
                else
                {
                    // No match, so one of the two last elements must be dropped. Dropping
                    // from a is table[i - 1, j], dropping from b is table[i, j - 1], and
                    // the larger of the two is the best still possible. Taking the maximum
                    // is what keeps the answer optimal.
                    table[i, j] = Math.Max(table[i - 1, j], table[i, j - 1]);
                }
            }
        }

        // The bottom-right corner is the answer for the whole of both sequences.
        return table[n, m];
    }

    /// <summary>
    /// 0/1 knapsack: the highest total value of a subset of items whose total weight stays
    /// within <paramref name="capacity"/>. Each item may be taken at most once — that is
    /// what "0/1" means: take it (1) or leave it (0).
    ///
    /// Precondition: weights and values have the same length, one entry per item.
    ///
    /// Time O(items * capacity), space O(capacity).
    /// </summary>
    /// <exception cref="ArgumentOutOfRangeException">capacity is negative.</exception>
    /// <exception cref="ArgumentException">weights and values have different lengths.</exception>
    public static int Knapsack01(int[] weights, int[] values, int capacity)
    {
        if (capacity < 0)
        {
            throw new ArgumentOutOfRangeException(nameof(capacity), "capacity must not be negative");
        }

        // A length mismatch is a caller bug, not a knapsack problem: without this check it
        // would surface much later as an index error deep inside the loop.
        if (weights.Length != values.Length)
        {
            throw new ArgumentException("weights and values must have the same length");
        }

        // dp[c] = the best value reachable with a knapsack of capacity c, using only the
        // items considered so far. A single row is enough: once an item has been folded
        // in, the answers from before it are never needed again.
        var dp = new int[capacity + 1];

        for (int i = 0; i < weights.Length; i++)
        {
            int weight = weights[i];
            int value = values[i];

            // A weight of 0 or less is not a real item, and an item heavier than the whole
            // knapsack can never be packed. Skipping both also keeps capacity - weight
            // inside the table.
            if (weight <= 0 || weight > capacity)
            {
                continue;
            }

            // This loop MUST run downwards over capacity.
            //
            // dp[c - weight] has to be the value from BEFORE this item was considered.
            // Counting downwards guarantees that, because dp[c - weight] has not been
            // written yet during this pass. Counting upwards would read a dp[c - weight]
            // that already includes this very item, which lets the same item be packed
            // again and again — silently turning this into the *unbounded* knapsack and
            // returning a value that is too high.
            for (int c = capacity; c >= weight; c--)
            {
                // Either leave the item out (keep dp[c]) or take it: the best value for a
                // knapsack of capacity c - weight, plus this item's value.
                int candidate = dp[c - weight] + value;
                if (candidate > dp[c])
                {
                    dp[c] = candidate;
                }
            }
        }

        return dp[capacity];
    }
}
#endregion core
