import { describe, expect, it } from 'vitest';
import { coinChange, knapsack01, longestCommonSubsequence } from '../src/algo/dp';

describe('dynamic programming', () => {
  it('solves coin change', () => {
    // region usage
    const coins = [1, 3, 4];

    // Greedy would take 4 + 1 + 1 = 3 coins; the optimum is 3 + 3 = 2.
    expect(coinChange(coins, 6)).toBe(2);
    expect(coinChange(coins, 0)).toBe(0);
    expect(coinChange([2], 3)).toBe(-1); // impossible
    // endregion usage

    expect(coinChange([1, 2, 5], 11)).toBe(3);
    expect(() => coinChange([1], -1)).toThrow(RangeError);
  });

  it('solves longest common subsequence', () => {
    expect(longestCommonSubsequence([1, 2, 3], [1, 2, 3])).toBe(3);
    expect(longestCommonSubsequence([], [1, 2, 3])).toBe(0);
    expect(longestCommonSubsequence([1, 2, 3], [])).toBe(0);
    expect(longestCommonSubsequence([1, 2, 3], [4, 5, 6])).toBe(0);
  });

  it('solves 0/1 knapsack', () => {
    const weights = [1, 3, 4];
    const values = [15, 20, 30];
    // Items 0+1 weigh 4 and are worth 35; item 2 alone is worth 30.
    expect(knapsack01(weights, values, 4)).toBe(35);
    expect(knapsack01(weights, values, 0)).toBe(0);
    // Each item at most once: one item of weight 3 cannot be taken 3 times.
    expect(knapsack01([3], [7], 10)).toBe(7);
    expect(() => knapsack01([1], [1], -1)).toThrow(RangeError);
  });
});
