/// 单向链表（Singly Linked List）：每个节点存一个值和指向下一个节点的引用。
///
/// 与数组不同，元素在内存里不要求连续，所以插入删除不需要搬动其他元素；
/// 代价是没法用下标 O(1) 随机访问。

// region type
class Node<T> {
  constructor(
    readonly value: T,
    public next: Node<T> | null = null,
  ) {}
}

export class LinkedList<T> {
  private head: Node<T> | null = null;
  private count = 0;
  // endregion type

  // region core
  pushFront(value: T): void {
    this.head = new Node(value, this.head);
    this.count++;
  }

  popFront(): T {
    const node = this.head;
    if (node === null) {
      throw new Error('pop from empty list');
    }
    this.head = node.next;
    this.count--;
    return node.value;
  }

  reverse(): void {
    let prev: Node<T> | null = null;
    let curr = this.head;
    while (curr !== null) {
      const next = curr.next; // 先存住后继，否则改 next 就找不到路了
      curr.next = prev;
      prev = curr;
      curr = next;
    }
    this.head = prev;
  }
  // endregion core

  find(value: T): number {
    let index = 0;
    for (let curr = this.head; curr !== null; curr = curr.next) {
      if (curr.value === value) {
        return index;
      }
      index++;
    }
    return -1;
  }

  isEmpty(): boolean {
    return this.head === null;
  }

  get size(): number {
    return this.count;
  }
}
