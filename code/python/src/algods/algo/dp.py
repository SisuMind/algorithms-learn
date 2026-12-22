"""Dynamic programming: three problems solved with bottom-up tables.

Dynamic programming applies when a problem has overlapping subproblems and
optimal substructure. Instead of recomputing the same sub-answer on every branch
of a recursion, we fill a table from the smallest subproblem upwards and read
the answer off the last cell.
"""

# region core
def coin_change(coins: list[int], amount: int) -> int:
    """Minimum number of coins summing to amount, or -1 if impossible.

    Unlimited use of each coin. Time O(amount * len(coins)), space O(amount).
    """
    if amount < 0:
        raise ValueError("amount must be non-negative")

    # dp[a] is the fewest coins needed for amount a. Infinity means "not reached
    # yet" — using a big int instead of float keeps every value an integer.
    inf = amount + 1
    dp: list[int] = [inf] * (amount + 1)
    dp[0] = 0  # zero coins are needed to make zero

    for a in range(1, amount + 1):
        for coin in coins:
            # Only consider a coin that fits in the amount we are building.
            if coin <= a:
                dp[a] = min(dp[a], dp[a - coin] + 1)

    return -1 if dp[amount] == inf else dp[amount]


def longest_common_subsequence(a: list[int], b: list[int]) -> int:
    """Length of the longest subsequence common to both sequences.

    A subsequence keeps the original order but may skip elements. Time and
    space are O(len(a) * len(b)).
    """
    # dp[i][j] is the LCS length of a[:i] and b[:j]. Row 0 and column 0 are
    # already filled with 0: the LCS against an empty sequence is empty.
    dp = [[0] * (len(b) + 1) for _ in range(len(a) + 1)]

    for i in range(1, len(a) + 1):
        for j in range(1, len(b) + 1):
            if a[i - 1] == b[j - 1]:
                # Matching last elements: extend the answer for the prefixes
                # before them. That is the diagonal move in the table.
                dp[i][j] = dp[i - 1][j - 1] + 1
            else:
                # Skip the last element of one sequence: take the better of
                # the cell above and the cell to the left.
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1])

    return dp[len(a)][len(b)]


def knapsack_01(weights: list[int], values: list[int], capacity: int) -> int:
    """Maximum total value with total weight at most capacity.

    Each item may be taken at most once — that is the "0/1". Time
    O(len(items) * capacity), space O(capacity).
    """
    if capacity < 0:
        raise ValueError("capacity must be non-negative")

    # dp[w] is the best value achievable with weight at most w.
    dp = [0] * (capacity + 1)
    for i, weight in enumerate(weights):
        value = values[i]
        # Walk DOWNWARDS. Going upwards would let the same item be added again
        # within this pass — that is the unbounded knapsack, a different problem.
        for w in range(capacity, weight - 1, -1):
            dp[w] = max(dp[w], dp[w - weight] + value)

    return dp[capacity]
# endregion core
