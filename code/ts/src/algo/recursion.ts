/**
 * Recursion: five functions that call themselves.
 *
 * Every recursive function needs a base case it can answer directly and a
 * recursive step that moves towards it. Missing either one piles up calls until
 * the stack overflows.
 */

// region core
/**
 * n! = n * (n-1) * ... * 1, with 0! = 1.
 *
 * Throws on a negative input: without a reachable base case the recursion would
 * never stop. Time O(n), space O(n) in call frames.
 */
export function factorial(n: number): number {
  if (n < 0) {
    throw new RangeError('factorial of a negative number');
  }
  if (n === 0) {
    // The empty product is 1, not 0.
    return 1;
  }
  return n * factorial(n - 1);
}

/**
 * Naive recursive Fibonacci: O(2^n) time.
 *
 * Kept as the "before" picture that fibonacciMemo improves on.
 */
export function fibonacci(n: number): number {
  if (n < 0) {
    throw new RangeError('fibonacci of a negative index');
  }
  if (n < 2) {
    return n;
  }
  return fibonacci(n - 1) + fibonacci(n - 2);
}

/**
 * Same values as fibonacci, computed once each: O(n) time and O(n) space.
 */
export function fibonacciMemo(n: number): number {
  if (n < 0) {
    throw new RangeError('fibonacci of a negative index');
  }
  const memo: number[] = [0, 1];
  const visit = (k: number): number => {
    if (memo[k] === undefined) {
      // Store before returning, or later branches recompute the same value.
      memo[k] = visit(k - 1) + visit(k - 2);
    }
    return memo[k];
  };
  return visit(n);
}

/**
 * base^exp by exponentiation by squaring: O(log exp) multiplications.
 */
export function power(base: number, exp: number): number {
  if (exp < 0) {
    throw new RangeError('negative exponent');
  }
  let result = 1;
  let b = base;
  let e = exp;
  while (e > 0) {
    if (e % 2 === 1) {
      result *= b;
    }
    e = Math.floor(e / 2);
    if (e > 0) {
      b *= b;
    }
  }
  return result;
}

/**
 * Recursive sum; the empty array sums to 0.
 *
 * An index avoids slicing, which would copy the tail on every call and turn an
 * O(n) recursion into O(n^2) copying.
 */
export function sumList(values: number[]): number {
  const visit = (index: number): number => {
    if (index >= values.length) {
      return 0;
    }
    // index < values.length was checked above, so the element exists.
    return (values[index] as number) + visit(index + 1);
  };
  return visit(0);
}
// endregion core
