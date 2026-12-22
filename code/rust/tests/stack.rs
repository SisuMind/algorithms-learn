use algods::ds::stack::Stack;

/* The defining property of a stack: last in, first out. */
#[test]
fn lifo_order() {
    let mut s = Stack::new();

    // region usage
    /* Push 1, 2, 3 in order. The top is the 3 pushed last. */
    s.push(1);
    s.push(2);
    s.push(3);

    /* peek returns Option<&T>, hence Some(&3) in the assertion — note the reference. */
    assert_eq!(s.peek(), Some(&3));

    /* pop returns Option<T>. Some(3) means "got a 3"; None means "the stack was empty". */
    assert_eq!(s.pop(), Some(3));
    assert_eq!(s.pop(), Some(2));
    assert_eq!(s.pop(), Some(1));
    // endregion usage

    assert!(s.is_empty());
    assert_eq!(s.len(), 0);
}

#[test]
fn pop_on_empty_returns_none() {
    /* An empty stack does not panic, it returns None — failure is encoded in the type. */
    let mut s: Stack<i32> = Stack::new();
    assert_eq!(s.pop(), None);
    assert_eq!(s.peek(), None);
}

#[test]
fn peek_does_not_remove() {
    let mut s = Stack::new();
    s.push(7);
    assert_eq!(s.peek(), Some(&7));
    assert_eq!(s.len(), 1); /* the element is still there */
    assert_eq!(s.pop(), Some(7)); /* only now is it really taken out */
}

#[test]
fn works_for_any_type() {
    /* Generics: the same code can store Strings. as_deref() turns Option<String> into Option<&str>. */
    let mut s = Stack::new();
    s.push(String::from("a"));
    s.push(String::from("b"));
    assert_eq!(s.pop().as_deref(), Some("b"));
    assert_eq!(s.len(), 1);
}
