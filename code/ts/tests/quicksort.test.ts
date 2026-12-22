import { describe, expect, it } from 'vitest';
import { partition, quicksort } from '../src/algo/quicksort';

/** True when the array is in ascending order. */
function isSorted(a: number[]): boolean {
  for (let i = 1; i < a.length; i++) {
    if ((a[i - 1] as number) > (a[i] as number)) {
      return false;
    }
  }
  return true;
}

describe('Quicksort', () => {
  it('sorts a small array', () => {
    const a = [5, 2, 8, 1, 9, 3];

    // region usage
    // quicksort sorts in place and returns nothing, so we assert on the very array we
    // handed in. An implementation that returned a new array would fail here.
    quicksort(a);
    expect(a).toEqual([1, 2, 3, 5, 8, 9]);

    // partition is the whole algorithm in one step. Here it splits [0..4] around the
    // pivot 3, which is the last element of that range.
    const b = [5, 2, 8, 1, 3];
    const p = partition(b, 0, 4);

    expect(p).toBe(2); // the pivot came to rest at index 2
    expect(b[p]).toBe(3); // and that element is the pivot itself
    expect(b.slice(0, p).every((x) => x <= 3)).toBe(true); // everything on its left is <= 3
    expect(b.slice(p + 1).every((x) => x > 3)).toBe(true); // everything on its right is > 3
    // endregion usage
  });

  it('handles an empty array', () => {
    // An empty array has nothing to sort; the call must simply do nothing.
    const a: number[] = [];
    quicksort(a);
    expect(a).toEqual([]);
  });

  it('handles a single element', () => {
    const a = [42];
    quicksort(a);
    expect(a).toEqual([42]);
  });

  it('handles an already sorted array', () => {
    // A sorted array is the worst case for a last-element pivot: every split is 0 / n-1.
    const a = [1, 2, 3, 4, 5, 6, 7, 8];
    quicksort(a);
    expect(isSorted(a)).toBe(true);
    expect(a).toEqual([1, 2, 3, 4, 5, 6, 7, 8]);
  });

  it('handles a reverse sorted array', () => {
    // Reverse-sorted input is the other worst case.
    const a = [8, 7, 6, 5, 4, 3, 2, 1];
    quicksort(a);
    expect(isSorted(a)).toBe(true);
    expect(a).toEqual([1, 2, 3, 4, 5, 6, 7, 8]);
  });

  it('handles many equal elements', () => {
    // Many equal elements make Lomuto degenerate to n-1 / 0 every time.
    const a = new Array<number>(12).fill(7);
    quicksort(a);
    expect(a).toEqual(new Array<number>(12).fill(7));
  });

  it('handles duplicates', () => {
    // Duplicates must end up adjacent, and no element may be lost.
    const a = [3, 1, 3, 2, 1, 3, 2, 1];
    quicksort(a);
    expect(a).toEqual([1, 1, 1, 2, 2, 3, 3, 3]);
  });

  it('handles a few hundred elements', () => {
    // Big enough that a wrong partition actually shows up.
    const n = 400;
    // A stride coprime with n visits every index exactly once, so this is a scrambled
    // permutation of 0..n without pulling in a random number generator.
    const a: number[] = [];
    for (let i = 0; i < n; i++) {
      a.push((i * 173 + 29) % n);
    }
    // Reference order only, produced by the standard library.
    const expected = [...a].sort((x, y) => x - y);

    quicksort(a);

    expect(a).toEqual(expected);
  });

  it('partition puts the pivot in its final sorted position', () => {
    // The returned index must already hold the value that belongs there in the fully
    // sorted array.
    const a = [9, 4, 7, 1, 8, 2, 6, 3, 5];
    const expected = [...a].sort((x, y) => x - y);

    const p = partition(a, 0, a.length - 1);

    expect(a[p]).toBe(expected[p]);
    expect(a.slice(0, p).every((x) => x <= (a[p] as number))).toBe(true);
    expect(a.slice(p + 1).every((x) => x > (a[p] as number))).toBe(true);
  });

  it('partition on a subrange leaves the rest untouched', () => {
    const a = [100, 5, 2, 8, 1, 3, 200];

    const p = partition(a, 1, 5);

    expect(p).toBeGreaterThanOrEqual(1);
    expect(p).toBeLessThanOrEqual(5);
    expect(a[0]).toBe(100); // outside the range on the left, untouched
    expect(a[6]).toBe(200); // outside the range on the right, untouched
    expect(a.slice(1, p).every((x) => x <= (a[p] as number))).toBe(true);
    expect(a.slice(p + 1, 6).every((x) => x > (a[p] as number))).toBe(true);
  });
});
