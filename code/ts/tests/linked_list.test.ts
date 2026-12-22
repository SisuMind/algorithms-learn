import { describe, expect, it } from 'vitest';
import { LinkedList } from '../src/ds/linked_list';

describe('LinkedList', () => {
  it('pushes and pops at the front', () => {
    const list = new LinkedList<number>();

    // region usage
    list.pushFront(1);
    list.pushFront(2);
    list.pushFront(3); // 头插：3 -> 2 -> 1

    const v = list.popFront(); // 3，剩 2 -> 1

    list.reverse(); // 反转：1 -> 2
    // endregion usage

    expect(v).toBe(3);
    expect(list.size).toBe(2);
    expect(list.find(1)).toBe(0);
    expect(list.find(2)).toBe(1);
    expect(list.find(99)).toBe(-1);

    expect(list.popFront()).toBe(1);
    expect(list.popFront()).toBe(2);
    expect(() => list.popFront()).toThrow('pop from empty list');
    expect(list.isEmpty()).toBe(true);
  });

  it('reverses empty and single-element lists', () => {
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
    names.reverse(); // b -> a 反转成 a -> b
    expect(names.popFront()).toBe('a');
    expect(names.size).toBe(1);
  });
});
