use algods::algo::quicksort::{partition, quicksort};

/* True when the slice is in ascending order. */
fn is_sorted(a: &[i32]) -> bool {
    a.windows(2).all(|w| w[0] <= w[1])
}

#[test]
fn sorts_a_small_slice() {
    let mut a = vec![5, 2, 8, 1, 9, 3];

    // region usage
    // quicksort sorts in place and returns nothing, so we assert on the very vector we
    // handed in. An implementation that returned a new vector would fail here.
    quicksort(&mut a);
    assert_eq!(a, vec![1, 2, 3, 5, 8, 9]);

    // partition is the whole algorithm in one step. Here it splits [0..=4] around the
    // pivot 3, which is the last element of that range.
    let mut b = vec![5, 2, 8, 1, 3];
    let p = partition(&mut b, 0, 4);

    assert_eq!(p, 2); // the pivot came to rest at index 2
    assert_eq!(b[p], 3); // and that element is the pivot itself
    assert!(b[..p].iter().all(|&x| x <= 3)); // everything on its left is <= 3
    assert!(b[p + 1..].iter().all(|&x| x > 3)); // everything on its right is > 3
                                                // endregion usage
}

#[test]
fn empty_slice() {
    /* An empty slice has nothing to sort; the call must simply do nothing. */
    let mut a: Vec<i32> = Vec::new();
    quicksort(&mut a);
    assert!(a.is_empty());
}

#[test]
fn single_element() {
    let mut a = vec![42];
    quicksort(&mut a);
    assert_eq!(a, vec![42]);
}

#[test]
fn already_sorted() {
    /* A sorted slice is the worst case for a last-element pivot: every split is 0 / n-1. */
    let mut a = vec![1, 2, 3, 4, 5, 6, 7, 8];
    quicksort(&mut a);
    assert!(is_sorted(&a));
    assert_eq!(a, vec![1, 2, 3, 4, 5, 6, 7, 8]);
}

#[test]
fn reverse_sorted() {
    /* Reverse-sorted input is the other worst case. */
    let mut a = vec![8, 7, 6, 5, 4, 3, 2, 1];
    quicksort(&mut a);
    assert!(is_sorted(&a));
    assert_eq!(a, vec![1, 2, 3, 4, 5, 6, 7, 8]);
}

#[test]
fn all_equal() {
    /* Many equal elements make Lomuto degenerate to n-1 / 0 every time. */
    let mut a = vec![7; 12];
    quicksort(&mut a);
    assert_eq!(a, vec![7; 12]);
}

#[test]
fn duplicates() {
    /* Duplicates must end up adjacent, and no element may be lost. */
    let mut a = vec![3, 1, 3, 2, 1, 3, 2, 1];
    quicksort(&mut a);
    assert_eq!(a, vec![1, 1, 1, 2, 2, 3, 3, 3]);
}

#[test]
fn large_input() {
    /* A few hundred elements: big enough that a wrong partition actually shows up. */
    let n = 400usize;
    // A stride coprime with n visits every index exactly once, so this is a scrambled
    // permutation of 0..n without pulling in a random number generator.
    let mut a: Vec<i32> = (0..n).map(|i| ((i * 173 + 29) % n) as i32).collect();
    let expected: Vec<i32> = {
        let mut e = a.clone();
        e.sort_unstable(); // reference order only, computed by the standard library
        e
    };

    quicksort(&mut a);

    assert_eq!(a, expected);
}

#[test]
fn partition_puts_pivot_in_final_position() {
    /* The returned index must already hold the value that belongs there in the fully
    sorted slice. */
    let mut a = vec![9, 4, 7, 1, 8, 2, 6, 3, 5];
    let mut expected = a.clone();
    expected.sort_unstable();

    /* `hi` has to be computed before the mutable borrow starts: writing
    `partition(&mut a, 0, a.len() - 1)` would need `a` immutably and mutably
    at the same time, which the borrow checker rejects. */
    let hi = a.len() - 1;
    let p = partition(&mut a, 0, hi);

    assert_eq!(a[p], expected[p]);
    assert!(a[..p].iter().all(|&x| x <= a[p]));
    assert!(a[p + 1..].iter().all(|&x| x > a[p]));
}

#[test]
fn partition_on_a_subrange() {
    /* partition works on a slice of the vector and must not disturb the rest. */
    let mut a = vec![100, 5, 2, 8, 1, 3, 200];

    let p = partition(&mut a, 1, 5);

    assert!((1..=5).contains(&p));
    assert_eq!(a[0], 100); // outside the range on the left, untouched
    assert_eq!(a[6], 200); // outside the range on the right, untouched
    assert!(a[1..p].iter().all(|&x| x <= a[p]));
    assert!(a[p + 1..6].iter().all(|&x| x > a[p]));
}
