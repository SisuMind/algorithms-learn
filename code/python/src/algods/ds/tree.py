"""Binary search tree (BST): a tree where every node keeps a value and two children.

The rule that makes it a *search* tree is the invariant: for every node, everything
in its left subtree is smaller than that node's value, and everything in its right
subtree is larger. Because of that rule a lookup never has to scan the whole tree:
compare once, throw away half of what is left, repeat.

Unlike a heap, which hides its shape inside a plain array, a tree is built out of
real node objects joined by references.

Deliberately missing: deletion. It is by far the hardest operation (the node to
remove may have two children) and is left as an exercise.
"""

from __future__ import annotations


# region type
class Node:
    """One node of the tree: a value plus references to its left and right child.

    A child reference is None when that side is empty, which is how the tree says
    "there is nothing below here" -- the same job None does for the tail of a
    linked list.
    """

    # __slots__ tells Python "this class has exactly these three attributes", so an
    # instance no longer needs a dict to hold attribute names, which saves tens of
    # bytes per node. A tree holds one node per value, so the saving adds up.
    __slots__ = ("value", "left", "right")

    def __init__(self, value: int) -> None:
        self.value = value
        # A brand new node is a leaf, so both children start out empty. Forgetting
        # this would leave the references holding whatever memory happened to be
        # there before, which is a very hard bug to find.
        self.left: Node | None = None
        self.right: Node | None = None


class Tree:
    """Binary search tree of ints. It holds only the root pointer plus a node count."""

    def __init__(self) -> None:
        # An empty tree has no root at all. Python has no null pointer; None plays
        # that role.
        self._root: Node | None = None
        # The size is cached instead of being recomputed by walking the tree, so
        # size() is O(1). The price is that insert must remember to update it.
        self._size = 0


# endregion type

    # region core
    def insert(self, value: int) -> None:
        """Insert a value. O(h), where h is the height of the tree.

        Inserting a value that is already present is a no-op: the tree keeps one
        node per distinct value, so size() does not change. That is what makes
        "insert everything, then in_order" a way to sort and de-duplicate.
        """
        if self._root is None:
            # The tree was empty, so the new node becomes the root. This is the only
            # case that touches the root pointer; every other insert is handled
            # inside the subtree by _insert_into.
            self._root = Node(value)
            self._size = 1
            return
        if self._insert_into(self._root, value):
            self._size += 1

    def _insert_into(self, node: Node, value: int) -> bool:
        """Insert into the subtree rooted at node (never None). Returns True if a node was added.

        Recursion fits a tree perfectly: the part below a node is itself a tree, so
        "insert into this subtree" is the very same problem one level down. The
        invariant tells us which side to descend into, so we only ever recurse into
        ONE child and never both -- that is why insert is O(h) and not O(n).
        """
        if value < node.value:
            if node.left is None:
                # The invariant says smaller values live on the left, and the left
                # slot is free, so this is exactly where the value belongs.
                node.left = Node(value)
                return True
            return self._insert_into(node.left, value)
        if value > node.value:
            if node.right is None:
                node.right = Node(value)
                return True
            return self._insert_into(node.right, value)
        # value == node.value: the value is already in the tree. Doing nothing here
        # is what keeps duplicates out, and returning False stops insert from
        # bumping the size.
        return False

    def find(self, value: int) -> bool:
        """Whether value is in the tree. O(h).

        At every node the invariant lets us throw away a whole subtree: smaller
        means left, larger means right. A lookup therefore walks a single path from
        the root downwards, which is at most h + 1 nodes.
        """
        return self._find(self._root, value)

    def _find(self, node: Node | None, value: int) -> bool:
        if node is None:
            # Walked off the end of a branch: the value is not in the tree.
            return False
        if value == node.value:
            return True
        # Only one of the two recursive calls is ever made, so the search follows a
        # single root-to-leaf path instead of visiting every node.
        if value < node.value:
            return self._find(node.left, value)
        return self._find(node.right, value)

    def min(self) -> int:
        """The smallest value. O(h). Raises IndexError when the tree is empty."""
        if self._root is None:
            raise IndexError("min from empty tree")
        # The smallest value is the leftmost node: the invariant says everything
        # smaller than a node sits on its left, so keep going left until there is no
        # left child. The right side never has to be looked at.
        node = self._root
        while node.left is not None:
            node = node.left
        return node.value

    def max(self) -> int:
        """The largest value. O(h). Raises IndexError when the tree is empty."""
        if self._root is None:
            raise IndexError("max from empty tree")
        # Mirror image of min: keep going right until there is no right child.
        node = self._root
        while node.right is not None:
            node = node.right
        return node.value

    def in_order(self) -> list[int]:
        """All values in ascending order. O(n).

        The visiting order is "left subtree, this node, right subtree". By the
        invariant every value on the left is smaller than this node and every value
        on the right is larger, and the two recursive calls have already sorted
        their own subtrees -- so the three pieces concatenate into one ascending
        run. Every node is visited exactly once, hence O(n).
        """
        out: list[int] = []
        self._walk(self._root, out)
        return out

    def _walk(self, node: Node | None, out: list[int]) -> None:
        if node is None:
            # An empty subtree contributes nothing; this is what stops the recursion.
            return
        self._walk(node.left, out)  # 1. everything smaller, already sorted
        out.append(node.value)  # 2. this node, larger than all of the above
        self._walk(node.right, out)  # 3. everything larger, already sorted

    def height(self) -> int:
        """Height: the number of edges on the longest root-to-leaf path. O(n).

        An empty tree has height -1 and a single node has height 0. Returning -1
        for empty is what makes the recursion below come out right: a leaf's height
        is max(-1, -1) + 1 = 0.
        """
        return self._height_of(self._root)

    def _height_of(self, node: Node | None) -> int:
        if node is None:
            return -1
        # The longest path through this node is the longer of the two paths below
        # it, plus the single edge joining this node to its child.
        return max(self._height_of(node.left), self._height_of(node.right)) + 1

    # endregion core

    def is_empty(self) -> bool:
        """Whether the tree holds no nodes at all. O(1)."""
        return self._root is None

    def size(self) -> int:
        """How many nodes the tree holds. O(1), because the count is cached."""
        return self._size
