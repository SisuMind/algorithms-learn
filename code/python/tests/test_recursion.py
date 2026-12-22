"""Recursion tests: base cases, invalid input, and naive-vs-memo agreement."""

import pytest

from algods.algo.recursion import factorial, fibonacci, fibonacci_memo, power, sum_list


def test_base_cases() -> None:
    # region usage
    assert factorial(0) == 1
    assert factorial(5) == 120

    assert fibonacci(0) == 0
    assert fibonacci(1) == 1
    assert fibonacci(10) == 55

    assert fibonacci_memo(10) == 55

    assert power(7, 0) == 1
    assert power(2, 10) == 1024

    assert sum_list([]) == 0
    assert sum_list([1, 2, 3, 4]) == 10
    # endregion usage


def test_invalid_input_raises() -> None:
    with pytest.raises(ValueError):
        factorial(-1)
    with pytest.raises(ValueError):
        fibonacci(-1)
    with pytest.raises(ValueError):
        fibonacci_memo(-1)
    with pytest.raises(ValueError):
        power(2, -1)


def test_naive_and_memo_agree() -> None:
    # Keep the range small: the naive version doubles in cost per step.
    for n in range(21):
        assert fibonacci(n) == fibonacci_memo(n)


def test_power_by_squaring() -> None:
    assert power(3, 5) == 243
    assert power(0, 5) == 0
    assert power(1, 100) == 1
    assert power(-2, 3) == -8
    assert power(-2, 4) == 16
