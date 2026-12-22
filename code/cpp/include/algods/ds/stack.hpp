#pragma once

#include <cstddef>
#include <stdexcept>
#include <vector>

namespace algods {

// region type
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
    items_.push_back(value);
}

template <typename T>
T Stack<T>::pop() {
    if (items_.empty()) {
        throw std::out_of_range("pop from empty stack");
    }
    T top = items_.back();
    items_.pop_back();
    return top;
}

template <typename T>
const T &Stack<T>::peek() const {
    if (items_.empty()) {
        throw std::out_of_range("peek from empty stack");
    }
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
