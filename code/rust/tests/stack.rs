use algods::ds::stack::Stack;

#[test]
fn lifo_order() {
    let mut s = Stack::new();

    // region usage
    s.push(1);
    s.push(2);
    s.push(3);

    assert_eq!(s.peek(), Some(&3));
    assert_eq!(s.pop(), Some(3));
    assert_eq!(s.pop(), Some(2));
    assert_eq!(s.pop(), Some(1));
    // endregion usage

    assert!(s.is_empty());
    assert_eq!(s.len(), 0);
}

#[test]
fn pop_on_empty_returns_none() {
    let mut s: Stack<i32> = Stack::new();
    assert_eq!(s.pop(), None);
    assert_eq!(s.peek(), None);
}

#[test]
fn peek_does_not_remove() {
    let mut s = Stack::new();
    s.push(7);
    assert_eq!(s.peek(), Some(&7));
    assert_eq!(s.len(), 1);
}

#[test]
fn works_for_any_type() {
    let mut s = Stack::new();
    s.push(String::from("a"));
    s.push(String::from("b"));
    assert_eq!(s.pop().as_deref(), Some("b"));
    assert_eq!(s.len(), 1);
}
