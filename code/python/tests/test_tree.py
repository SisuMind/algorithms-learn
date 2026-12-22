"""Usage examples and tests for Tree.

The defining property of a binary search tree: an in-order walk returns the values
in ascending order, no matter in which order they were inserted.
"""

from algods.ds.tree import Tree


def test_in_order_is_sorted() -> None:
    t = Tree()

    # region usage
    # Insert in a deliberately scrambled order. The tree rearranges them into its
    # own shape; the sorted order only shows up when we walk it.
    t.insert(5)
    t.insert(2)
    t.insert(8)
    t.insert(1)
    t.insert(9)

    # in_order walks "left, self, right", which the invariant turns into ascending
    # order: [1, 2, 5, 8, 9].
    assert t.in_order() == [1, 2, 5, 8, 9]

    # find uses the invariant to discard half the tree at every step.
    assert t.find(8)
    assert not t.find(7)

    # min / max walk straight down one side, so they cost O(h).
    assert t.min() == 1
    assert t.max() == 9

    # 5 -> 2 -> 1 and 5 -> 8 -> 9 are both 2 edges long.
    assert t.height() == 2
    assert t.size() == 5
    # endregion usage

    assert not t.is_empty()


def test_duplicate_insert_is_a_no_op() -> None:
    """Inserting a value that is already present must not change the tree."""
    t = Tree()
    t.insert(3)
    t.insert(3)
    t.insert(3)
    assert t.size() == 1
    assert t.in_order() == [3]
    assert t.height() == 0


def test_empty_tree() -> None:
    t = Tree()
    assert t.is_empty()
    assert t.size() == 0
    assert t.in_order() == []
    # An empty tree has height -1, not 0: a single node has height 0.
    assert t.height() == -1
    assert not t.find(1)

    for call in (t.min, t.max):
        try:
            call()
        except IndexError:
            pass  # expected behaviour
        else:  # pragma: no cover - reaching here means the implementation is wrong
            raise AssertionError("expected IndexError")


def test_degenerate_tree_is_a_linked_list() -> None:
    """The caveat that motivates balanced trees."""
    n = 10
    t = Tree()
    # Already-sorted input makes every new value the largest so far, so each one
    # hangs off the right child of the previous: one long chain, no branching.
    for i in range(1, n + 1):
        t.insert(i)

    # Height is n - 1 edges, so insert / find have to walk the whole chain.
    assert t.height() == n - 1
    assert t.size() == n
    assert t.in_order() == list(range(1, n + 1))
    assert t.min() == 1
    assert t.max() == n


def test_height_depends_on_insertion_order() -> None:
    """Same seven values, two insertion orders, two very different heights."""
    chained = Tree()
    balanced = Tree()
    for i in range(1, 8):
        chained.insert(i)
    for v in (4, 2, 6, 1, 3, 5, 7):
        balanced.insert(v)

    assert chained.height() == 6
    assert balanced.height() == 2
    # The contents are identical even though the shapes are not.
    assert chained.in_order() == balanced.in_order()
