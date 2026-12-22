use algods::ds::linked_list::LinkedList;

#[test]
fn push_and_pop_front() {
    let mut list = LinkedList::new();

    // region usage
    /* 头插三次。头指针始终指向最新插入的节点，所以链表是 3 -> 2 -> 1。 */
    list.push_front(1);
    list.push_front(2);
    list.push_front(3);

    /* 弹出头节点：Some(3)。剩下 2 -> 1。 */
    assert_eq!(list.pop_front(), Some(3));

    /* 原地反转：2 -> 1 变成 1 -> 2。 */
    list.reverse();
    // endregion usage

    assert_eq!(list.len(), 2);
    assert_eq!(list.find(&1), Some(0));
    assert_eq!(list.find(&2), Some(1));
    /* 找不到是 None，不是 -1 —— 失败被写进了类型里。 */
    assert_eq!(list.find(&99), None);

    assert_eq!(list.pop_front(), Some(1));
    assert_eq!(list.pop_front(), Some(2));
    /* 空链表返回 None，不 panic。 */
    assert_eq!(list.pop_front(), None);
    assert!(list.is_empty());
}

#[test]
fn reverse_empty_and_single() {
    /* 空表和单节点表的反转都应该是安全的空操作。 */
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
    /* 泛型：同一份代码可以存 String。as_deref() 把 Option<String> 变成 Option<&str>。 */
    let mut list = LinkedList::new();
    list.push_front(String::from("a"));
    list.push_front(String::from("b"));
    /* b -> a 反转成 a -> b */
    list.reverse();
    assert_eq!(list.pop_front().as_deref(), Some("a"));
    assert_eq!(list.len(), 1);
}
