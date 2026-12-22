"""Dynamic programming tests: bottom-up tables, three classic problems."""

import pytest

from algods.algo.dp import coin_change, knapsack_01, longest_common_subsequence


def test_coin_change() -> None:
    # region usage
    coins = [1, 3, 4]

    # Greedy would take 4 + 1 + 1 = 3 coins; the optimum is 3 + 3 = 2.
    assert coin_change(coins, 6) == 2
    assert coin_change(coins, 0) == 0
    assert coin_change([2], 3) == -1  # impossible
    # endregion usage

    assert coin_change([1, 2, 5], 11) == 3  # 5 + 5 + 1
    with pytest.raises(ValueError):
        coin_change([1], -1)


def test_longest_common_subsequence() -> None:
    assert longest_common_subsequence([1, 2, 3], [1, 2, 3]) == 3
    assert longest_common_subsequence([], [1, 2, 3]) == 0
    assert longest_common_subsequence([1, 2, 3], []) == 0
    assert longest_common_subsequence([1, 2, 3], [4, 5, 6]) == 0
    # "ABCBDAB" vs "BDCABA" has LCS length 4.
    assert longest_common_subsequence(list("ABCBDAB"), list("BDCABA")) == 4


def test_knapsack_01() -> None:
    weights = [1, 3, 4]
    values = [15, 20, 30]
    # Capacity 4: items 0+1 weigh 4 and are worth 35, which beats item 2
    # alone (weight 4, value 30). A greedy by value-per-weight would pick
    # item 0 first and then be unable to fit item 1.
    assert knapsack_01(weights, values, 4) == 35

    assert knapsack_01(weights, values, 0) == 0
    assert knapsack_01([], [], 10) == 0
    # Each item at most once: with capacity 10 and a single item, the answer is
    # that item's value, not a multiple of it.
    assert knapsack_01([3], [7], 10) == 7

    with pytest.raises(ValueError):
        knapsack_01([1], [1], -1)
