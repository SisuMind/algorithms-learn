import { describe, expect, it } from 'vitest';
import { insertionSort, mergeSort, selectionSort } from '../src/algo/sorting';

/** True when the array is in ascending order. */
function isSorted(a: number[]): boolean {
  for (let i = 1; i < a.length; i++) {
    if ((a[i - 1] as number) > (a[i] as number)) {
      return false;
    }
  }
  return true;
}

/**
 * A pair. Sorting plain numbers can never reveal whether a sort is stable, because
 * two equal numbers are indistinguishable once they have been moved — so the
 * stability tests sort these instead and compare only `key`.
 */
interface Item {
  readonly key: number;
  readonly label: string;
}

/*
 * One table of cases, checked against all three sorts. The very same cases are used
 * by the Python, C, C++, Rust and C# suites.
 */
const CASES: ReadonlyArray<readonly [readonly number[], readonly number[]]> = [
  [[], []], // empty input
  [[42], [42]], // single element
  [[1, 2, 3, 4, 5], [1, 2, 3, 4, 5]], // already sorted
  [[5, 4, 3, 2, 1], [1, 2, 3, 4, 5]], // reverse sorted
  [[3, 1, 3, 2, 1, 3, 2, 1], [1, 1, 1, 2, 2, 3, 3, 3]], // duplicates
  [[7, 7, 7, 7], [7, 7, 7, 7]], // all equal
  [[5, 2, 8, 1, 9, 3], [1, 2, 3, 5, 8, 9]], // a small scramble
  [[-3, 0, -1, 4, -2], [-3, -2, -1, 0, 4]], // negative values
];

describe('Sorting', () => {
  it('usage sample', () => {
    // region usage
    // All three sorts modify the array in place and return nothing, so we assert on
    // the very array we handed in.
    const a = [5, 2, 8, 1, 9, 3];
    const b = [5, 2, 8, 1, 9, 3];
    const c = [5, 2, 8, 1, 9, 3];

    insertionSort(a);
    selectionSort(b);
    mergeSort(c);

    // The second argument is a key selector. Sorting pairs by their key is what makes
    // stability visible: the labels of equal keys must stay in input order.
    const items: Item[] = [
      { key: 2, label: 'a' },
      { key: 1, label: 'b' },
      { key: 2, label: 'c' },
      { key: 1, label: 'd' },
    ];
    insertionSort(items, (item) => item.key);
    // endregion usage

    expect(a).toEqual([1, 2, 3, 5, 8, 9]);
    expect(b).toEqual([1, 2, 3, 5, 8, 9]);
    expect(c).toEqual([1, 2, 3, 5, 8, 9]);

    // 'b' was before 'd' in the input and both have key 1, so that order must survive.
    expect(items.map((item) => item.label)).toEqual(['b', 'd', 'a', 'c']);
  });

  it('insertion sort handles every case', () => {
    for (const [input, expected] of CASES) {
      const a = [...input];
      insertionSort(a);
      expect(a).toEqual(expected);
      expect(isSorted(a)).toBe(true);
    }
  });

  it('selection sort handles every case', () => {
    for (const [input, expected] of CASES) {
      const a = [...input];
      selectionSort(a);
      expect(a).toEqual(expected);
      expect(isSorted(a)).toBe(true);
    }
  });

  it('merge sort handles every case', () => {
    for (const [input, expected] of CASES) {
      const a = [...input];
      mergeSort(a);
      expect(a).toEqual(expected);
      expect(isSorted(a)).toBe(true);
    }
  });

  it('insertion sort is stable', () => {
    // Equal keys: 2 appears three times, 1 twice, 0 once. A stable sort leaves the
    // labels of each group in the order they were given in.
    const items: Item[] = [
      { key: 2, label: 'a' },
      { key: 1, label: 'b' },
      { key: 2, label: 'c' },
      { key: 0, label: 'd' },
      { key: 1, label: 'e' },
      { key: 2, label: 'f' },
    ];

    insertionSort(items, (item) => item.key);

    expect(items.map((item) => item.key)).toEqual([0, 1, 1, 2, 2, 2]);
    expect(items.map((item) => item.label)).toEqual(['d', 'b', 'e', 'a', 'c', 'f']);
  });

  it('merge sort is stable', () => {
    const items: Item[] = [
      { key: 2, label: 'a' },
      { key: 1, label: 'b' },
      { key: 2, label: 'c' },
      { key: 0, label: 'd' },
      { key: 1, label: 'e' },
      { key: 2, label: 'f' },
    ];

    mergeSort(items, (item) => item.key);

    expect(items.map((item) => item.key)).toEqual([0, 1, 1, 2, 2, 2]);
    expect(items.map((item) => item.label)).toEqual(['d', 'b', 'e', 'a', 'c', 'f']);
  });

  it('sorts a few hundred elements', () => {
    // Big enough that a wrong loop bound shows up immediately.
    const n = 400;
    // A stride coprime with n visits every index exactly once, so this is a scrambled
    // permutation of 0..n without pulling in a random number generator.
    const source: number[] = [];
    for (let i = 0; i < n; i++) {
      source.push((i * 173 + 29) % n);
    }
    // Reference order only, produced by the standard library.
    const expected = [...source].sort((x, y) => x - y);

    const a = [...source];
    const b = [...source];
    const c = [...source];
    insertionSort(a);
    selectionSort(b);
    mergeSort(c);

    expect(a).toEqual(expected);
    expect(b).toEqual(expected);
    expect(c).toEqual(expected);
  });
});
