//! 单向链表（Singly Linked List）：每个节点持有一个值和一个指向下一节点的 `Box`。
//!
//! 这里手写所有权管理，而不是直接用标准库的 `LinkedList`——
//! 因为所有权与借用检查在链表上的表现，才是 Rust 版最值得看的部分。

// region type
/// 节点：值 + 指向下一个节点的独占指针（末尾为 `None`）。
///
/// `Box<Node<T>>` 是「堆上的独占指针」：它独占它指向的那块内存，
/// 离开作用域时自动释放。链表因此形成一条所有权链：
/// head 拥有第一个节点，第一个节点拥有第二个……销毁链表不需要写任何释放代码。
#[derive(Debug)]
struct Node<T> {
    value: T,
    /// `Option` 表示「可能没有下一个节点」。Rust 没有空指针，空链表就是 `None`。
    next: Option<Box<Node<T>>>,
}

/// 单向链表：只持有头指针，长度单独计数。
#[derive(Debug)]
pub struct LinkedList<T> {
    head: Option<Box<Node<T>>>,
    len: usize,
}
// endregion type

impl<T> LinkedList<T> {
    pub fn new() -> Self {
        Self { head: None, len: 0 }
    }

    // region core
    pub fn push_front(&mut self, value: T) {
        /*
         * `self.head.take()` 是这里的关键：它把 head 里的值【搬出来】，
         * 并在原地留下一个 `None`。
         *
         * 如果直接写 `next: self.head`，编译器会报错——
         * 因为那样等于「一边借用 self.head，一边又要移动它」，
         * 借用检查器不允许。take() 一次性把所有权交出来，问题就消失了。
         */
        let node = Box::new(Node {
            value,
            next: self.head.take(),
        });
        self.head = Some(node);
        self.len += 1;
    }

    pub fn pop_front(&mut self) -> Option<T> {
        /*
         * `let node = self.head.take()?;` 里的问号是「提前返回」语法：
         * 如果 self.head 是 None，就立刻返回 None；否则取出其中的值继续往下走。
         * 这样空链表的情况一行就处理完了，不用写 if。
         */
        let node = self.head.take()?;
        self.head = node.next; /* 头指针后移，原节点脱离链表 */
        self.len -= 1;
        Some(node.value) /* node 离开作用域时，它持有的 Box 自动释放 */
    }

    pub fn reverse(&mut self) {
        let mut prev: Option<Box<Node<T>>> = None;
        let mut curr = self.head.take();
        while let Some(mut node) = curr {
            /* 关键：改指针之前先把后继搬出来，否则后面的节点就找不到了。 */
            curr = node.next.take();
            node.next = prev; /* 指针掉头 */
            prev = Some(node);
        }
        self.head = prev; /* 原来的尾巴成了新的头 */
    }
    // endregion core

    pub fn find(&self, target: &T) -> Option<usize>
    where
        T: PartialEq,
    {
        /*
         * as_deref() 把 Option<Box<Node<T>>> 变成 Option<&Node<T>>，
         * 这样我们只是「借用」节点，不会拿走它的所有权。
         */
        let mut curr = self.head.as_deref();
        let mut index = 0;
        while let Some(node) = curr {
            if node.value == *target {
                return Some(index);
            }
            curr = node.next.as_deref();
            index += 1;
        }
        None /* 没找到用 None 表示，而不是 -1 */
    }

    pub fn is_empty(&self) -> bool {
        self.head.is_none()
    }

    pub fn len(&self) -> usize {
        self.len
    }
}

/*
 * 手写 Default 而不用 #[derive(Default)]。
 * 派生宏会自动加上 `T: Default` 这个多余的约束，
 * 导致「元素类型没有 Default」的链表也用不了 default()。这里自己实现就没有这个限制。
 */
impl<T> Default for LinkedList<T> {
    fn default() -> Self {
        Self::new()
    }
}
