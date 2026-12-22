#pragma once
/* #pragma once is the modern spelling; it does the same job as an include-guard
   macro: it guarantees this file is compiled only once. */

#include <cstddef>
#include <stdexcept>
#include <vector>

namespace algods {

// region core
/*
 * Recursion: five small functions that call themselves.
 *
 * Every recursive function needs two things: a base case it can answer without
 * recursing, and a recursive step that always moves *towards* that base case. Miss
 * either one and the calls pile up until the stack runs out.
 *
 * The functions are marked inline because this is a header-only library: the header
 * may be included by many translation units, and without inline the linker would
 * complain about the same function being defined more than once.
 */

/*
 * factorial(n) = n * (n-1) * ... * 1, with 0! defined as 1.
 *
 * The return type is long long rather than int because the values explode: 13! no
 * longer fits in a 32-bit int. Even long long overflows past 20!, and this function
 * does not check for that - signed overflow is undefined behaviour in C++, so a
 * caller asking for 21! or more is simply wrong.
 */
inline long long factorial(int n) {
    /* Reject a negative input before recursing. A negative n has no factorial, and
       without this check n - 1 would march further and further below zero forever
       instead of ever reaching the base case. C++ has exceptions, so a bad argument
       is thrown rather than returned - far harder for a caller to ignore. */
    if (n < 0) {
        throw std::invalid_argument("factorial of a negative number");
    }
    /* Base case. 0! is 1, not 0 - a product of no factors is the empty product, which
       is 1. Getting this wrong makes every larger factorial come out as 0. */
    if (n == 0) {
        return 1;
    }
    /* Recursive step: n! = n * (n-1)!. The argument shrinks by one every call, so the
       chain must reach 0 in exactly n steps. */
    return static_cast<long long>(n) * factorial(n - 1);
}

/*
 * The Fibonacci numbers, the textbook example of a recursion that does far too much
 * work: fib(n) = fib(n-1) + fib(n-2), with fib(0) = 0 and fib(1) = 1.
 *
 * Naive and exponential - O(2^n) - because every call recomputes values that other
 * calls already computed. fib(40) makes well over 300 million calls. It is kept
 * here as the *before* picture that fibonacci_memo below improves on.
 */
inline int fibonacci(int n) {
    /* Same reason as in factorial: without this a negative index would recurse
       downwards forever. */
    if (n < 0) {
        throw std::invalid_argument("fibonacci of a negative index");
    }
    /* One condition covers both base cases: for n == 0 the answer is 0 and for n == 1
       it is 1, which is exactly what n itself is. Writing `return n` avoids two
       separate branches that could disagree. */
    if (n < 2) {
        return n;
    }
    /* Two recursive calls, so the call tree branches and the work doubles per level. */
    return fibonacci(n - 1) + fibonacci(n - 2);
}

namespace detail {
/*
 * The memoised worker. `memo[k]` holds fib(k) once it has been computed, or the
 * sentinel -1 while it has not. -1 is safe because no Fibonacci number is negative.
 */
inline int fibonacci_memo_from(std::vector<int> &memo, int n) {
    /* The answer may already be there from an earlier branch of the call tree - that
       early return is the entire point of memoisation, and it is what turns the
       exponential call tree into a linear one. */
    if (memo[static_cast<std::size_t>(n)] != -1) {
        return memo[static_cast<std::size_t>(n)];
    }
    /* Same two base cases as fibonacci, for the leaves the memo starts out holding. */
    if (n < 2) {
        return n;
    }
    const int value = fibonacci_memo_from(memo, n - 1) + fibonacci_memo_from(memo, n - 2);
    /* Store before returning, otherwise the next branch recomputes it anyway and we
       are back to the exponential version. */
    memo[static_cast<std::size_t>(n)] = value;
    return value;
}
} // namespace detail

/*
 * The same Fibonacci values as fibonacci, but O(n) time and O(n) space: a vector
 * remembers every sub-answer so each fib(k) is computed once instead of once per
 * path through the call tree.
 *
 * The result is identical to fibonacci(n) for every n - memoisation changes the
 * running time, never the answer.
 */
inline int fibonacci_memo(int n) {
    if (n < 0) {
        throw std::invalid_argument("fibonacci of a negative index");
    }
    if (n < 2) {
        return n;
    }
    /* n + 1 slots, one per index 0..n, all pre-filled with the "not computed yet"
       sentinel. Sized n + 1 rather than n because index n itself is needed. */
    std::vector<int> memo(static_cast<std::size_t>(n) + 1, -1);
    return detail::fibonacci_memo_from(memo, n);
}

/*
 * base raised to exp by squaring, in O(log exp) multiplications instead of the O(exp)
 * a loop of `result *= base` would take.
 *
 * The idea: write exp in binary and walk its bits. Each bit tells us whether the
 * current power of base is needed in the product, and the power doubles as we go
 * (base, base^2, base^4, ...) instead of growing by one. 2^1024 therefore costs about
 * ten squarings rather than a thousand multiplications.
 *
 * The return type is long long, and like factorial it does not detect overflow.
 */
inline long long power(long long base, int exp) {
    /* A negative exponent has no integer answer (1 / base^k), so it is rejected
       rather than silently mis-handled by the halving loop below. */
    if (exp < 0) {
        throw std::invalid_argument("negative exponent");
    }
    /* exp == 0 gives 1 for every base, including 0^0, which C++ evaluates the same
       way. Starting from 1 rather than from base is what makes that fall out for
       free - the loop below simply never runs. */
    long long result = 1;
    while (exp > 0) {
        /* The low bit of exp. Odd exponent means this power of base belongs in the
           product. */
        if (exp % 2 == 1) {
            result *= base;
        }
        /* Halve the exponent. `exp /= 2` rather than `exp >>= 1` keeps the code
           readable; both drop the bit we just consumed. */
        exp /= 2;
        /* Square base for the next bit - but only when another bit is left. Skipping
           the last squaring is not just tidy: it avoids one multiplication that
           could overflow long long even though the final result would not have
           (2^62 is representable, 2^64 is not). */
        if (exp > 0) {
            base *= base;
        }
    }
    return result;
}

namespace detail {
/*
 * The recursive worker behind sum_list. It sums values[index..] and returns 0 once
 * the index runs off the end, so the caller never needs a separate length argument.
 */
inline int sum_list_from(const std::vector<int> &values, std::size_t index) {
    /* Base case: nothing left to add. Comparing against size() rather than
       index == size() - 1 keeps the empty vector safe, because size() - 1 would wrap
       around to SIZE_MAX for an empty vector. */
    if (index >= values.size()) {
        return 0;
    }
    /* Head plus the sum of the tail. Each call advances the index by one, so the
       recursion is exactly as deep as the vector is long - which is also why this is
       a toy: a vector of a million elements would overflow the stack. */
    return values[index] + sum_list_from(values, index + 1);
}
} // namespace detail

/*
 * The sum of a vector of ints, computed recursively. An empty vector sums to 0.
 */
inline int sum_list(const std::vector<int> &values) {
    /* The public entry point only supplies the starting index. */
    return detail::sum_list_from(values, 0);
}
// endregion core

} // namespace algods
