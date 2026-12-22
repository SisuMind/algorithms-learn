//! Recursion: five functions that call themselves, with explicit base cases.

// region core
/// n! = n * (n-1) * ... * 1, with 0! = 1.
///
/// Returns `Option` rather than panicking on a negative input: without a
/// reachable base case the recursion would overflow the stack.
pub fn factorial(n: i32) -> Option<i64> {
    if n < 0 {
        return None;
    }
    if n == 0 {
        return Some(1);
    }
    factorial(n - 1).map(|rest| n as i64 * rest)
}

/// Naive Fibonacci: O(2^n) time because every branch recomputes the same values.
pub fn fibonacci(n: i32) -> Option<i64> {
    if n < 0 {
        return None;
    }
    if n < 2 {
        return Some(n as i64);
    }
    match (fibonacci(n - 1), fibonacci(n - 2)) {
        (Some(a), Some(b)) => Some(a + b),
        _ => None,
    }
}

/// Same values as `fibonacci`, but each sub-answer is computed once: O(n) time.
pub fn fibonacci_memo(n: i32) -> Option<i64> {
    if n < 0 {
        return None;
    }
    if n < 2 {
        return Some(n as i64);
    }
    /* Bottom-up tabulation. -1 means "not computed yet" and cannot collide
    with a real Fibonacci number. */
    let mut memo = vec![-1_i64; (n + 1) as usize];
    memo[0] = 0;
    memo[1] = 1;
    for k in 2..=n as usize {
        memo[k] = memo[k - 1] + memo[k - 2];
    }
    Some(memo[n as usize])
}

/// base^exp by repeated squaring: O(log exp) multiplications.
pub fn power(base: i64, exp: i32) -> Option<i64> {
    if exp < 0 {
        return None;
    }
    let mut result = 1_i64;
    let mut b = base;
    let mut e = exp;
    while e > 0 {
        if e % 2 == 1 {
            result *= b;
        }
        e /= 2;
        /* Square only while another bit remains: the final squaring could
        overflow even when the answer itself fits. */
        if e > 0 {
            b *= b;
        }
    }
    Some(result)
}

/// Recursive sum; the empty slice sums to 0.
///
/// The index avoids slicing: `&values[1..]` would still be cheap in Rust (it is
/// a view, not a copy), but an explicit index makes the O(n) recursion depth
/// obvious and matches the C and C++ versions.
pub fn sum_list(values: &[i32]) -> i64 {
    fn visit(values: &[i32], index: usize) -> i64 {
        if index >= values.len() {
            return 0;
        }
        values[index] as i64 + visit(values, index + 1)
    }
    visit(values, 0)
}
// endregion core
