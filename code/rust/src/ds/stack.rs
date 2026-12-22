//! 栈（Stack）：后进先出（LIFO，Last In First Out）的线性数据结构。
//!
//! 「后进先出」的意思是：最后放进去的元素，最先被拿出来。
//! 想象一摞盘子——只能把新盘子放在最上面，也只能从最上面拿走。
//!
//! Rust 自带 `Vec<T>`（动态数组），所以这个实现很短：
//! 栈顶对应 Vec 的末尾，`push` / `pop` 正好就是栈的入栈 / 出栈。

// region type
/*
 * `#[derive(Debug, Default)]` 让编译器自动生成两个实现：
 *   - Debug：可以用 {:?} 打印，方便调试
 *   - Default：可以用 Stack::default() 得到一个空栈
 */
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
        /* Vec::push 追加到末尾，均摊 O(1)，扩容由 Vec 自己负责。 */
        self.items.push(value);
    }

    /*
     * 空栈返回 `None`，而不是 panic。
     *
     * 这是 Rust 最重要的设计习惯：把「可能没有值」写进返回类型里，
     * 编译器就会强制调用方处理它。想忽略都不行——不处理 `Option` 会有警告。
     * 对比 C 的「返回 bool + 输出参数」或 C++ 的「抛异常」，
     * 这里失败是类型的一部分，藏不住也忘不掉。
     */
    pub fn pop(&mut self) -> Option<T> {
        self.items.pop() /* Vec::pop 在空的时候正好返回 None */
    }

    /*
     * peek 返回 `Option<&T>`——注意是引用。
     * 栈顶元素还留在栈里，返回引用就避免了多拷一份。
     */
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
