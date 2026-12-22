#pragma once
/* #pragma once 是现代写法，效果和头文件保护宏一样：保证本文件只被编译一次。 */

#include <cstddef>
#include <stdexcept>
#include <vector>

namespace algods {

// region type
/*
 * C++ 的栈是一个类模板。模板可以理解成「让编译器帮你生成代码的模具」：
 * 你写一份 Stack<T>，用 Stack<int> 时编译器就生成一份专门存 int 的版本。
 *
 * 这里的 items_ 是一个 std::vector——它已经是动态数组了，
 * 扩容、释放内存都由它自己负责，所以这个栈的实现非常短。
 */
template <typename T>
class Stack {
public:
    void push(const T &value);
    T pop();
    const T &peek() const;
    bool empty() const;
    std::size_t size() const;

private:
    std::vector<T> items_;
};
// endregion type

// region core
template <typename T>
void Stack<T>::push(const T &value) {
    /* push_back 追加到末尾，均摊 O(1)。vector 自己负责扩容。 */
    items_.push_back(value);
}

template <typename T>
T Stack<T>::pop() {
    if (items_.empty()) {
        /* C++ 有异常，所以空栈直接抛，比返回 bool 更不容易被忽略。 */
        throw std::out_of_range("pop from empty stack");
    }
    T top = items_.back(); /* 先把栈顶的值复制一份 */
    items_.pop_back();     /* 再把最后一个元素移除 */
    return top;
    /* 注意不能写 return items_.pop_back(); —— pop_back 返回 void。 */
}

template <typename T>
const T &Stack<T>::peek() const {
    if (items_.empty()) {
        throw std::out_of_range("peek from empty stack");
    }
    /* 返回的是引用而不是副本：栈顶元素还留在栈里，返回引用避免多拷一次。
       末尾的 const 表示这个方法不修改栈。 */
    return items_.back();
}
// endregion core

template <typename T>
bool Stack<T>::empty() const {
    return items_.empty();
}

template <typename T>
std::size_t Stack<T>::size() const {
    return items_.size();
}

} // namespace algods
