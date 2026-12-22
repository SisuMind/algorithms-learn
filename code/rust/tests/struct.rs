/*
 * `struct` is a Rust keyword, so the module has to be named with a raw
 * identifier: `r#struct`. That is the price of matching the file name the rest
 * of the repository uses.
 */
use algods::ds::r#struct::Rectangle;

#[test]
fn operations() {
    // region usage
    /* Struct literal syntax names every field, so the order cannot be mixed up. */
    let r = Rectangle::new(3, 4);

    /* 3 * 4 = 12 and 2 * (3 + 4) = 14. */
    let a = r.area();
    let p = r.perimeter();

    /* is_square compares the two fields: false for 3 x 4, true for 5 x 5. */
    let square = r.is_square();
    let unit = Rectangle::new(5, 5);
    let unit_square = unit.is_square();

    /* scaled returns a NEW rectangle by value; r itself is untouched. */
    let bigger = r.scaled(2);

    /* equals compares field by field, so the order of the two fields matters. */
    let same = Rectangle::new(3, 4);
    let swapped = Rectangle::new(4, 3);
    let eq_same = r.equals(&same);
    let eq_swapped = r.equals(&swapped);
    // endregion usage

    assert_eq!(a, 12);
    assert_eq!(p, 14);
    assert!(!square);
    assert!(unit_square);
    assert_eq!(bigger.width, 6);
    assert_eq!(bigger.height, 8);
    assert_eq!(r.width, 3); /* scaled must not mutate the original */
    assert_eq!(r.height, 4);
    assert!(eq_same);
    assert!(!eq_swapped);
    assert_eq!(bigger.area(), 48);
}

#[test]
fn degenerate_rectangles() {
    /* Zero is a legal side length; the arithmetic must still hold. */
    let flat = Rectangle::new(0, 7);
    assert_eq!(flat.area(), 0);
    assert_eq!(flat.perimeter(), 14);
    assert!(!flat.is_square());

    /* Scaling by zero collapses both sides without touching the original. */
    let r = Rectangle::new(3, 4);
    let collapsed = r.scaled(0);
    assert_eq!(collapsed, Rectangle::new(0, 0));
    assert_eq!(r, Rectangle::new(3, 4));
}

#[test]
fn equals_agrees_with_derived_partial_eq() {
    /* Two separately built rectangles with the same fields must compare equal. */
    let a = Rectangle::new(3, 4);
    let b = Rectangle::new(3, 4);
    assert!(a.equals(&b));
    /* #[derive(PartialEq)] gives the same answer through ==. */
    assert_eq!(a, b);
}

#[test]
fn assignment_copies_the_value() {
    /*
     * Rectangle is Copy, so `let mut b = r;` copies the whole struct. Writing to
     * b cannot be seen through r — the opposite of a Python or TypeScript class,
     * where the assignment would copy a reference to the same object.
     */
    let r = Rectangle::new(3, 4);
    let mut b = r;
    b.width = 10;
    assert_eq!(r.width, 3);
    assert_eq!(b.width, 10);

    /* Moving out of a Copy type is a copy, so r is still usable here. */
    assert_eq!(r.area(), 12);
}
