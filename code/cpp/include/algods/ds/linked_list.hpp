#pragma once

#include <cstddef>
#include <stdexcept>
#include <utility>

namespace algods {

// region type
/*
 * 链表节点是独占的裸指针，所以这里必须自己管内存。
 * 和 vector 不同，链表没有「一整块内存」可以交给库去释放，
 * 只能写析构函数顺着 next 逐个 delete。
 */
template <typename T>
class LinkedList {
public:
    LinkedList() = default;

    /*
     * 禁掉拷贝。默认的拷贝会把 head_ 指针原样复制，
     * 于是两个链表指向同一批节点，析构时各自 delete 一遍 —— 双重释放，直接崩。
     * 禁掉之后，任何想拷贝的地方编译器都会报错，而不是留下一个定时炸弹。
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
        /* 构造函数：创建节点时就把值和后继指针一起设好。 */
        Node(const T &v, Node *n) : value(v), next(n) {}
    };

    Node *head_ = nullptr;
    std::size_t size_ = 0;
};
// endregion type

// region core
template <typename T>
LinkedList<T>::~LinkedList() {
    /* 离开作用域时自动调用，这就是 RAII：不用在每条返回路径上手动释放。
       注意用的是 delete 而不是 delete[]——节点是 new 单个对象出来的。 */
    while (head_ != nullptr) {
        Node *next = head_->next; /* 先存后继，delete 之后就不能再读了 */
        delete head_;
        head_ = next;
    }
}

template <typename T>
void LinkedList<T>::push_front(const T &value) {
    /* new Node(value, head_) 一步完成「申请内存 + 初始化 + 指向原头」。
       头插只改一个指针，所以是 O(1)。 */
    head_ = new Node(value, head_);
    ++size_;
}

template <typename T>
T LinkedList<T>::pop_front() {
    if (head_ == nullptr) {
        throw std::out_of_range("pop from empty list");
    }
    Node *node = head_;
    head_ = node->next; /* 头指针后移，原节点脱离链表 */
    --size_;
    T value = std::move(node->value); /* 先把值搬出来 */
    delete node;                      /* 再销毁节点，顺序不能反 */
    return value;
}

template <typename T>
void LinkedList<T>::reverse() {
    Node *prev = nullptr;
    Node *curr = head_;
    while (curr != nullptr) {
        Node *next = curr->next; /* 关键：改指针之前先存住后继 */
        curr->next = prev;       /* 指针掉头 */
        prev = curr;
        curr = next;
    }
    head_ = prev; /* 原来的尾巴成了新的头 */
}
// endregion core

template <typename T>
int LinkedList<T>::find(const T &value) const {
    int index = 0;
    /* 链表没有下标访问，只能顺着 next 走，所以是 O(n)。 */
    for (Node *curr = head_; curr != nullptr; curr = curr->next, ++index) {
        if (curr->value == value) {
            return index;
        }
    }
    return -1; /* 约定用 -1 表示没找到 */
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
