/**
 * 栈（Stack）：后进先出（LIFO，Last In First Out）的线性数据结构。
 *
 * 「后进先出」的意思是：最后放进去的元素，最先被拿出来。
 * 想象一摞盘子——只能把新盘子放在最上面，也只能从最上面拿走。
 *
 * 这里用普通数组做底层存储，栈顶对应数组末尾。
 */

// region type
export class Stack<T> {
  private readonly items: T[] = [];
  // endregion type

  // region core
  /**
   * 入栈：把元素放到栈顶。均摊 O(1)。
   *
   * 数组的 push 绝大多数时候是 O(1)，只有装满需要扩容时才要把元素整体拷一遍，
   * 那一次是 O(n)。但扩容是翻倍进行的，所以连续 n 次 push 的总代价是 O(n)，
   * 平摊到每次仍是 O(1)——这就是「均摊」。
   */
  push(value: T): void {
    this.items.push(value);
  }

  /**
   * 出栈：弹出并返回栈顶元素。O(1)。栈空时抛 Error。
   *
   * 必须先判空。空数组调用 pop() 会返回 undefined 而不是抛错，
   * 那样的 bug 很难查——所以这里主动抛一个信息清楚的异常。
   */
  pop(): T {
    if (this.items.length === 0) {
      throw new Error('pop from empty stack');
    }
    // 上面已经判空，这里 pop() 一定拿得到值。
    // as T 是告诉类型检查器「相信我」，因为它的类型是 T | undefined。
    return this.items.pop() as T;
  }

  /**
   * 查看栈顶但不出栈。O(1)。栈空时抛 Error。
   *
   * 和 pop 的区别：peek 只看不动，栈的长度不变。
   */
  peek(): T {
    if (this.items.length === 0) {
      throw new Error('peek from empty stack');
    }
    // 上面已判空，这个下标一定存在；as T 与 pop() 里的写法保持一致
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
