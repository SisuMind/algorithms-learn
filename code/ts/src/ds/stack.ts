/// 栈（Stack）：后进先出（LIFO）的线性数据结构。

// region type
export class Stack<T> {
  private readonly items: T[] = [];
  // endregion type

  // region core
  push(value: T): void {
    this.items.push(value);
  }

  pop(): T {
    if (this.items.length === 0) {
      throw new Error('pop from empty stack');
    }
    return this.items.pop() as T;
  }

  peek(): T {
    if (this.items.length === 0) {
      throw new Error('peek from empty stack');
    }
    // 上面已判空，这里的索引一定存在；as T 与 pop() 里的写法保持一致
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
