import { describe, expect, it } from 'vitest';
import { LinkedList } from '../src/ds/linked_list';

describe('LinkedList', () => {
  it('pushes and pops at the front', () => {
    const list = new LinkedList<number>();

    // region usage
    // 头插三次。头指针始终指向最新插入的节点，所以链表是 3 -> 2 -> 1。
    list.pushFront(1);
    list.pushFront(2);
    list.pushFront(3);

    // 弹出头节点：v 得到 3，链表剩下 2 -> 1。
    const v = list.popFront(); // 3

    // 原地反转：2 -> 1 变成 1 -> 2。
    list.reverse();
    // endregion usage

    expect(v).toBe(3);
    expect(list.size).toBe(2);
    expect(list.find(1)).toBe(0);
    expect(list.find(2)).toBe(1);
    expect(list.find(99)).toBe(-1); // 找不到返回 -1

    expect(list.popFront()).toBe(1);
    expect(list.popFront()).toBe(2);
    expect(() => list.popFront()).toThrow('pop from empty list');
    expect(list.isEmpty()).toBe(true);
  });

  it('reverses empty and single-element lists', () => {
    // 空表和单节点表的反转都应该是安全的空操作。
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
