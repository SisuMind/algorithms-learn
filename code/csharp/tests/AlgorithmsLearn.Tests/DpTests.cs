using System;
using Xunit;

namespace AlgorithmsLearn.Tests;

public class DpTests
{
    [Fact]
    public void UsageSample()
    {
        #region usage
        // Coin change: pay 6 using coins of 1, 3 and 4. Grabbing the biggest coin first
        // would give 4 + 1 + 1, three coins; the table finds 3 + 3, two coins.
        int[] coins = { 1, 3, 4 };
        int fewest = Dp.CoinChange(coins, 6);

        // Longest common subsequence: 1, 4, 8 appears in both sequences, in that order.
        int[] a = { 1, 2, 3, 4, 7, 8 };
        int[] b = { 1, 5, 4, 6, 8, 9 };
        int common = Dp.LongestCommonSubsequence(a, b);

        // 0/1 knapsack with capacity 4: the two weight-2 items are worth 6 together,
        // while the single weight-4 item is worth only 5.
        int[] weights = { 4, 2, 2 };
        int[] values = { 5, 3, 3 };
        int best = Dp.Knapsack01(weights, values, 4);
        #endregion usage

        Assert.Equal(2, fewest);
        Assert.Equal(3, common);
        Assert.Equal(6, best);
    }

    [Fact]
    public void CoinChangeAmountZeroNeedsNoCoins()
    {
        // Nothing to pay means nothing to hand over — the base case of the table.
        Assert.Equal(0, Dp.CoinChange(new[] { 1, 3, 4 }, 0));
        Assert.Equal(0, Dp.CoinChange(Array.Empty<int>(), 0));
    }

    [Fact]
    public void CoinChangeEmptyCoinSetCannotPayAnything()
    {
        // No coins at all: every positive amount is unreachable, and -1 says so.
        Assert.Equal(-1, Dp.CoinChange(Array.Empty<int>(), 1));
        Assert.Equal(-1, Dp.CoinChange(Array.Empty<int>(), 100));
    }

    [Fact]
    public void CoinChangeReportsImpossibleCombination()
    {
        // Both coin sets are even, so no odd amount can ever be reached exactly.
        Assert.Equal(-1, Dp.CoinChange(new[] { 2, 4 }, 7));

        // A single coin of 2 cannot make 3 either.
        Assert.Equal(-1, Dp.CoinChange(new[] { 2 }, 3));

        // Every coin is larger than the target.
        Assert.Equal(-1, Dp.CoinChange(new[] { 5, 7 }, 1));
    }

    [Fact]
    public void CoinChangeBeatsGreedy()
    {
        // The classic case where "take the largest coin that fits" is wrong: greedy pays
        // 4 + 1 + 1 (three coins), the optimum is 3 + 3 (two coins). A function that
        // only tried the greedy choice would answer 3 here.
        Assert.Equal(2, Dp.CoinChange(new[] { 1, 3, 4 }, 6));

        // Same idea one step bigger: greedy pays 4 + 4 + 1 (three coins) for 9, while
        // 3 + 3 + 3 is also three coins and 4 + 3 + 1 + 1 would be four.
        Assert.Equal(3, Dp.CoinChange(new[] { 1, 3, 4 }, 9));
    }

    [Fact]
    public void CoinChangeHandlesOrdinaryAmounts()
    {
        // 5 + 5 + 1 is the well-known answer for the classic 1 / 2 / 5 coin set.
        Assert.Equal(3, Dp.CoinChange(new[] { 1, 2, 5 }, 11));

        // An exact single coin.
        Assert.Equal(1, Dp.CoinChange(new[] { 1, 2, 5 }, 5));

        // The same amount in one denomination repeated.
        Assert.Equal(4, Dp.CoinChange(new[] { 3 }, 12));

        // Amount smaller than every coin except the penny.
        Assert.Equal(2, Dp.CoinChange(new[] { 1, 5, 10 }, 2));
    }

    [Fact]
    public void CoinChangeRejectsNegativeAmount()
    {
        // A negative target is a caller mistake, never a silent "0 coins".
        Assert.Throws<ArgumentOutOfRangeException>(() => Dp.CoinChange(new[] { 1, 2, 5 }, -1));
        Assert.Throws<ArgumentOutOfRangeException>(() => Dp.CoinChange(Array.Empty<int>(), -7));
    }

    [Fact]
    public void LongestCommonSubsequenceOfEmptyInputIsZero()
    {
        // An empty sequence shares nothing with anything, including another empty one.
        Assert.Equal(0, Dp.LongestCommonSubsequence(Array.Empty<int>(), Array.Empty<int>()));
        Assert.Equal(0, Dp.LongestCommonSubsequence(Array.Empty<int>(), new[] { 1, 2, 3 }));
        Assert.Equal(0, Dp.LongestCommonSubsequence(new[] { 1, 2, 3 }, Array.Empty<int>()));
    }

    [Fact]
    public void LongestCommonSubsequenceOfIdenticalSequencesIsTheirLength()
    {
        // Every element matches in order, so the whole sequence is the answer.
        Assert.Equal(4, Dp.LongestCommonSubsequence(new[] { 1, 2, 3, 4 }, new[] { 1, 2, 3, 4 }));
        Assert.Equal(1, Dp.LongestCommonSubsequence(new[] { 42 }, new[] { 42 }));
    }

    [Fact]
    public void LongestCommonSubsequenceOfDisjointSequencesIsZero()
    {
        // Nothing in common at all, not even a single element.
        Assert.Equal(0, Dp.LongestCommonSubsequence(new[] { 1, 2, 3 }, new[] { 4, 5, 6 }));
        Assert.Equal(0, Dp.LongestCommonSubsequence(new[] { 7 }, new[] { 8 }));
    }

    [Fact]
    public void LongestCommonSubsequenceNeedsTheRightOrder()
    {
        // 1, 4, 8 appears in both, but 4, 7 and 2, 3 do not line up.
        Assert.Equal(3, Dp.LongestCommonSubsequence(new[] { 1, 2, 3, 4, 7, 8 }, new[] { 1, 5, 4, 6, 8, 9 }));

        // Same multiset, reversed: only one element can be kept in order.
        Assert.Equal(1, Dp.LongestCommonSubsequence(new[] { 1, 2, 3 }, new[] { 3, 2, 1 }));

        // The best pair is 3 followed by 2, which both sequences contain in that order.
        Assert.Equal(2, Dp.LongestCommonSubsequence(new[] { 1, 2, 3, 1, 2, 3 }, new[] { 3, 2, 1 }));

        // A match at the very end of one side only counts if the other side reaches it.
        Assert.Equal(2, Dp.LongestCommonSubsequence(new[] { 5, 6, 7 }, new[] { 6, 9, 7 }));
    }

    [Fact]
    public void KnapsackOfEmptyInputIsZero()
    {
        // Nothing to pack, or nowhere to pack it: both give zero value.
        Assert.Equal(0, Dp.Knapsack01(Array.Empty<int>(), Array.Empty<int>(), 10));
        Assert.Equal(0, Dp.Knapsack01(new[] { 1, 2 }, new[] { 10, 20 }, 0));
    }

    [Fact]
    public void KnapsackIgnoresItemsHeavierThanTheCapacity()
    {
        // The only item does not fit, so the knapsack stays empty rather than throwing.
        Assert.Equal(0, Dp.Knapsack01(new[] { 10 }, new[] { 99 }, 5));
    }

    [Fact]
    public void KnapsackDoesNotSimplyTakeTheMostValuableItem()
    {
        // Capacity 4. The most valuable single item is worth 5, but the two lighter items
        // together are worth 6, so the greedy "biggest value first" answer of 5 is wrong.
        Assert.Equal(6, Dp.Knapsack01(new[] { 4, 2, 2 }, new[] { 5, 3, 3 }, 4));
    }

    [Fact]
    public void KnapsackUsesEachItemAtMostOnce()
    {
        // One item of weight 3 and value 4 in a knapsack of capacity 10. If the inner loop
        // ran upwards over capacity this item would be packed three times and the answer
        // would be 12; the 0/1 rule caps it at one copy.
        Assert.Equal(4, Dp.Knapsack01(new[] { 3 }, new[] { 4 }, 10));

        // Two identical items: two copies fit, three do not.
        Assert.Equal(8, Dp.Knapsack01(new[] { 3, 3 }, new[] { 4, 4 }, 6));
    }

    [Fact]
    public void KnapsackTakesEverythingThatFits()
    {
        // Total weight 6 is within capacity 10, so every item is packed.
        Assert.Equal(60, Dp.Knapsack01(new[] { 1, 2, 3 }, new[] { 10, 20, 30 }, 10));

        // Capacity 8 with items (1, 1), (3, 4), (4, 5), (5, 7): weights 3 and 5 fit
        // exactly and are worth 11, beating any other combination.
        Assert.Equal(11, Dp.Knapsack01(new[] { 1, 3, 4, 5 }, new[] { 1, 4, 5, 7 }, 8));
    }

    [Fact]
    public void KnapsackMatchesBruteForceOverEverySubset()
    {
        // Eight items and every capacity from 0 to 20, each checked against a plain
        // bitmask enumeration of all 256 subsets. This is the safety net for the table
        // filling: any off-by-one or wrong loop direction shows up here.
        int[] weights = { 2, 3, 4, 5, 6, 7, 1, 8 };
        int[] values = { 3, 4, 5, 6, 7, 8, 2, 9 };

        for (int capacity = 0; capacity <= 20; capacity++)
        {
            int expected = 0;

            for (int mask = 0; mask < (1 << weights.Length); mask++)
            {
                int totalWeight = 0;
                int totalValue = 0;

                for (int i = 0; i < weights.Length; i++)
                {
                    if ((mask & (1 << i)) != 0)
                    {
                        totalWeight += weights[i];
                        totalValue += values[i];
                    }
                }

                if (totalWeight <= capacity && totalValue > expected)
                {
                    expected = totalValue;
                }
            }

            Assert.Equal(expected, Dp.Knapsack01(weights, values, capacity));
        }
    }

    [Fact]
    public void KnapsackRejectsNegativeCapacity()
    {
        // A negative capacity has no meaning and must never be clamped to zero.
        Assert.Throws<ArgumentOutOfRangeException>(() => Dp.Knapsack01(new[] { 1 }, new[] { 1 }, -1));
        Assert.Throws<ArgumentOutOfRangeException>(() => Dp.Knapsack01(Array.Empty<int>(), Array.Empty<int>(), -5));
    }

    [Fact]
    public void KnapsackRejectsMismatchedWeightsAndValues()
    {
        // One entry per item in both arrays; a mismatch is a caller bug.
        Assert.Throws<ArgumentException>(() => Dp.Knapsack01(new[] { 1, 2 }, new[] { 10 }, 5));
        Assert.Throws<ArgumentException>(() => Dp.Knapsack01(new[] { 1 }, new[] { 10, 20 }, 5));
    }
}
