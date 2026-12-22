//! Dynamic programming: three classic problems solved with bottom-up tables.

// region core
/// Minimum number of coins summing to `amount`, or `None` if impossible.
/// Unlimited use of each coin. Time O(amount * n), space O(amount).
pub fn coin_change(coins: &[i32], amount: i32) -> Option<i32> {
    if amount < 0 {
        return None;
    }
    /* amount + 1 is a safe "unreachable" sentinel: the most coins ever needed
    is `amount` (all ones), so no real answer can equal amount + 1. */
    let unreachable = amount + 1;
    let mut dp = vec![unreachable; (amount + 1) as usize];
    dp[0] = 0; // zero coins make zero

    for a in 1..=amount {
        for &coin in coins {
            if coin <= a {
                let idx = a as usize;
                dp[idx] = dp[idx].min(dp[(a - coin) as usize] + 1);
            }
        }
    }

    let answer = dp[amount as usize];
    if answer == unreachable {
        None
    } else {
        Some(answer)
    }
}

/// Length of the longest subsequence common to `a` and `b`.
/// A subsequence keeps order but may skip elements. Time and space O(|a| * |b|).
pub fn longest_common_subsequence<T: PartialEq>(a: &[T], b: &[T]) -> usize {
    /* dp[i][j] is the LCS of a[..i] and b[..j]. Row 0 and column 0 start at
    zero because the LCS against an empty sequence is empty. */
    let mut dp = vec![vec![0_usize; b.len() + 1]; a.len() + 1];

    for i in 1..=a.len() {
        for j in 1..=b.len() {
            if a[i - 1] == b[j - 1] {
                /* Matching elements: extend the answer for the prefixes before
                them — the diagonal move in the table. */
                dp[i][j] = dp[i - 1][j - 1] + 1;
            } else {
                dp[i][j] = dp[i - 1][j].max(dp[i][j - 1]);
            }
        }
    }

    dp[a.len()][b.len()]
}

/// Maximum total value of a subset with total weight at most `capacity`.
/// Each item may be taken once ("0/1"). Time O(n * capacity), space O(capacity).
pub fn knapsack_01(weights: &[i32], values: &[i32], capacity: i32) -> Option<i32> {
    if capacity < 0 {
        return None;
    }
    let mut dp = vec![0_i32; (capacity + 1) as usize];

    for (weight, value) in weights.iter().zip(values.iter()) {
        /* Walk DOWNWARDS. Going upwards would let this same item be added again
        within one pass — that is the unbounded knapsack. */
        for w in (0..=capacity).rev() {
            if w >= *weight {
                let idx = w as usize;
                let prev = (w - weight) as usize;
                dp[idx] = dp[idx].max(dp[prev] + value);
            }
        }
    }

    Some(dp[capacity as usize])
}
// endregion core
