import { describe, expect, it } from 'vitest';
import { binarySearch, binarySearchRecursive, linearSearch } from '../src/algo/searching';

/*
 * One table of cases, checked against all three functions. The very same cases are used
 * by the Python, C, C++, Rust and C# suites.
 */
const SORTED = [1, 3, 5, 7, 9, 11];

const CASES: ReadonlyArray<readonly [readonly number[], number, number]> = [
  [SORTED, 1, 0], // present at the first position
  [SORTED, 11, 5], // present at the last position
  [SORTED, 7, 3], // present in the middle
  [SORTED, 0, -1], // absent and smaller than everything
  [SORTED, 99, -1], // absent and larger than everything
  [SORTED, 4, -1], // absent, sitting between two present values
  [[], 7, -1], // empty input
  [[42], 42, 0], // single element, hit
  [[42], 7, -1], // single element, miss
];

describe('Searching', () => {
  it('usage sample', () => {
    // region usage
    // Binary search is only allowed to touch data that is already sorted ascending.
    const a = [1, 3, 5, 7, 9, 11];

    // linearSearch looks at every element, so it does not care about the order.
    const first = linearSearch(a, 7);

    // binarySearch halves the candidate range each step: 6 elements need at most 3.
    const second = binarySearch(a, 7);
    const missing = binarySearch(a, 4);

    // The recursive version gives exactly the same answers.
    const third = binarySearchRecursive(a, 7);
    // endregion usage

    expect(first).toBe(3);
    expect(second).toBe(3);
    expect(missing).toBe(-1);
    expect(third).toBe(3);
  });

  it('linear search handles every case', () => {
    for (const [a, target, expected] of CASES) {
      expect(linearSearch(a, target)).toBe(expected);
    }
  });

  it('binary search handles every case', () => {
    for (const [a, target, expected] of CASES) {
      expect(binarySearch(a, target)).toBe(expected);
    }
  });

  it('recursive binary search handles every case', () => {
    for (const [a, target, expected] of CASES) {
      expect(binarySearchRecursive(a, target)).toBe(expected);
    }
  });

  it('linear search works on unsorted input', () => {
    // linearSearch makes no ordering assumption, so an unsorted array is fine.
    expect(linearSearch([5, 1, 4, 2, 3], 2)).toBe(3);
  });

  it('binary search on unsorted input is silently wrong', () => {
    // The headline caveat: no exception, no error, just a wrong answer. It discards half
    // of the array on every comparison, which is only sound when the array is sorted;
    // here it walks straight past the 2 at index 3. The exact wrong answer is not a
    // contract — the point is that nothing complains.
    expect(linearSearch([5, 1, 4, 2, 3], 2)).toBe(3);
    expect(binarySearch([5, 1, 4, 2, 3], 2)).toBe(-1);
  });

  it('duplicates return some matching index', () => {
    // With duplicates binary search promises *an* index holding the target, not the first.
    const a = [1, 2, 2, 2, 2, 3];
    const hit = binarySearch(a, 2);
    expect(hit).not.toBe(-1);
    expect(a[hit]).toBe(2);
  });

  it('handles a large sorted array', () => {
    // A few thousand elements, so an off-by-one shows up immediately. Only the two
    // binary searches run here: linearSearch once per element would be O(n^2).
    const big: number[] = [];
    for (let i = 0; i < 4096; i++) {
      big.push(i * 2);
    }
    for (let i = 0; i < big.length; i++) {
      const value = big[i] as number;
      expect(binarySearch(big, value)).toBe(i);
      expect(binarySearchRecursive(big, value)).toBe(i);
    }

    // Values that are not there: every odd number falls between two present values, and
    // 4096 * 2 is just past the end.
    for (let odd = 1; odd < 4096 * 2; odd += 2) {
      expect(binarySearch(big, odd)).toBe(-1);
    }
    expect(binarySearch(big, 4096 * 2)).toBe(-1);
  });
});
