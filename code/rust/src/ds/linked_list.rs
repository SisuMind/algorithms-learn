//! 单向链表（Singly Linked List）：每个节点持有一个值和一个指向下一节点的 `Box`。
//!
//! 这里手写所有权管理，而不是直接用 `std::collections::LinkedList`——
//! 因为所有权与借用检查在链表上的表现，才是 Rust 版最值得看的部分。

// region type
/// 节点：值 + 指向下一个节点的独占指针（末尾为 `None`）。
#[derive(Debug)]
struct Node<T> {
    value: T,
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
        // take() 把头指针的所有权搬出来；直接读 self.head 会留下一个悬空的空槽
        let node = Box::new(Node {
            value,
            next: self.head.take(),
        });
        self.head = Some(node);
        self.len += 1;
    }

    pub fn pop_front(&mut self) -> Option<T> {
        let node = self.head.take()?;
        self.head = node.next;
        self.len -= 1;
        Some(node.value)
    }

    pub fn reverse(&mut self) {
        let mut prev: Option<Box<Node<T>>> = None;
        let mut curr = self.head.take();
        while let Some(mut node) = curr {
            curr = node.next.take(); // 先把后继搬出来，否则改 next 就找不到路了
            node.next = prev;
            prev = Some(node);
        }
        self.head = prev;
    }
    // endregion core

    pub fn find(&self, target: &T) -> Option<usize>
    where
        T: PartialEq,
    {
        let mut curr = self.head.as_deref();
        let mut index = 0;
        while let Some(node) = curr {
            if node.value == *target {
                return Some(index);
            }
            curr = node.next.as_deref();
            index += 1;
        }
        None
    }

    pub fn is_empty(&self) -> bool {
        self.head.is_none()
    }

    pub fn len(&self) -> usize {
        self.len
    }
}

// 手写而不是 #[derive(Default)]：derive 会加上 `T: Default` 的多余约束
impl<T> Default for LinkedList<T> {
    fn default() -> Self {
        Self::new()
    }
}
