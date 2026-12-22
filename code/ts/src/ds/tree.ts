/**
 * Binary search tree (BST): a tree where every node keeps a value and two children.
 *
 * The rule that makes it a *search* tree is the invariant: for every node,
 * everything in its left subtree is smaller than that node's value, and everything
 * in its right subtree is larger. Because of that rule a lookup never has to scan
 * the whole tree — it compares once, throws away half of what is left, and repeats.
 *
 * Unlike a heap, which hides its shape inside a plain array, a tree is built out of
 * real node objects joined by references. `null` is what a missing child looks
 * like in JavaScript; there is no separate "empty node" object.
 *
 * Deliberately missing: deletion. It is by far the hardest operation (the node to
 * remove may have two children) and is left as an exercise.
 */

// region type
/**
 * One node of the tree: a value plus references to its left and right child.
 *
 * A child reference is null when that side is empty, which is how the tree says
 * "there is nothing below here" — the same job null does for the tail of a linked
 * list.
 */
export class Node {
  // Both children start out empty, because a brand new node is a leaf. Declaring
  // the fields with an initialiser instead of leaving them out matters: a node
  // whose children were never set would hold `undefined`, and `undefined !== null`
  // makes every "is there a child here?" test below silently wrong.
  left: Node | null = null;
  right: Node | null = null;

  // `readonly value` is a parameter property: it declares the field, takes the
  // argument and assigns it in one step. readonly stops a later insert from
  // rewriting a value that other nodes were already sorted against, which would
  // break the invariant without any visible error.
  constructor(readonly value: number) {}
}

/**
 * Binary search tree of numbers. It holds only the root pointer plus a node count.
 */
export class Tree {
  // An empty tree has no root at all. There is no null pointer in JavaScript, so
  // null plays that role.
  private root: Node | null = null;
  // The size is cached instead of being recomputed by walking the tree, so `size`
  // is O(1). The price is that insert has to remember to update it.
  private count = 0;
  // endregion type

  // region core
  /**
   * Insert a value. O(h), where h is the height of the tree.
   *
   * Inserting a value that is already present is a no-op: the tree keeps one node
   * per distinct value, so `size` does not change. That is what makes "insert
   * everything, then inOrder" a way to sort and de-duplicate.
   */
  insert(value: number): void {
    if (this.root === null) {
      // The tree was empty, so the new node becomes the root. This is the only
      // case that touches the root pointer; every other insert is handled inside
      // the subtree by insertInto.
      this.root = new Node(value);
      this.count = 1;
      return;
    }
    if (this.insertInto(this.root, value)) {
      this.count += 1;
    }
  }

  /**
   * Insert into the subtree rooted at `node` (never null). Returns true when a node
   * was actually added.
   *
   * Recursion fits a tree perfectly: the part below a node is itself a tree, so
   * "insert into this subtree" is the very same problem one level down. The
   * invariant tells us which side to descend into, so we only ever recurse into
   * ONE child and never both — that is why insert is O(h) and not O(n).
   */
  private insertInto(node: Node, value: number): boolean {
    if (value < node.value) {
      if (node.left === null) {
        // The invariant says smaller values live on the left, and the left slot
        // is free, so this is exactly where the value belongs.
        node.left = new Node(value);
        return true;
      }
      return this.insertInto(node.left, value);
    }
    if (value > node.value) {
      if (node.right === null) {
        node.right = new Node(value);
        return true;
      }
      return this.insertInto(node.right, value);
    }
    // value === node.value: the value is already in the tree. Doing nothing here
    // is what keeps duplicates out, and returning false stops insert from bumping
    // the count.
    return false;
  }

  /**
   * Whether `value` is in the tree. O(h).
   *
   * At every node the invariant lets us throw away a whole subtree: smaller means
   * left, larger means right. A lookup therefore walks a single path from the root
   * downwards, which is at most h + 1 nodes.
   */
  find(value: number): boolean {
    return this.findIn(this.root, value);
  }

  private findIn(node: Node | null, value: number): boolean {
    if (node === null) {
      // Walked off the end of a branch: the value is not in the tree.
      return false;
    }
    if (value === node.value) {
      return true;
    }
    // Only one of the two recursive calls is ever made, so the search follows a
    // single root-to-leaf path instead of visiting every node.
    if (value < node.value) {
      return this.findIn(node.left, value);
    }
    return this.findIn(node.right, value);
  }

  /**
   * The smallest value. O(h). Throws an Error when the tree is empty.
   *
   * The smallest value is the leftmost node: the invariant says everything smaller
   * than a node sits on its left, so we keep going left until there is no left
   * child. The right side never has to be looked at.
   */
  min(): number {
    if (this.root === null) {
      throw new Error('min from empty tree');
    }
    let node = this.root;
    while (node.left !== null) {
      node = node.left;
    }
    return node.value;
  }

  /**
   * The largest value. O(h). Throws an Error when the tree is empty.
   *
   * Mirror image of min: keep going right until there is no right child.
   */
  max(): number {
    if (this.root === null) {
      throw new Error('max from empty tree');
    }
    let node = this.root;
    while (node.right !== null) {
      node = node.right;
    }
    return node.value;
  }

  /**
   * All values in ascending order. O(n).
   *
   * The visiting order is "left subtree, this node, right subtree". By the
   * invariant every value on the left is smaller than this node and every value on
   * the right is larger, and the two recursive calls have already sorted their own
   * subtrees — so the three pieces concatenate into one ascending run. Every node
   * is visited exactly once, hence O(n).
   */
  inOrder(): number[] {
    const out: number[] = [];
    this.walk(this.root, out);
    return out;
  }

  private walk(node: Node | null, out: number[]): void {
    if (node === null) {
      // An empty subtree contributes nothing; this is what stops the recursion.
      return;
    }
    this.walk(node.left, out); // 1. everything smaller, already sorted
    out.push(node.value); // 2. this node, larger than all of the above
    this.walk(node.right, out); // 3. everything larger, already sorted
  }

  /**
   * Height: the number of edges on the longest root-to-leaf path. O(n).
   *
   * An empty tree has height -1 and a single node has height 0. Returning -1 for
   * empty is what makes the recursion below come out right: a leaf's height is
   * max(-1, -1) + 1 = 0.
   */
  height(): number {
    return this.heightOf(this.root);
  }

  private heightOf(node: Node | null): number {
    if (node === null) {
      return -1;
    }
    // The longest path through this node is the longer of the two paths below it,
    // plus the single edge joining this node to its child.
    return Math.max(this.heightOf(node.left), this.heightOf(node.right)) + 1;
  }
  // endregion core

  /** Whether the tree holds no nodes at all. O(1). */
  isEmpty(): boolean {
    return this.root === null;
  }

  /** How many nodes the tree holds. O(1), because the count is cached. */
  get size(): number {
    return this.count;
  }
}
