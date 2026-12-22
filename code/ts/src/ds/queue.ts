/**
 * Queue: a linear data structure with First In First Out (FIFO) ordering.
 *
 * "First in, first out" means the element put in first is the first one taken out.
 * Picture the queue at a shop counter — newcomers join at the back, and the person
 * at the front is served and leaves first.
 *
 * The backing store is a ring buffer: a fixed-length array plus the index of the
 * front element and a count of live slots. Nothing is ever shifted, so enqueue and
 * dequeue are both O(1).
 */

/** The capacity the array starts with. Not 1, because growing is expensive and a queue
 *  that grows on every other enqueue would defeat the point of an amortised O(1). */
const INITIAL_CAPACITY = 8;

// region type
export class Queue<T> {
  /** Length of this array is the capacity; only `count` slots starting at `head` are live.
   *  The slots are `T | undefined` because a ring buffer allocates its whole capacity up
   *  front, and an unused slot must not pretend to hold a T. */
  private buffer: (T | undefined)[];

  /** Index of the front element, i.e. what dequeue returns next. */
  private head: number;

  /** How many slots are currently in use. */
  private count: number;

  constructor() {
    // A fixed-length array filled with undefined. Its length is the capacity, not the
    // number of elements — a mistake here silently turns the ring into a plain array.
    this.buffer = new Array<T | undefined>(INITIAL_CAPACITY).fill(undefined);
    this.head = 0;
    this.count = 0;
  }
  // endregion type

  // region core
  /**
   * Enqueue: add a value at the back of the queue. Amortized O(1).
   *
   * Most calls write a single slot. Only when the array is full does it allocate a
   * bigger one and copy every live element across, and that one call is O(n). Growth
   * doubles the capacity, though, so n consecutive enqueues copy about 2n elements in
   * total, which averages back to O(1) per enqueue — that is what "amortized" means.
   */
  enqueue(value: T): void {
    // Grow only when every slot is taken. The test is against the capacity, not against
    // "head is at the end": a ring buffer is full when all slots are in use, wherever
    // head happens to be pointing.
    if (this.count === this.buffer.length) {
      this.grow();
    }
    // The back index is where the next element goes. The modulo is what makes this a
    // ring: once it runs past the end of the array it wraps to the start, reusing the
    // slots that earlier dequeues freed.
    const back = (this.head + this.count) % this.buffer.length;
    this.buffer[back] = value;
    // Bump the counter last, so nothing ever sees a count that includes an unwritten slot.
    this.count += 1;
  }

  /**
   * Dequeue: remove and return the front element. O(1). Throws an Error when empty.
   *
   * The empty check has to come first, otherwise we would hand back a slot holding
   * stale data from an earlier round of the ring. Raising our own exception with a
   * clear message beats letting an `undefined` escape into the caller.
   */
  dequeue(): T {
    if (this.count === 0) {
      throw new Error('dequeue from empty queue');
    }
    // The emptiness check above guarantees this slot exists and is live; `as T` tells
    // the type checker to trust us, since indexing yields `T | undefined`.
    const value = this.buffer[this.head] as T;
    // Drop the reference so a large element is not kept alive by a slot nobody reads.
    this.buffer[this.head] = undefined;
    // This is the whole trick: instead of shifting every remaining element down by one
    // (O(n)), we only move the head index forward, and the modulo wraps it back to 0
    // when it falls off the end of the array.
    this.head = (this.head + 1) % this.buffer.length;
    this.count -= 1;
    return value;
  }

  /**
   * Look at the front element without removing it. O(1). Throws an Error when empty.
   *
   * Difference from dequeue: front only reads, so head does not move and the length of
   * the queue is unchanged.
   */
  front(): T {
    if (this.count === 0) {
      throw new Error('front on empty queue');
    }
    // Already checked for emptiness above, so this slot definitely holds a live value;
    // the `as T` mirrors the one in dequeue().
    return this.buffer[this.head] as T;
  }

  /**
   * Replace the array with one twice as big. O(n), but it happens rarely.
   *
   * Growing a ring buffer is not the same as growing a plain dynamic array. A plain
   * dynamic array always starts at index 0 and can be copied straight across. A ring
   * buffer may be split into two runs — one from `head` to the end, one from 0 to
   * `head - 1` — and copying that layout as-is would leave the front of the queue in the
   * middle of the new array. So we walk the elements in logical order (front to back)
   * and write them from index 0, which "unrolls" the ring; head becomes 0 again.
   */
  private grow(): void {
    // Never zero: the constructor allocates INITIAL_CAPACITY slots and only grow changes
    // the capacity, so the modulo below can never divide by zero.
    const oldCapacity = this.buffer.length;
    const bigger = new Array<T | undefined>(oldCapacity * 2).fill(undefined);
    for (let i = 0; i < this.count; i += 1) {
      // i is the position in the NEW array, so it is also the logical distance from the
      // front; (head + i) % oldCapacity maps that back onto the old layout.
      bigger[i] = this.buffer[(this.head + i) % oldCapacity];
    }
    this.buffer = bigger;
    this.head = 0;
  }
  // endregion core

  isEmpty(): boolean {
    // Compared with 0 rather than with the capacity: a ring buffer may have plenty of
    // free slots and still be empty.
    return this.count === 0;
  }

  get size(): number {
    return this.count;
  }
}
