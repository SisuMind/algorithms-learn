use algods::ds::linked_list::LinkedList;

#[test]
fn push_and_pop_front() {
    let mut list = LinkedList::new();

    // region usage
    list.push_front(1);
    list.push_front(2);
    list.push_front(3); // 头插：3 -> 2 -> 1

    assert_eq!(list.pop_front(), Some(3)); // 剩 2 -> 1

    list.reverse(); // 反转：1 -> 2
                    // endregion usage

    assert_eq!(list.len(), 2);
    assert_eq!(list.find(&1), Some(0));
    assert_eq!(list.find(&2), Some(1));
    assert_eq!(list.find(&99), None);

    assert_eq!(list.pop_front(), Some(1));
    assert_eq!(list.pop_front(), Some(2));
    assert_eq!(list.pop_front(), None);
    assert!(list.is_empty());
}

#[test]
fn reverse_empty_and_single() {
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
    let mut list = LinkedList::new();
    list.push_front(String::from("a"));
    list.push_front(String::from("b"));
    list.reverse(); // b -> a 反转成 a -> b
    assert_eq!(list.pop_front().as_deref(), Some("a"));
    assert_eq!(list.len(), 1);
}
