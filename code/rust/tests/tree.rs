use algods::ds::tree::Tree;

/* The defining property of a binary search tree: an in-order walk returns the
values in ascending order, no matter in which order they were inserted. */
#[test]
fn in_order_is_sorted() {
    let mut t = Tree::new();

    // region usage
    /* Insert in a deliberately scrambled order. The tree rearranges them into its
    own shape; the sorted order only shows up when we walk it. */
    t.insert(5);
    t.insert(2);
    t.insert(8);
    t.insert(1);
    t.insert(9);

    /* in_order walks "left, self, right", which the invariant turns into ascending
    order: [1, 2, 5, 8, 9]. */
    assert_eq!(t.in_order(), vec![1, 2, 5, 8, 9]);

    /* find uses the invariant to discard half the tree at every step. */
    assert!(t.find(8));
    assert!(!t.find(7));

    /* min / max return Option<i32>: None would mean "the tree is empty". */
    assert_eq!(t.min(), Some(1));
    assert_eq!(t.max(), Some(9));

    /* 5 -> 2 -> 1 and 5 -> 8 -> 9 are both 2 edges long. */
    assert_eq!(t.height(), 2);
    assert_eq!(t.len(), 5);
    // endregion usage

    assert!(!t.is_empty());
}

#[test]
fn duplicate_insert_is_a_no_op() {
    /* Inserting a value that is already present must not change the tree. */
    let mut t = Tree::new();
    t.insert(3);
    t.insert(3);
    t.insert(3);
    assert_eq!(t.len(), 1);
    assert_eq!(t.in_order(), vec![3]);
    assert_eq!(t.height(), 0);
}

#[test]
fn empty_tree() {
    /* An empty tree does not panic: failure is encoded in the Option return type. */
    let t = Tree::new();
    assert!(t.is_empty());
    assert_eq!(t.len(), 0);
    assert_eq!(t.in_order(), Vec::<i32>::new());
    /* -1, not 0: a single node has height 0. */
    assert_eq!(t.height(), -1);
    assert!(!t.find(1));
    assert_eq!(t.min(), None);
    assert_eq!(t.max(), None);
}

#[test]
fn degenerate_tree_is_a_linked_list() {
    /* The caveat that motivates balanced trees. */
    let n = 10;
    let mut t = Tree::new();
    /* Already-sorted input makes every new value the largest so far, so each one
    hangs off the right child of the previous: one long chain, no branching. */
    for i in 1..=n {
        t.insert(i);
    }

    /* Height is n - 1 edges, so insert / find have to walk the whole chain. */
    assert_eq!(t.height(), n - 1);
    assert_eq!(t.len(), 10);
    assert_eq!(t.in_order(), (1..=n).collect::<Vec<i32>>());
    assert_eq!(t.min(), Some(1));
    assert_eq!(t.max(), Some(n));
}

#[test]
fn height_depends_on_insertion_order() {
    /* Same seven values, two insertion orders, two very different heights. */
    let mut chained = Tree::new();
    let mut balanced = Tree::new();
    for i in 1..=7 {
        chained.insert(i);
    }
    for v in [4, 2, 6, 1, 3, 5, 7] {
        balanced.insert(v);
    }

    assert_eq!(chained.height(), 6);
    assert_eq!(balanced.height(), 2);
    /* The contents are identical even though the shapes are not. */
    assert_eq!(chained.in_order(), balanced.in_order());
}
