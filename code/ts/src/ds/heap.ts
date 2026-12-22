/**
 * Heap: a binary min-heap of numbers stored in one flat array.
 *
 * A heap keeps the smallest element permanently reachable at index 0, so "give me
 * the minimum" is one array read. The price is that the array is NOT sorted: it only
 * obeys the *heap property*, "every parent is <= both of its children". That weaker
 * promise is exactly what makes push and pop cheap (O(log n) each) instead of the
 * O(n) it would cost to keep a fully sorted array.
 *
 * There is no tree in memory at all. The tree shape is IMPLICIT in the indices:
 *
 *   parent(i) = Math.floor((i - 1) / 2)
 *   left(i)   = 2 * i + 1
 *   right(i)  = 2 * i + 2
 *
 * so data[0] is the root, and therefore always the minimum.
 */

// region type
export class Heap {
  private readonly data: number[] = [];
  // endregion type

  // region core
  /**
   * Sift up: move the element at index i towards the root until its parent is <= it.
   *
   * The loop stops at i === 0 because index 0 has no parent. Without that guard the
   * parent index would be (0 - 1) / 2 = -0.5, and data[-0.5] is undefined — the
   * comparison below would silently be false and the loop would keep going.
   */
  private siftUp(i: number): void {
    while (i > 0) {
      // Math.floor matters: 1 / 2 in JavaScript is 0.5, not 0. Skipping it would
      // produce a fractional index and read undefined out of the array.
      const parent = Math.floor((i - 1) / 2);
      // ">= " rather than ">": an equal child is not a violation, and swapping
      // equal elements would be pointless work.
      // `as number` after the explicit index check: with noUncheckedIndexedAccess
      // the type of data[i] is number | undefined, and we know it exists.
      if ((this.data[i] as number) >= (this.data[parent] as number)) {
        return;
      }
      const tmp = this.data[i] as number;
      this.data[i] = this.data[parent] as number;
      this.data[parent] = tmp;
      // Keep walking from the parent: the value may still be smaller than the grandparent.
      i = parent;
    }
  }

  /**
   * Sift down: move the element at index i towards the leaves until it is <= both children.
   *
   * The child we swap with must be the SMALLER of the two. Swapping with the larger one
   * would leave a value at index i that is bigger than the smaller child still sitting
   * below it, which breaks the heap property outright — and the bug only shows up later,
   * as a wrong pop order.
   */
  private siftDown(i: number): void {
    const n = this.data.length;
    for (;;) {
      const left = 2 * i + 1;
      // No left child means no children at all: the array is filled level by level,
      // so a missing left child implies a missing right child.
      if (left >= n) {
        return;
      }
      const right = left + 1;
      let smallest = left;
      // The right child only exists when right < n; reading it otherwise yields
      // undefined, and `undefined < x` is false, which would hide a real bug.
      if (right < n && (this.data[right] as number) < (this.data[left] as number)) {
        smallest = right;
      }
      // Already <= the smaller child, so <= both children: done.
      if ((this.data[smallest] as number) >= (this.data[i] as number)) {
        return;
      }
      const tmp = this.data[i] as number;
      this.data[i] = this.data[smallest] as number;
      this.data[smallest] = tmp;
      i = smallest;
    }
  }

  /**
   * Push: insert a value, then sift it up. O(log n).
   *
   * The new value goes to the very end of the array, which is the next free leaf of
   * the implicit tree. Appending keeps the shape of the tree perfect, but the value
   * may now be smaller than its parent, so it has to be sifted up.
   */
  push(value: number): void {
    this.data.push(value);
    // Sift up from the element we just appended; computing the index from length
    // rather than hard-coding 0 is what makes push work on a non-empty heap too.
    this.siftUp(this.data.length - 1);
  }

  /**
   * Pop: remove and return the minimum. O(log n). Throws an Error when empty.
   *
   * The minimum is index 0, so removing it leaves a hole at the root. We fill that hole
   * with the LAST element: it is the bottom-right leaf, and moving it to the root keeps
   * the tree perfectly shaped. It is almost certainly too big to be a root though, so
   * it has to be sifted back down.
   */
  pop(): number {
    if (this.data.length === 0) {
      throw new Error('pop from empty heap');
    }
    const smallest = this.data[0] as number;
    // The emptiness check above guarantees pop() yields a value here.
    const last = this.data.pop() as number;
    // Careful: with a one-element heap the array is already empty here, so writing
    // index 0 would grow the array again. The guard is not optional.
    if (this.data.length > 0) {
      this.data[0] = last;
      this.siftDown(0);
    }
    return smallest;
  }

  /**
   * Peek: read the minimum without removing it. O(1). Throws an Error when empty.
   *
   * Difference from pop: peek only looks and does not mutate, so the size of the heap
   * is unchanged. This is the whole point of a heap — the minimum is always one array
   * read away.
   */
  peek(): number {
    if (this.data.length === 0) {
      throw new Error('peek from empty heap');
    }
    // Already checked for emptiness above, so this index definitely exists.
    return this.data[0] as number;
  }
  // endregion core

  isEmpty(): boolean {
    return this.data.length === 0;
  }

  get size(): number {
    return this.data.length;
  }
}
