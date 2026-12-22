use algods::algo::searching::{binary_search, binary_search_recursive, linear_search};

/* The shared sample array: sorted ascending, which is what binary search requires. */
const SORTED: [i32; 6] = [1, 3, 5, 7, 9, 11];
const SINGLE: [i32; 1] = [42];
const EMPTY: [i32; 0] = [];

#[test]
fn usage_sample() {
    // region usage
    /* Binary search is only allowed to touch data that is already sorted ascending. */
    let a = [1, 3, 5, 7, 9, 11];

    /* linear_search looks at every element, so it does not care about the order. */
    let first = linear_search(&a, 7);

    /* binary_search halves the candidate range each step: 6 elements need at most 3. */
    let second = binary_search(&a, 7);
    let missing = binary_search(&a, 4);

    /* The recursive version gives exactly the same answers. */
    let third = binary_search_recursive(&a, 7);
    // endregion usage

    assert_eq!(first, Some(3));
    assert_eq!(second, Some(3));
    assert_eq!(missing, None);
    assert_eq!(third, Some(3));
}

/*
 * One table of cases, checked against all three functions. The very same cases are used
 * by the Python, C, C++, TypeScript and C# suites.
 */
fn cases() -> Vec<(&'static [i32], i32, Option<usize>)> {
    vec![
        (&SORTED, 1, Some(0)),  /* present at the first position */
        (&SORTED, 11, Some(5)), /* present at the last position */
        (&SORTED, 7, Some(3)),  /* present in the middle */
        (&SORTED, 0, None),     /* absent and smaller than everything */
        (&SORTED, 99, None),    /* absent and larger than everything */
        (&SORTED, 4, None),     /* absent, sitting between two present values */
        (&EMPTY, 7, None),      /* empty input */
        (&SINGLE, 42, Some(0)), /* single element, hit */
        (&SINGLE, 7, None),     /* single element, miss */
    ]
}

#[test]
fn linear_search_on_every_case() {
    for (a, target, expected) in cases() {
        assert_eq!(linear_search(a, target), expected);
    }
}

#[test]
fn binary_search_on_every_case() {
    for (a, target, expected) in cases() {
        assert_eq!(binary_search(a, target), expected);
    }
}

#[test]
fn binary_search_recursive_on_every_case() {
    for (a, target, expected) in cases() {
        assert_eq!(binary_search_recursive(a, target), expected);
    }
}

#[test]
fn linear_search_works_on_unsorted_input() {
    /* linear_search makes no ordering assumption, so an unsorted slice is fine. */
    let unsorted = [5, 1, 4, 2, 3];
    assert_eq!(linear_search(&unsorted, 2), Some(3));
}

#[test]
fn binary_search_on_unsorted_input_is_silently_wrong() {
    /*
     * The headline caveat: binary search on unsorted data returns a wrong answer and says
     * nothing about it. It discards half of the slice on every comparison, which is only
     * sound when the slice is sorted; here it walks straight past the 2 at index 3.
     * The exact wrong answer is not a contract - the point is that nothing complains.
     */
    let unsorted = [5, 1, 4, 2, 3];
    assert_eq!(linear_search(&unsorted, 2), Some(3));
    assert_eq!(binary_search(&unsorted, 2), None);
}

#[test]
fn duplicates_return_some_matching_index() {
    /* With duplicates binary search promises *an* index holding the target, not the first. */
    let a = [1, 2, 2, 2, 2, 3];
    let hit = binary_search(&a, 2).expect("2 is in the array");
    assert_eq!(a[hit], 2);
}

#[test]
fn large_sorted_array() {
    /*
     * A few thousand elements, so an off-by-one or an overflow shows up immediately.
     * Only the two binary searches run here: linear_search once per element would be
     * O(n^2) and would dominate the whole test run.
     */
    let big: Vec<i32> = (0..4096).map(|i| i * 2).collect();
    for (i, value) in big.iter().enumerate() {
        assert_eq!(binary_search(&big, *value), Some(i));
        assert_eq!(binary_search_recursive(&big, *value), Some(i));
    }

    /* Values that are not there: every odd number falls between two present values, and
    4096 * 2 is just past the end. */
    for odd in (1..4096 * 2).step_by(2) {
        assert_eq!(binary_search(&big, odd), None);
    }
    assert_eq!(binary_search(&big, 4096 * 2), None);
}
