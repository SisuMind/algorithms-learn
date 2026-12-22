#ifndef ALGODS_ALGO_RECURSION_H
#define ALGODS_ALGO_RECURSION_H

/* Header guard: it stops the same header being #included twice, which would define
   everything twice. */

#include <stdbool.h> /* the bool type */
#include <stddef.h>  /* size_t lives here */

/*
 * Recursion in C: every recursive function needs a base case it can reach, otherwise it
 * calls itself until the stack runs out.
 *
 * C has no exceptions and no Optional, so "this input is not allowed" can only be
 * reported through a return value. Four of the five functions here can refuse their
 * input (a negative count, a negative exponent), so they return bool and write their
 * answer through a pointer out-parameter:
 *
 *     long value;
 *     if (factorial(5, &value)) { use value; }
 *
 * On failure they return false and leave *out untouched, so a caller that ignores the
 * return value still sees an unchanged variable rather than a garbage one.
 *
 * The results are computed in long, which is 64 bits wide on the platforms this repo
 * targets. That is enough for 20! and for fib(92); beyond that the arithmetic overflows,
 * so large inputs are a caller mistake rather than something these functions detect.
 */

/*
 * n! = n * (n-1) * ... * 1, with 0! defined as 1.
 *
 * Returns false for a negative n: the recursion would otherwise step n -> n-1 -> n-2 ...
 * and never reach a base case.
 */
bool factorial(int n, long *out);

/*
 * The naive Fibonacci recursion: fib(n) = fib(n-1) + fib(n-2), with fib(0) = 0 and
 * fib(1) = 1. It recomputes the same values over and over, so it costs O(2^n) -- fine
 * for teaching and for small n, hopeless past a few dozen.
 *
 * Returns false for a negative n.
 */
bool fibonacci(int n, long *out);

/*
 * The same numbers as fibonacci, but every value is computed once and remembered in a
 * table, which turns O(2^n) into O(n). The table lives on the heap and is freed before
 * the function returns.
 *
 * Returns false for a negative n, and also when the table cannot be allocated; in both
 * cases *out is left untouched.
 */
bool fibonacci_memo(int n, long *out);

/*
 * base raised to a non-negative exponent, by repeated squaring: O(log exp) multiplications
 * instead of the O(exp) a loop of multiplications would need.
 *
 * Returns false for a negative exponent. There is no integer answer for base^-1, and
 * recursing on a negative exponent would halve towards -1 forever instead of reaching 0.
 */
bool power(int base, int exp, long *out);

/*
 * The sum of values[0..n-1], computed by recursion. An empty list sums to 0.
 *
 * This one cannot fail: n is unsigned, so there is no negative case to reject, and it
 * allocates nothing. It returns the sum directly. Cost is O(n) time and O(n) stack
 * frames, which is the price of expressing the loop as recursion.
 */
long sum_list(const int *values, size_t n);

#endif /* ALGODS_ALGO_RECURSION_H */
