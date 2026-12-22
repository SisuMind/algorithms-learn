/**
 * Singly Linked List: every node stores a value plus a reference to the next
 * node.
 *
 * How it differs from an array:
 * - Array elements sit next to each other in memory, so the address can be
 *   computed in one step as "base address + index * element size", giving O(1)
 *   random access. The price is that inserting or deleting in the middle has to
 *   shift every element after it.
 * - List nodes are scattered across the heap, so the only way forward is to
 *   start at head and follow next one node at a time, making indexed access
 *   O(n). In exchange, insertion and deletion only touch pointers and never
 *   move elements.
 */

// region type
class Node<T> {
  /**
   * Modifiers on the parameters (readonly / public) are TypeScript's
   * "parameter property" syntax: it declares the field, takes the argument and
   * assigns it, all in one step.
   */
  constructor(
    readonly value: T,
    public next: Node<T> | null = null,
  ) {}
}

export class LinkedList<T> {
  private head: Node<T> | null = null;
  // Keep the length separately so size is O(1). The price is that every insert
  // and delete has to keep it in sync.
  private count = 0;
  // endregion type

  // region core
  /**
   * Insert at the front: point the new node at the old head, then move the head
   * pointer onto it. O(1).
   *
   * Only one pointer changes and no other node is touched, so the cost does not
   * depend on how long the list is.
   */
  pushFront(value: T): void {
    this.head = new Node(value, this.head);
    this.count++;
  }

  /**
   * Delete from the front: remove and return the value of the head node. O(1).
   * Throws an Error on an empty list.
   */
  popFront(): T {
    const node = this.head;
    if (node === null) {
      throw new Error('pop from empty list');
    }
    this.head = node.next; // head moves forward; the old node leaves the list
    this.count--;
    // Nothing references the remaining node any more, so the garbage collector
    // reclaims it automatically; there is no need to free it by hand.
    return node.value;
  }

  /**
   * Reverse in place: rewrite the next pointers in a single pass. O(n) time,
   * O(1) extra space.
   */
  reverse(): void {
    let prev: Node<T> | null = null;
    let curr = this.head;
    while (curr !== null) {
      // The crucial step: before overwriting curr.next we must save the original
      // successor, otherwise the moment the pointer changes the rest of the list
      // becomes unreachable and can never be found again.
      const next = curr.next;
      curr.next = prev; // the pointer turns around
      prev = curr;
      curr = next;
    }
    // When the loop ends curr is null and prev rests on what used to be the tail
    // — which is the head of the new list.
    this.head = prev;
  }
  // endregion core

  /**
   * Return the index of the first node equal to value, or -1 if there is none.
   * O(n).
   *
   * A linked list has no indexed access, so reaching the k-th element means
   * walking k steps from the head.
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
