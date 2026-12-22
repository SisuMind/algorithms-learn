import { describe, expect, it } from 'vitest';
import { Heap } from '../src/ds/heap';

describe('Heap', () => {
  it('pops in ascending order', () => {
    const h = new Heap();

    // region usage
    // Push in a deliberately scrambled order. A heap does not sort on insert; it
    // only guarantees that the minimum sits at index 0.
    h.push(5);
    h.push(3);
    h.push(8);
    h.push(1);

    // peek only looks and does not mutate, so the minimum is still 1.
    const top = h.peek(); // 1

    // pop always returns the smallest element left: 1, then 3.
    let v = h.pop(); // 1
    v = h.pop(); // 3
    // endregion usage

    expect(top).toBe(1);
    expect(v).toBe(3);

    // Draining the rest proves the heap property really holds everywhere.
    expect(h.pop()).toBe(5);
    expect(h.pop()).toBe(8);
    expect(h.isEmpty()).toBe(true);
    expect(h.size).toBe(0);
  });

  it('drains completely in ascending order', () => {
    // The strongest check: push a scrambled list, drain it, compare with a sorted copy.
    const h = new Heap();
    const values = [42, 7, 19, 0, -3, 19, 100, 7, -50, 13];
    for (const value of values) {
      h.push(value);
    }
    expect(h.size).toBe(values.length);

    const drained: number[] = [];
    while (!h.isEmpty()) {
      drained.push(h.pop());
    }
    // Duplicates must survive as duplicates.
    expect(drained).toEqual([...values].sort((a, b) => a - b));
  });

  it('handles duplicates and negatives', () => {
    // Equal values and negative values must not confuse the comparisons.
    const h = new Heap();
    for (const value of [-1, -1, 0, 0, 0, -7]) {
      h.push(value);
    }
    expect(h.size).toBe(6);
    expect(h.peek()).toBe(-7);
    expect([h.pop(), h.pop(), h.pop(), h.pop(), h.pop(), h.pop()]).toEqual([
      -7, -1, -1, 0, 0, 0,
    ]);
  });

  it('throws when popping an empty heap', () => {
    const h = new Heap();
    expect(() => h.pop()).toThrow('pop from empty heap');
    expect(() => h.peek()).toThrow('peek from empty heap');
  });

  it('peek does not remove', () => {
    const h = new Heap();
    h.push(7);
    h.push(9);
    expect(h.peek()).toBe(7);
    expect(h.size).toBe(2); // both elements are still there
    expect(h.pop()).toBe(7); // only now is the minimum really taken
    expect(h.pop()).toBe(9);
  });
});
