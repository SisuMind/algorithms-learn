import { describe, expect, it } from 'vitest';
import { Queue } from '../src/ds/queue';

describe('Queue', () => {
  it('dequeues in FIFO order', () => {
    const q = new Queue<number>();

    // region usage
    // Enqueue 1, 2, 3 in that order. The front of the queue is the first one in, 1.
    q.enqueue(1);
    q.enqueue(2);
    q.enqueue(3);

    // front only looks and does not mutate, so the front is still 1.
    const front = q.front(); // 1

    // dequeue takes the front off and returns it. The order is exactly the enqueue
    // order: 1, 2, 3.
    let v = q.dequeue(); // 1
    v = q.dequeue(); // 2
    v = q.dequeue(); // 3
    // endregion usage

    expect(front).toBe(1);
    expect(v).toBe(3);
    expect(q.isEmpty()).toBe(true);
    expect(q.size).toBe(0);
  });

  it('throws when dequeueing an empty queue', () => {
    const q = new Queue<number>();
    expect(() => q.dequeue()).toThrow('dequeue from empty queue');
    expect(() => q.front()).toThrow('front on empty queue');
  });

  it('front does not remove', () => {
    const q = new Queue<number>();
    q.enqueue(7);
    expect(q.front()).toBe(7);
    expect(q.size).toBe(1); // the element is still there
    expect(q.dequeue()).toBe(7); // only now is it really taken off
  });

  it('wraps around the end of the array', () => {
    // head must wrap past the end of the array and reuse the slots freed earlier.
    const q = new Queue<number>();

    // The array starts with 8 slots. Enqueueing 5 and dequeueing 5 moves head to index 5
    // while leaving every slot behind it free.
    for (let value = 0; value < 5; value += 1) {
      q.enqueue(value);
    }
    for (let expected = 0; expected < 5; expected += 1) {
      expect(q.dequeue()).toBe(expected);
    }
    expect(q.isEmpty()).toBe(true);

    // The next 5 enqueues write at indices 5, 6, 7 and then wrap to 0, 1. A wrong modulo
    // would walk off the end of the array or overwrite elements that are still live.
    for (let value = 100; value < 105; value += 1) {
      q.enqueue(value);
    }
    expect(q.size).toBe(5);
    for (let expected = 100; expected < 105; expected += 1) {
      expect(q.dequeue()).toBe(expected);
    }
    expect(q.isEmpty()).toBe(true);
  });

  it('grows when the array is full', () => {
    // Filling the queue forces the array to double, and the order must survive the unrolling.
    const q = new Queue<number>();

    // Shift head away from index 0 first, so growth has to unroll a wrapped array rather
    // than the trivial case where everything already starts at index 0.
    q.enqueue(-1);
    q.enqueue(-2);
    expect(q.dequeue()).toBe(-1);
    expect(q.dequeue()).toBe(-2);

    // 100 elements need 8 -> 16 -> 32 -> 64 -> 128, so at least four grows happen.
    for (let value = 0; value < 100; value += 1) {
      q.enqueue(value);
    }
    expect(q.size).toBe(100);

    // First in, first out: the dequeue order has to be 0, 1, ..., 99.
    for (let expected = 0; expected < 100; expected += 1) {
      expect(q.dequeue()).toBe(expected);
    }
    expect(q.isEmpty()).toBe(true);
  });

  it('works for any type', () => {
    const q = new Queue<string>();
    q.enqueue('a');
    q.enqueue('b');
    expect(q.front()).toBe('a');
    expect(q.dequeue()).toBe('a');
    expect(q.size).toBe(1);
  });
});
