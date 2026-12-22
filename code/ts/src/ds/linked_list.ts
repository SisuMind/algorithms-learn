/**
 * 单向链表（Singly Linked List）：每个节点存一个值和指向下一个节点的引用。
 *
 * 和数组的区别：
 * - 数组的元素在内存里紧挨着，所以能用「首地址 + 下标 × 元素大小」一步算出地址，
 *   也就是 O(1) 随机访问。代价是中间插入/删除要搬动后面的所有元素。
 * - 链表的节点散落在堆上各处，只能从 head 出发顺着 next 一个一个走，
 *   所以按下标访问是 O(n)。换来的是插入/删除只改指针，不用搬元素。
 */

// region type
class Node<T> {
  /**
   * 参数前加修饰符（readonly / public）是 TypeScript 的「参数属性」语法：
   * 声明字段、接收参数、赋值三件事一步做完。
   */
  constructor(
    readonly value: T,
    public next: Node<T> | null = null,
  ) {}
}

export class LinkedList<T> {
  private head: Node<T> | null = null;
  // 单独存长度，让 size 是 O(1)。代价是每次增删都要同步更新它。
  private count = 0;
  // endregion type

  // region core
  /**
   * 头插：让新节点指向原来的头，再把头指针移过去。O(1)。
   *
   * 只改一个指针，不碰其他节点，所以和链表有多长无关。
   */
  pushFront(value: T): void {
    this.head = new Node(value, this.head);
    this.count++;
  }

  /**
   * 头删：弹出并返回头节点的值。O(1)。空链表抛 Error。
   */
  popFront(): T {
    const node = this.head;
    if (node === null) {
      throw new Error('pop from empty list');
    }
    this.head = node.next; // 头指针后移，原节点脱离链表
    this.count--;
    // 剩下的节点没人引用了，垃圾回收器会自动回收，不需要手动释放。
    return node.value;
  }

  /**
   * 原地反转：一趟遍历改写 next 指针。O(n) 时间、O(1) 额外空间。
   */
  reverse(): void {
    let prev: Node<T> | null = null;
    let curr = this.head;
    while (curr !== null) {
      // 关键一步：改 curr.next 之前必须先把原来的后继存下来，
      // 否则指针一改，后面的节点就再也找不到了。
      const next = curr.next;
      curr.next = prev; // 指针掉头
      prev = curr;
      curr = next;
    }
    // 循环结束时 curr 是 null，prev 停在原来的尾巴上——它就是新链表的头。
    this.head = prev;
  }
  // endregion core

  /**
   * 返回第一个等于 value 的节点的下标，找不到返回 -1。O(n)。
   *
   * 链表没有下标访问，要找第 k 个元素只能从头走 k 步。
   */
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
