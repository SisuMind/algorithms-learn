#pragma once
/* #pragma once is the modern spelling; it does the same job as an include-guard
   macro: it guarantees this file is compiled only once. */

#include <cstddef>
#include <stdexcept>
#include <vector>

namespace algods {

// region type
/*
 * A stack in C++ is a class template. Think of a template as a mould the compiler
 * uses to stamp out code: you write Stack<T> once, and when you use Stack<int>
 * the compiler generates a version specialised for holding int.
 *
 * items_ here is a std::vector — already a dynamic array — so growing and
 * releasing memory is its own job, which is why this stack is so short.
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
    /* push_back appends at the end in amortised O(1). The vector grows itself. */
    items_.push_back(value);
}

template <typename T>
T Stack<T>::pop() {
    if (items_.empty()) {
        /* C++ has exceptions, so an empty stack simply throws — far harder to
           ignore than a returned bool. */
        throw std::out_of_range("pop from empty stack");
    }
    T top = items_.back(); /* first copy the top value out */
    items_.pop_back();     /* then drop the last element */
    return top;
    /* Note you cannot write return items_.pop_back(); — pop_back returns void. */
}

template <typename T>
const T &Stack<T>::peek() const {
    if (items_.empty()) {
        throw std::out_of_range("peek from empty stack");
    }
    /* This hands back a reference, not a copy: the top element stays on the stack,
       so returning a reference avoids copying it once more. The trailing const
       says this method does not modify the stack. */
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
