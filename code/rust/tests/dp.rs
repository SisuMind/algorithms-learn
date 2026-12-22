use algods::algo::dp::{coin_change, knapsack_01, longest_common_subsequence};

#[test]
fn coin_change_cases() {
    // region usage
    let coins = [1, 3, 4];

    /* Greedy would take 4 + 1 + 1 = 3 coins; the optimum is 3 + 3 = 2. */
    assert_eq!(coin_change(&coins, 6), Some(2));
    assert_eq!(coin_change(&coins, 0), Some(0));
    assert_eq!(coin_change(&[2], 3), None); /* impossible */
    // endregion usage

    assert_eq!(coin_change(&[1, 2, 5], 11), Some(3));
    assert_eq!(coin_change(&[1], -1), None);
}

#[test]
fn lcs_cases() {
    assert_eq!(longest_common_subsequence(&[1, 2, 3], &[1, 2, 3]), 3);
    assert_eq!(longest_common_subsequence(&[], &[1, 2, 3]), 0);
    assert_eq!(longest_common_subsequence(&[1, 2, 3], &[]), 0);
    assert_eq!(longest_common_subsequence(&[1, 2, 3], &[4, 5, 6]), 0);

    let a = "ABCBDAB".chars().collect::<Vec<_>>();
    let b = "BDCABA".chars().collect::<Vec<_>>();
    assert_eq!(longest_common_subsequence(&a, &b), 4);
}

#[test]
fn knapsack_cases() {
    let weights = [1, 3, 4];
    let values = [15, 20, 30];
    /* Items 0+1 weigh 4 and are worth 35; item 2 alone is worth 30. */
    assert_eq!(knapsack_01(&weights, &values, 4), Some(35));
    assert_eq!(knapsack_01(&weights, &values, 0), Some(0));
    /* Each item at most once: one item of weight 3 cannot be taken 3 times. */
    assert_eq!(knapsack_01(&[3], &[7], 10), Some(7));
    assert_eq!(knapsack_01(&[1], &[1], -1), None);
}
