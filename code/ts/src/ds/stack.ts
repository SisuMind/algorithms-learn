/**
 * Stack: a linear data structure with Last In First Out (LIFO) ordering.
 *
 * "Last in, first out" means the element put in last is the first one taken out.
 * Picture a stack of plates — you can only put a new plate on top, and you can
 * only take one off the top.
 *
 * The backing store here is a plain array, with the top of the stack at the end
 * of the array.
 */

// region type
export class Stack<T> {
  private readonly items: T[] = [];
  // endregion type

  // region core
  /**
   * Push: put an element on top of the stack. Amortized O(1).
   *
   * Array push is O(1) almost every time; only when the array is full and has to
   * grow does it copy every element over, and that one call costs O(n). Growth
   * doubles the capacity, though, so n consecutive pushes cost O(n) in total,
   * which averages back to O(1) per push — that is what "amortized" means.
   */
  push(value: T): void {
    this.items.push(value);
  }

  /**
   * Pop: remove and return the top element. O(1). Throws an Error when empty.
   *
   * The empty check has to come first. Calling pop() on an empty array returns
   * undefined instead of throwing, and that kind of bug is very hard to track
   * down — so we raise an exception with a clear message ourselves.
   */
  pop(): T {
    if (this.items.length === 0) {
      throw new Error('pop from empty stack');
    }
    // The emptiness check above guarantees pop() yields a value here.
    // `as T` tells the type checker "trust me", since its type is T | undefined.
    return this.items.pop() as T;
  }

  /**
   * Look at the top without popping it. O(1). Throws an Error when empty.
   *
   * Difference from pop: peek only looks and does not mutate, so the length of
   * the stack is unchanged.
   */
  peek(): T {
    if (this.items.length === 0) {
      throw new Error('peek from empty stack');
    }
    // Already checked for emptiness above, so this index definitely exists;
    // the `as T` mirrors the one in pop().
    return this.items[this.items.length - 1] as T;
  }
  // endregion core

  isEmpty(): boolean {
    return this.items.length === 0;
  }

  get size(): number {
    return this.items.length;
  }
}
