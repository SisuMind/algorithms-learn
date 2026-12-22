use algods::algo::sorting::{insertion_sort, merge_sort, selection_sort};
use std::cmp::Ordering;

/// A labelled record: the key is what we sort by, the label lets us observe
/// whether equal keys kept their original order.
#[derive(Debug, Clone, PartialEq, Eq)]
struct Record {
    key: i32,
    label: i32,
}

/* Ord looks ONLY at the key. That is what makes stability observable: two
records with the same key are "equal" to the sort but still distinguishable
by their label when we assert. PartialEq stays derived so assert_eq! checks
both fields. */
impl Ord for Record {
    fn cmp(&self, other: &Self) -> Ordering {
        self.key.cmp(&other.key)
    }
}

impl PartialOrd for Record {
    fn partial_cmp(&self, other: &Self) -> Option<Ordering> {
        Some(self.cmp(other))
    }
}

#[test]
fn all_three_sort_plain_numbers() {
    // region usage
    let mut a = vec![5, 2, 9, 1, 5, 6];
    insertion_sort(&mut a);

    let mut b = vec![5, 2, 9, 1, 5, 6];
    selection_sort(&mut b);

    let mut c = vec![5, 2, 9, 1, 5, 6];
    merge_sort(&mut c);
    // endregion usage

    let expected = vec![1, 2, 5, 5, 6, 9];
    assert_eq!(a, expected);
    assert_eq!(b, expected);
    assert_eq!(c, expected);
}

#[test]
fn edge_cases() {
    let mut empty: Vec<i32> = vec![];
    insertion_sort(&mut empty);
    selection_sort(&mut empty);
    merge_sort(&mut empty);
    assert!(empty.is_empty());

    let mut one = vec![42];
    merge_sort(&mut one);
    assert_eq!(one, vec![42]);

    let mut ascending = vec![1, 2, 3, 4, 5];
    insertion_sort(&mut ascending);
    assert_eq!(ascending, vec![1, 2, 3, 4, 5]);

    let mut descending = vec![5, 4, 3, 2, 1];
    selection_sort(&mut descending);
    assert_eq!(descending, vec![1, 2, 3, 4, 5]);

    let mut equal = vec![7, 7, 7, 7];
    merge_sort(&mut equal);
    assert_eq!(equal, vec![7, 7, 7, 7]);
}

#[test]
fn insertion_and_merge_are_stable() {
    /* Labels are deliberately NOT ascending within each key group. If the sort
    broke stability by ordering on (key, label) instead, the result would be
    [1/20, 1/40, 2/10, 2/30, 2/50] — different from what we assert here. */
    let records = || {
        vec![2, 1, 2, 1, 2]
            .into_iter()
            .zip([30, 40, 10, 20, 50])
            .map(|(key, label)| Record { key, label })
            .collect::<Vec<_>>()
    };

    let expected = vec![
        Record { key: 1, label: 40 },
        Record { key: 1, label: 20 },
        Record { key: 2, label: 30 },
        Record { key: 2, label: 10 },
        Record { key: 2, label: 50 },
    ];

    let mut a = records();
    insertion_sort(&mut a);
    assert_eq!(a, expected);

    let mut b = records();
    merge_sort(&mut b);
    assert_eq!(b, expected);
}

#[test]
fn large_input() {
    let mut values: Vec<i32> = (1..=500).rev().collect();
    merge_sort(&mut values);
    assert_eq!(values, (1..=500).collect::<Vec<_>>());
}
