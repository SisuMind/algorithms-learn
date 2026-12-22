#pragma once

#include <cstddef>
#include <stdexcept>
#include <utility>

namespace algods {

// region type
/*
 * A linked-list node is an exclusively-owned raw pointer, so this class has to
 * manage memory by itself. Unlike a vector, a linked list has no "one big block
 * of memory" it can hand to the library to free; the only option is a destructor
 * that walks next and deletes the nodes one by one.
 */
template <typename T>
class LinkedList {
public:
    LinkedList() = default;

    /*
     * Copying is disabled. The default copy would duplicate the head_ pointer as-is,
     * leaving two lists pointing at the same nodes, and each destructor would then
     * delete them — a double free, and an instant crash. With copying disabled, any
     * place that tries to copy fails to compile instead of leaving a time bomb.
     */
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
        /* Constructor: sets the value and the successor pointer in one go, at the
           moment the node is created. */
        Node(const T &v, Node *n) : value(v), next(n) {}
    };

    Node *head_ = nullptr;
    std::size_t size_ = 0;
};
// endregion type

// region core
template <typename T>
LinkedList<T>::~LinkedList() {
    /* Called automatically when the list leaves scope — this is RAII: no need to
       free anything by hand on every return path. Note it is delete, not delete[]:
       each node was produced by a plain new of a single object. */
    while (head_ != nullptr) {
        Node *next = head_->next; /* save the successor first; it is unreadable after delete */
        delete head_;
        head_ = next;
    }
}

template <typename T>
void LinkedList<T>::push_front(const T &value) {
    /* new Node(value, head_) does "allocate + initialise + point at the old head"
       in a single step. Pushing at the front rewires only one pointer, hence O(1). */
    head_ = new Node(value, head_);
    ++size_;
}

template <typename T>
T LinkedList<T>::pop_front() {
    if (head_ == nullptr) {
        throw std::out_of_range("pop from empty list");
    }
    Node *node = head_;
    head_ = node->next; /* head advances; the old node leaves the list */
    --size_;
    T value = std::move(node->value); /* move the value out first */
    delete node;                      /* then destroy the node — the order must not be swapped */
    return value;
}

template <typename T>
void LinkedList<T>::reverse() {
    Node *prev = nullptr;
    Node *curr = head_;
    while (curr != nullptr) {
        Node *next = curr->next; /* crucial: save the successor before rewiring */
        curr->next = prev;       /* flip the pointer around */
        prev = curr;
        curr = next;
    }
    head_ = prev; /* the former tail is the new head */
}
// endregion core

template <typename T>
int LinkedList<T>::find(const T &value) const {
    int index = 0;
    /* A linked list has no index access; the only way through is to follow next,
       so this scan costs O(n). */
    for (Node *curr = head_; curr != nullptr; curr = curr->next, ++index) {
        if (curr->value == value) {
            return index;
        }
    }
    return -1; /* by convention -1 means "not found" */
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
