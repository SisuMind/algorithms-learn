/**
 * Dynamic programming: three problems solved with bottom-up tables.
 *
 * Dynamic programming applies when a problem has overlapping subproblems and
 * optimal substructure. We fill a table from the smallest subproblem upwards
 * instead of recomputing the same sub-answer on every branch of a recursion.
 */

// region core
/**
 * Minimum number of coins summing to `amount`, or -1 if impossible.
 * Unlimited use of each coin. Time O(amount * coins.length), space O(amount).
 */
export function coinChange(coins: number[], amount: number): number {
  if (amount < 0) {
    throw new RangeError('amount must be non-negative');
  }
  // amount + 1 is a safe "unreachable" sentinel: the most coins ever needed is
  // `amount` (all ones), so no real answer can equal amount + 1.
  const unreachable = amount + 1;
  const dp = new Array<number>(amount + 1).fill(unreachable);
  dp[0] = 0;

  for (let a = 1; a <= amount; a++) {
    for (const coin of coins) {
      if (coin <= a) {
        dp[a] = Math.min(dp[a]!, (dp[a - coin] as number) + 1);
      }
    }
  }

  return dp[amount]! === unreachable ? -1 : dp[amount]!;
}

/**
 * Length of the longest subsequence common to `a` and `b`.
 * A subsequence keeps order but may skip elements. Time and space O(a*b).
 */
export function longestCommonSubsequence(a: number[], b: number[]): number {
  // dp[i][j] is the LCS of a[0..i) and b[0..j). Row 0 and column 0 start at 0.
  const dp: number[][] = Array.from({ length: a.length + 1 }, () =>
    new Array<number>(b.length + 1).fill(0),
  );

  for (let i = 1; i <= a.length; i++) {
    for (let j = 1; j <= b.length; j++) {
      if (a[i - 1] === b[j - 1]) {
        // Matching elements: extend the answer for the prefixes before them —
        // the diagonal move in the table.
        dp[i]![j] = (dp[i - 1]![j - 1] as number) + 1;
      } else {
        dp[i]![j] = Math.max(dp[i - 1]![j] as number, dp[i]![j - 1] as number);
      }
    }
  }

  return dp[a.length]![b.length] as number;
}

/**
 * Maximum total value of a subset with total weight at most `capacity`.
 * Each item may be taken once ("0/1"). Time O(n*capacity), space O(capacity).
 */
export function knapsack01(weights: number[], values: number[], capacity: number): number {
  if (capacity < 0) {
    throw new RangeError('capacity must be non-negative');
  }
  const dp = new Array<number>(capacity + 1).fill(0);

  for (let i = 0; i < weights.length; i++) {
    const weight = weights[i] as number;
    // Walk DOWNWARDS. Going upwards would let this same item be added again
    // within one pass — that is the unbounded knapsack, a different problem.
    for (let w = capacity; w >= weight; w--) {
      // The loop bounds guarantee w-weight is within 0..capacity, so the
      // indexed reads exist; `as number` satisfies noUncheckedIndexedAccess.
      dp[w] = Math.max(dp[w] as number, (dp[w - weight] as number) + (values[i] as number));
    }
  }

  return dp[capacity] as number;
}
// endregion core
