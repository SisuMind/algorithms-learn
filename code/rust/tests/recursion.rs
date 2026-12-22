use algods::algo::recursion::{factorial, fibonacci, fibonacci_memo, power, sum_list};

#[test]
fn base_cases() {
    // region usage
    assert_eq!(factorial(0), Some(1));
    assert_eq!(factorial(5), Some(120));

    assert_eq!(fibonacci(0), Some(0));
    assert_eq!(fibonacci(1), Some(1));
    assert_eq!(fibonacci(10), Some(55));

    assert_eq!(fibonacci_memo(10), Some(55));
    assert_eq!(power(2, 10), Some(1024));

    assert_eq!(sum_list(&[]), 0);
    assert_eq!(sum_list(&[1, 2, 3, 4]), 10);
    // endregion usage
}

#[test]
fn invalid_input_returns_none() {
    assert_eq!(factorial(-1), None);
    assert_eq!(fibonacci(-1), None);
    assert_eq!(fibonacci_memo(-1), None);
    assert_eq!(power(2, -1), None);
}

#[test]
fn naive_and_memo_agree() {
    /* Keep the range small: the naive version doubles in cost per step. */
    for n in 0..=20 {
        assert_eq!(fibonacci(n), fibonacci_memo(n));
    }
}

#[test]
fn power_by_squaring() {
    assert_eq!(power(3, 5), Some(243));
    assert_eq!(power(0, 5), Some(0));
    assert_eq!(power(1, 100), Some(1));
    assert_eq!(power(-2, 3), Some(-8));
    assert_eq!(power(-2, 4), Some(16));
}
