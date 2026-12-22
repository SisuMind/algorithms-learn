#pragma once

#include <cstddef>
#include <stdexcept>
#include <utility>

namespace algods {

// region type
template <typename T>
class LinkedList {
public:
    LinkedList() = default;
    // 节点是独占的裸指针，默认的拷贝会让两个链表指向同一批节点，
    // 析构时双重 delete —— 直接禁掉拷贝，让所有权语义显式化。
    LinkedList(const LinkedList &) = delete;
    LinkedList &operator=(const LinkedList &) = delete;
    ~LinkedList();

    void push_front(const T &value);
    T pop_front();
    void reverse();
    int find(const T &value) const;
    bool empty() const;
    std::size_t size() const;

private:
    struct Node {
        T value;
        Node *next;
        Node(const T &v, Node *n) : value(v), next(n) {}
    };

    Node *head_ = nullptr;
    std::size_t size_ = 0;
};
// endregion type

// region core
template <typename T>
LinkedList<T>::~LinkedList() {
    while (head_ != nullptr) {
        Node *next = head_->next;
        delete head_;
        head_ = next;
    }
}

template <typename T>
void LinkedList<T>::push_front(const T &value) {
    head_ = new Node(value, head_);
    ++size_;
}

template <typename T>
T LinkedList<T>::pop_front() {
    if (head_ == nullptr) {
        throw std::out_of_range("pop from empty list");
    }
    Node *node = head_;
    head_ = node->next;
    --size_;
    T value = std::move(node->value); // 先把值搬出来，再销毁节点
    delete node;
    return value;
}

template <typename T>
void LinkedList<T>::reverse() {
    Node *prev = nullptr;
    Node *curr = head_;
    while (curr != nullptr) {
        Node *next = curr->next; // 先存住后继，否则改 next 就找不到路了
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    head_ = prev;
}
// endregion core

template <typename T>
int LinkedList<T>::find(const T &value) const {
    int index = 0;
    for (Node *curr = head_; curr != nullptr; curr = curr->next, ++index) {
        if (curr->value == value) {
            return index;
        }
    }
    return -1;
}

template <typename T>
bool LinkedList<T>::empty() const {
    return head_ == nullptr;
}

template <typename T>
std::size_t LinkedList<T>::size() const {
    return size_;
}

} // namespace algods
