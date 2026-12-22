"""Recursion: five small functions that call themselves.

Every recursive function needs a base case and a recursive step that moves
towards it. Missing either one means infinite recursion and a stack overflow.
"""

# region core
def factorial(n: int) -> int:
    """n! = n * (n-1) * ... * 1, with 0! defined as 1.

    Time O(n), space O(n) because each call occupies a stack frame. The result
    grows fast — 21! already exceeds what this tutorial cares about.
    """
    if n < 0:
        raise ValueError("factorial of a negative number")
    if n == 0:
        # The empty product is 1, not 0. Getting this wrong zeroes every answer.
        return 1
    return n * factorial(n - 1)


def fibonacci(n: int) -> int:
    """Naive recursive Fibonacci: fib(0)=0, fib(1)=1, fib(n)=fib(n-1)+fib(n-2).

    O(2^n) time: the same values are recomputed on every branch of the call tree.
    Kept as the "before" picture that fibonacci_memo improves on.
    """
    if n < 0:
        raise ValueError("fibonacci of a negative index")
    if n < 2:
        return n
    return fibonacci(n - 1) + fibonacci(n - 2)


def fibonacci_memo(n: int) -> int:
    """Same values as fibonacci, computed once each: O(n) time, O(n) space.

    Memoisation changes the running time, never the answer.
    """
    if n < 0:
        raise ValueError("fibonacci of a negative index")
    memo: dict[int, int] = {0: 0, 1: 1}

    def visit(k: int) -> int:
        if k not in memo:
            # Store before returning, otherwise later branches recompute it.
            memo[k] = visit(k - 1) + visit(k - 2)
        return memo[k]

    return visit(n)


def power(base: int, exp: int) -> int:
    """base**exp by exponentiation by squaring: O(log exp) multiplications.

    Read the exponent in binary: each set bit contributes the current power of
    base to the product, and that power squares as we move to the next bit.
    """
    if exp < 0:
        raise ValueError("negative exponent")
    result = 1
    while exp > 0:
        if exp % 2 == 1:
            result *= base
        exp //= 2
        # Square only while another bit remains: the last squaring could
        # overflow even when the answer itself fits.
        if exp > 0:
            base *= base
    return result


def sum_list(values: list[int]) -> int:
    """Recursive sum; the empty list sums to 0.

    O(n) time and O(n) stack frames — expressing a loop as recursion has a real
    cost, and a very long list would hit Python's recursion limit.
    """
    def visit(index: int) -> int:
        # An index avoids slicing: values[1:] would copy the whole tail on every
        # call and turn an O(n) recursion into O(n^2) copying.
        if index >= len(values):
            return 0
        return values[index] + visit(index + 1)

    return visit(0)
# endregion core
