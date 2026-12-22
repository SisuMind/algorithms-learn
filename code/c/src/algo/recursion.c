#include "algods/algo/recursion.h"

#include <stdlib.h>

// region core
bool factorial(int n, long *out) {
    /* Reject a negative input before the first recursive call. Without this the
       chain n -> n-1 -> n-2 ... would never reach the base case and would overflow
       the stack. On failure *out is left untouched. */
    if (n < 0) {
        return false;
    }
    /* Base case: 0! is 1, the empty product. */
    if (n == 0) {
        *out = 1;
        return true;
    }
    long rest;
    if (!factorial(n - 1, &rest)) {
        return false;
    }
    *out = (long)n * rest;
    return true;
}

bool fibonacci(int n, long *out) {
    if (n < 0) {
        return false;
    }
    /* One condition covers both base cases: fib(0)=0 and fib(1)=1. */
    if (n < 2) {
        *out = n;
        return true;
    }
    /* Two recursive calls: this is why the naive version is O(2^n). */
    long a, b;
    if (!fibonacci(n - 1, &a) || !fibonacci(n - 2, &b)) {
        return false;
    }
    *out = a + b;
    return true;
}

bool fibonacci_memo(int n, long *out) {
    if (n < 0) {
        return false;
    }
    if (n < 2) {
        *out = n;
        return true;
    }
    /* -1 means "not computed yet": no Fibonacci number is negative, so the
       sentinel cannot collide with a real answer. */
    long *memo = malloc(((size_t)n + 1) * sizeof(long));
    if (memo == NULL) {
        return false;
    }
    for (size_t i = 0; i <= (size_t)n; ++i) {
        memo[i] = -1;
    }
    memo[0] = 0;
    memo[1] = 1;
    /* Bottom-up tabulation: fill from 2 upwards so every sub-answer is ready
       before it is needed. Same O(n) result as top-down memoisation, no stack. */
    for (int i = 2; i <= n; ++i) {
        memo[(size_t)i] = memo[(size_t)i - 1] + memo[(size_t)i - 2];
    }
    *out = memo[(size_t)n];
    free(memo);
    return true;
}

bool power(int base, int exp, long *out) {
    /* A negative exponent has no integer answer. Reject it before the halving
       loop, which would otherwise converge on -1 forever. */
    if (exp < 0) {
        return false;
    }
    long result = 1;
    while (exp > 0) {
        if (exp % 2 == 1) {
            result *= base;
        }
        exp /= 2;
        /* Square only when another bit remains: the final squaring could
           overflow even though the answer itself fits. */
        if (exp > 0) {
            base *= base;
        }
    }
    *out = result;
    return true;
}

long sum_list(const int *values, size_t n) {
    /* n is unsigned so there is no invalid input to reject. Base case first,
       then head plus the sum of the tail — one recursive frame per element. */
    if (n == 0) {
        return 0;
    }
    return values[0] + sum_list(values + 1, n - 1);
}
// endregion core
