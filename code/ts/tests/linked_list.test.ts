import { describe, expect, it } from 'vitest';
import { LinkedList } from '../src/ds/linked_list';

describe('LinkedList', () => {
  it('pushes and pops at the front', () => {
    const list = new LinkedList<number>();

    // region usage
    // Insert at the front three times. The head always points at the most
    // recently inserted node, so the list reads 3 -> 2 -> 1.
    list.pushFront(1);
    list.pushFront(2);
    list.pushFront(3);

    // Pop the head node: v gets 3 and the list is left as 2 -> 1.
    const v = list.popFront(); // 3

    // Reverse in place: 2 -> 1 becomes 1 -> 2.
    list.reverse();
    // endregion usage

    expect(v).toBe(3);
    expect(list.size).toBe(2);
    expect(list.find(1)).toBe(0);
    expect(list.find(2)).toBe(1);
    expect(list.find(99)).toBe(-1); // not found, so -1

    expect(list.popFront()).toBe(1);
    expect(list.popFront()).toBe(2);
    expect(() => list.popFront()).toThrow('pop from empty list');
    expect(list.isEmpty()).toBe(true);
  });

  it('reverses empty and single-element lists', () => {
    // Reversing an empty list or a single-node list should both be safe no-ops.
    const empty = new LinkedList<number>();
    empty.reverse();
    expect(empty.isEmpty()).toBe(true);

    const single = new LinkedList<number>();
    single.pushFront(7);
    single.reverse();
    expect(single.size).toBe(1);
    expect(single.find(7)).toBe(0);
  });

  it('works for any type', () => {
    const names = new LinkedList<string>();
    names.pushFront('a');
    names.pushFront('b');
    names.reverse(); // b -> a reversed into a -> b
    expect(names.popFront()).toBe('a');
    expect(names.size).toBe(1);
  });
});
