using System;
using System.Collections.Generic;

namespace AlgorithmsLearn;

#region core
/// <summary>
/// Recursion: five functions that call themselves.
///
/// Each one needs a base case it can answer directly and a recursive step that
/// moves towards it. Without either, the calls pile up until the stack overflows.
/// </summary>
public static class Recursion
{
    /// <summary>
    /// n! = n * (n-1) * ... * 1, with 0! = 1 (the empty product).
    ///
    /// Throws on negative n instead of recursing forever. Time O(n),
    /// space O(n) in call frames.
    /// </summary>
    public static long Factorial(int n)
    {
        if (n < 0)
        {
            throw new ArgumentOutOfRangeException(nameof(n));
        }

        if (n == 0)
        {
            return 1;
        }

        return n * Factorial(n - 1);
    }

    /// <summary>
    /// Naive recursive Fibonacci: O(2^n) time because every branch recomputes
    /// the same values. Kept as the "before" picture for FibonacciMemo.
    /// </summary>
    public static long Fibonacci(int n)
    {
        if (n < 0)
        {
            throw new ArgumentOutOfRangeException(nameof(n));
        }

        if (n < 2)
        {
            return n;
        }

        return Fibonacci(n - 1) + Fibonacci(n - 2);
    }

    /// <summary>
    /// Same values as Fibonacci, each computed once: O(n) time and space.
    /// Memoisation changes the running time, never the answer.
    /// </summary>
    public static long FibonacciMemo(int n)
    {
        if (n < 0)
        {
            throw new ArgumentOutOfRangeException(nameof(n));
        }

        var memo = new Dictionary<int, long> { [0] = 0, [1] = 1 };

        long Visit(int k)
        {
            if (!memo.TryGetValue(k, out long value))
            {
                // Store before returning, or later branches recompute it.
                value = Visit(k - 1) + Visit(k - 2);
                memo[k] = value;
            }

            return value;
        }

        return Visit(n);
    }

    /// <summary>
    /// base^exp by exponentiation by squaring: O(log exp) multiplications.
    /// </summary>
    public static long Power(long @base, int exp)
    {
        if (exp < 0)
        {
            throw new ArgumentOutOfRangeException(nameof(exp));
        }

        long result = 1;
        long b = @base;
        int e = exp;
        while (e > 0)
        {
            if (e % 2 == 1)
            {
                result *= b;
            }

            e /= 2;
            // Square only while another bit remains: the final squaring could
            // overflow even when the answer itself fits.
            if (e > 0)
            {
                b *= b;
            }
        }

        return result;
    }

    /// <summary>
    /// Recursive sum; an empty array sums to 0.
    ///
    /// An index avoids copying the tail on every call, which would turn O(n)
    /// into O(n^2).
    /// </summary>
    public static long SumList(int[] values)
    {
        long Visit(int index)
        {
            if (index >= values.Length)
            {
                return 0;
            }

            return values[index] + Visit(index + 1);
        }

        return Visit(0);
    }
}
#endregion core
