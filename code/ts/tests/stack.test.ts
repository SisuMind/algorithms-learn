import { describe, expect, it } from 'vitest';
import { Stack } from '../src/ds/stack';

describe('Stack', () => {
  it('pops in LIFO order', () => {
    const s = new Stack<number>();

    // region usage
    // Push 1, 2, 3 in that order. The top is the last one pushed, 3.
    s.push(1);
    s.push(2);
    s.push(3);

    // peek only looks and does not mutate, so the top is still 3.
    const top = s.peek(); // 3

    // pop takes the top off and returns it. The order is exactly the reverse of
    // the pushes: 3, 2, 1.
    let v = s.pop(); // 3
    v = s.pop(); // 2
    v = s.pop(); // 1
    // endregion usage

    expect(top).toBe(3);
    expect(v).toBe(1);
    expect(s.isEmpty()).toBe(true);
    expect(s.size).toBe(0);
  });

  it('throws when popping an empty stack', () => {
    const s = new Stack<number>();
    expect(() => s.pop()).toThrow('pop from empty stack');
    expect(() => s.peek()).toThrow('peek from empty stack');
  });

  it('peek does not remove', () => {
    const s = new Stack<number>();
    s.push(7);
    expect(s.peek()).toBe(7);
    expect(s.size).toBe(1); // the element is still there
    expect(s.pop()).toBe(7); // only now is it really taken off
  });

  it('works for any type', () => {
    const s = new Stack<string>();
    s.push('a');
    s.push('b');
    expect(s.pop()).toBe('b');
    expect(s.size).toBe(1);
  });
});
