use algods::ds::stack::Stack;

/* 栈最重要的性质：后进先出。 */
#[test]
fn lifo_order() {
    let mut s = Stack::new();

    // region usage
    /* 依次入栈 1、2、3。栈顶是最后放进去的 3。 */
    s.push(1);
    s.push(2);
    s.push(3);

    /* peek 返回 Option<&T>，所以断言里写的是 Some(&3) —— 注意是引用。 */
    assert_eq!(s.peek(), Some(&3));

    /* pop 返回 Option<T>。Some(3) 表示「拿到了 3」，None 表示「栈空了」。 */
    assert_eq!(s.pop(), Some(3));
    assert_eq!(s.pop(), Some(2));
    assert_eq!(s.pop(), Some(1));
    // endregion usage

    assert!(s.is_empty());
    assert_eq!(s.len(), 0);
}

#[test]
fn pop_on_empty_returns_none() {
    /* 空栈不 panic，而是返回 None——失败被写进了类型里。 */
    let mut s: Stack<i32> = Stack::new();
    assert_eq!(s.pop(), None);
    assert_eq!(s.peek(), None);
}

#[test]
fn peek_does_not_remove() {
    let mut s = Stack::new();
    s.push(7);
    assert_eq!(s.peek(), Some(&7));
    assert_eq!(s.len(), 1); /* 元素还在 */
    assert_eq!(s.pop(), Some(7)); /* 这时才真的被拿走 */
}

#[test]
fn works_for_any_type() {
    /* 泛型：同一份代码可以存 String。as_deref() 把 Option<String> 变成 Option<&str>。 */
    let mut s = Stack::new();
    s.push(String::from("a"));
    s.push(String::from("b"));
    assert_eq!(s.pop().as_deref(), Some("b"));
    assert_eq!(s.len(), 1);
}
