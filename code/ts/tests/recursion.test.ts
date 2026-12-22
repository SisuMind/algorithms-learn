import { describe, expect, it } from 'vitest';
import {
  factorial,
  fibonacci,
  fibonacciMemo,
  power,
  sumList,
} from '../src/algo/recursion';

describe('recursion', () => {
  it('handles base cases', () => {
    // region usage
    expect(factorial(0)).toBe(1);
    expect(factorial(5)).toBe(120);

    expect(fibonacci(0)).toBe(0);
    expect(fibonacci(1)).toBe(1);
    expect(fibonacci(10)).toBe(55);

    expect(fibonacciMemo(10)).toBe(55);

    expect(power(7, 0)).toBe(1);
    expect(power(2, 10)).toBe(1024);

    expect(sumList([])).toBe(0);
    expect(sumList([1, 2, 3, 4])).toBe(10);
    // endregion usage
  });

  it('rejects invalid input', () => {
    expect(() => factorial(-1)).toThrow(RangeError);
    expect(() => fibonacci(-1)).toThrow(RangeError);
    expect(() => fibonacciMemo(-1)).toThrow(RangeError);
    expect(() => power(2, -1)).toThrow(RangeError);
  });

  it('agrees between naive and memoised Fibonacci', () => {
    // Keep the range small: the naive version doubles in cost per step.
    for (let n = 0; n <= 20; n++) {
      expect(fibonacci(n)).toBe(fibonacciMemo(n));
    }
  });

  it('computes powers by squaring', () => {
    expect(power(3, 5)).toBe(243);
    expect(power(0, 5)).toBe(0);
    expect(power(1, 100)).toBe(1);
    expect(power(-2, 3)).toBe(-8);
    expect(power(-2, 4)).toBe(16);
  });
});
