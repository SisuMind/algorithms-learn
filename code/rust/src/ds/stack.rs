//! 栈（Stack）：后进先出（LIFO）的线性数据结构。

// region type
#[derive(Debug, Default)]
pub struct Stack<T> {
    items: Vec<T>,
}
// endregion type

impl<T> Stack<T> {
    pub fn new() -> Self {
        Self { items: Vec::new() }
    }

    // region core
    pub fn push(&mut self, value: T) {
        self.items.push(value);
    }

    /// 空栈返回 `None`，而不是 panic——把"可能失败"写进类型里。
    pub fn pop(&mut self) -> Option<T> {
        self.items.pop()
    }

    pub fn peek(&self) -> Option<&T> {
        self.items.last()
    }
    // endregion core

    pub fn is_empty(&self) -> bool {
        self.items.is_empty()
    }

    pub fn len(&self) -> usize {
        self.items.len()
    }
}
