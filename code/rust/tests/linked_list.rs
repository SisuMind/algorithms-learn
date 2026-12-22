use algods::ds::linked_list::LinkedList;

#[test]
fn push_and_pop_front() {
    let mut list = LinkedList::new();

    // region usage
    /* Push at the front three times. The head always points at the newest node, so the list is 3 -> 2 -> 1. */
    list.push_front(1);
    list.push_front(2);
    list.push_front(3);

    /* Pop the head node: Some(3). What remains is 2 -> 1. */
    assert_eq!(list.pop_front(), Some(3));

    /* Reverse in place: 2 -> 1 becomes 1 -> 2. */
    list.reverse();
    // endregion usage

    assert_eq!(list.len(), 2);
    assert_eq!(list.find(&1), Some(0));
    assert_eq!(list.find(&2), Some(1));
    /* "Not found" is None, not -1 — failure is encoded in the type. */
    assert_eq!(list.find(&99), None);

    assert_eq!(list.pop_front(), Some(1));
    assert_eq!(list.pop_front(), Some(2));
    /* An empty list returns None instead of panicking. */
    assert_eq!(list.pop_front(), None);
    assert!(list.is_empty());
}

#[test]
fn reverse_empty_and_single() {
    /* Reversing an empty list and a single-node list should both be a safe no-op. */
    let mut empty: LinkedList<i32> = LinkedList::new();
    empty.reverse();
    assert!(empty.is_empty());

    let mut single = LinkedList::new();
    single.push_front(7);
    single.reverse();
    assert_eq!(single.len(), 1);
    assert_eq!(single.find(&7), Some(0));
}

#[test]
fn works_for_any_type() {
    /* Generics: the same code can store Strings. as_deref() turns Option<String> into Option<&str>. */
    let mut list = LinkedList::new();
    list.push_front(String::from("a"));
    list.push_front(String::from("b"));
    /* b -> a reversed becomes a -> b */
    list.reverse();
    assert_eq!(list.pop_front().as_deref(), Some("a"));
    assert_eq!(list.len(), 1);
}
