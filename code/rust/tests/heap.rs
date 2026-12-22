use algods::ds::heap::Heap;

/* The defining property of a min-heap: pop always hands back the smallest element left. */
#[test]
fn pops_in_ascending_order() {
    let mut h = Heap::new();

    // region usage
    // Push in a deliberately scrambled order. A heap does not sort on insert; it
    // only guarantees that the minimum sits at index 0.
    h.push(5);
    h.push(3);
    h.push(8);
    h.push(1);

    /* peek only looks and does not remove, so the minimum is still 1. */
    let top = h.peek();

    /* pop returns Option<i32>. Some(1) means "got a 1"; None means "the heap was empty". */
    let first = h.pop();
    let second = h.pop();
    // endregion usage

    assert_eq!(top, Some(1));
    assert_eq!(first, Some(1));
    assert_eq!(second, Some(3));

    /* Draining the rest proves the heap property really holds everywhere. */
    assert_eq!(h.pop(), Some(5));
    assert_eq!(h.pop(), Some(8));
    assert!(h.is_empty());
    assert_eq!(h.size(), 0);
}

/* The strongest check: push a scrambled list, drain it, compare with a sorted copy. */
#[test]
fn drains_completely_in_ascending_order() {
    let mut h = Heap::new();
    let values = [42, 7, 19, 0, -3, 19, 100, 7, -50, 13];
    for value in values {
        h.push(value);
    }
    assert_eq!(h.size(), values.len());

    let mut drained = Vec::new();
    while let Some(v) = h.pop() {
        drained.push(v);
    }

    let mut expected = values.to_vec();
    expected.sort();
    assert_eq!(drained, expected); /* duplicates must survive as duplicates */
}

/* Equal values and negative values must not confuse the comparisons. */
#[test]
fn duplicates_and_negatives() {
    let mut h = Heap::new();
    for value in [-1, -1, 0, 0, 0, -7] {
        h.push(value);
    }
    assert_eq!(h.size(), 6);
    assert_eq!(h.peek(), Some(-7));
    assert_eq!(h.pop(), Some(-7));
    assert_eq!(h.pop(), Some(-1));
    assert_eq!(h.pop(), Some(-1));
    assert_eq!(h.pop(), Some(0));
    assert_eq!(h.pop(), Some(0));
    assert_eq!(h.pop(), Some(0));
    assert!(h.is_empty());
}

/* An empty heap does not panic, it returns None -- failure is encoded in the type. */
#[test]
fn pop_on_empty_returns_none() {
    let mut h = Heap::new();
    assert_eq!(h.pop(), None);
    assert_eq!(h.peek(), None);
}

/* peek is read-only: it must not change the size of the heap. */
#[test]
fn peek_does_not_remove() {
    let mut h = Heap::new();
    h.push(7);
    h.push(9);
    assert_eq!(h.peek(), Some(7));
    assert_eq!(h.size(), 2); /* both elements are still there */
    assert_eq!(h.pop(), Some(7)); /* only now is the minimum really taken */
    assert_eq!(h.pop(), Some(9));
}
