import { describe, expect, it } from 'vitest';
import { Tree } from '../src/ds/tree';

// The defining property of a binary search tree: an in-order walk returns the
// values in ascending order, no matter in which order they were inserted.
describe('Tree', () => {
  it('walks in ascending order', () => {
    const t = new Tree();

    // region usage
    // Insert in a deliberately scrambled order. The tree rearranges them into its
    // own shape; the sorted order only shows up when we walk it.
    t.insert(5);
    t.insert(2);
    t.insert(8);
    t.insert(1);
    t.insert(9);

    // inOrder walks "left, self, right", which the invariant turns into ascending
    // order: [1, 2, 5, 8, 9].
    const values = t.inOrder(); // [1, 2, 5, 8, 9]

    // find uses the invariant to discard half the tree at every step.
    const present = t.find(8); // true
    const absent = t.find(7); // false

    // min / max walk straight down one side, so they cost O(h).
    const lo = t.min(); // 1
    const hi = t.max(); // 9
    // endregion usage

    expect(values).toEqual([1, 2, 5, 8, 9]);
    expect(present).toBe(true);
    expect(absent).toBe(false);
    expect(lo).toBe(1);
    expect(hi).toBe(9);
    // 5 -> 2 -> 1 and 5 -> 8 -> 9 are both 2 edges long.
    expect(t.height()).toBe(2);
    expect(t.size).toBe(5);
    expect(t.isEmpty()).toBe(false);
  });

  it('treats a duplicate insert as a no-op', () => {
    // Inserting a value that is already present must not change the tree.
    const t = new Tree();
    t.insert(3);
    t.insert(3);
    t.insert(3);
    expect(t.size).toBe(1);
    expect(t.inOrder()).toEqual([3]);
    expect(t.height()).toBe(0);
  });

  it('reports an empty tree honestly', () => {
    const t = new Tree();
    expect(t.isEmpty()).toBe(true);
    expect(t.size).toBe(0);
    expect(t.inOrder()).toEqual([]);
    // An empty tree has height -1, not 0: a single node has height 0.
    expect(t.height()).toBe(-1);
    expect(t.find(1)).toBe(false);
    // There is no smallest or largest value in an empty tree, so both refuse
    // rather than returning a made-up number.
    expect(() => t.min()).toThrow('min from empty tree');
    expect(() => t.max()).toThrow('max from empty tree');
  });

  it('degenerates into a linked list on sorted input', () => {
    // The caveat that motivates balanced trees.
    const n = 10;
    const t = new Tree();
    // Already-sorted input makes every new value the largest so far, so each one
    // hangs off the right child of the previous: one long chain, no branching.
    for (let i = 1; i <= n; i++) {
      t.insert(i);
    }

    // Height is n - 1 edges, so insert / find have to walk the whole chain and
    // the O(h) promises quietly become O(n).
    expect(t.height()).toBe(n - 1);
    expect(t.size).toBe(n);
    expect(t.inOrder()).toEqual([1, 2, 3, 4, 5, 6, 7, 8, 9, 10]);
    expect(t.min()).toBe(1);
    expect(t.max()).toBe(n);
  });

  it('gives the same contents a different height per insertion order', () => {
    // Same seven values, two insertion orders, two very different heights.
    const chained = new Tree();
    const balanced = new Tree();
    for (let i = 1; i <= 7; i++) {
      chained.insert(i);
    }
    for (const v of [4, 2, 6, 1, 3, 5, 7]) {
      balanced.insert(v);
    }

    expect(chained.height()).toBe(6);
    expect(balanced.height()).toBe(2);
    // The contents are identical even though the shapes are not.
    expect(chained.inOrder()).toEqual(balanced.inOrder());
  });
});
