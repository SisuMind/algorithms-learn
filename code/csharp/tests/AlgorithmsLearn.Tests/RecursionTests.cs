using System;
using Xunit;

namespace AlgorithmsLearn.Tests;

public class RecursionTests
{
    [Fact]
    public void BaseCases()
    {
        #region usage
        Assert.Equal(1, Recursion.Factorial(0));
        Assert.Equal(120, Recursion.Factorial(5));

        Assert.Equal(0, Recursion.Fibonacci(0));
        Assert.Equal(1, Recursion.Fibonacci(1));
        Assert.Equal(55, Recursion.Fibonacci(10));

        Assert.Equal(55, Recursion.FibonacciMemo(10));

        Assert.Equal(1, Recursion.Power(7, 0));
        Assert.Equal(1024, Recursion.Power(2, 10));

        Assert.Equal(0, Recursion.SumList(Array.Empty<int>()));
        Assert.Equal(10, Recursion.SumList(new[] { 1, 2, 3, 4 }));
        #endregion usage
    }

    [Fact]
    public void InvalidInputThrows()
    {
        Assert.Throws<ArgumentOutOfRangeException>(() => Recursion.Factorial(-1));
        Assert.Throws<ArgumentOutOfRangeException>(() => Recursion.Fibonacci(-1));
        Assert.Throws<ArgumentOutOfRangeException>(() => Recursion.FibonacciMemo(-1));
        Assert.Throws<ArgumentOutOfRangeException>(() => Recursion.Power(2, -1));
    }

    [Fact]
    public void NaiveAndMemoAgree()
    {
        // Keep the range small: the naive version doubles in cost per step.
        for (int n = 0; n <= 20; n++)
        {
            Assert.Equal(Recursion.Fibonacci(n), Recursion.FibonacciMemo(n));
        }
    }

    [Fact]
    public void PowerBySquaring()
    {
        Assert.Equal(243, Recursion.Power(3, 5));
        Assert.Equal(0, Recursion.Power(0, 5));
        Assert.Equal(1, Recursion.Power(1, 100));
        Assert.Equal(-8, Recursion.Power(-2, 3));
        Assert.Equal(16, Recursion.Power(-2, 4));
    }
}
