#pragma once
/* #pragma once is the modern spelling; it does the same job as an include-guard
   macro: it guarantees this file is compiled only once. */

#include <cstddef>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace algods {

// region type
/*
 * A queue in C++ is a class template. Think of a template as a mould the compiler
 * uses to stamp out code: you write Queue<T> once, and when you use Queue<int>
 * the compiler generates a version specialised for holding int.
 *
 * The layout is a ring buffer: one fixed-length vector, plus the index of the front
 * element and how many slots are in use. Nothing is ever shifted.
 *
 * The slots are std::optional<T> rather than plain T. A ring buffer has to allocate
 * its whole capacity up front, and an empty slot must not pretend to hold a T --
 * optional gives us a slot that can genuinely be "nothing", so Queue<T> works even
 * for a T that has no default constructor.
 *
 * No raw pointers are owned anywhere (the vector manages its own memory), so the
 * compiler-generated copy constructor and copy assignment are already correct and
 * must NOT be deleted -- doing so would make the queue uncopyable for no reason.
 */
template <typename T>
class Queue {
public:
    Queue();

    void enqueue(const T &value);
    T dequeue();
    const T &front() const;
    bool empty() const;
    std::size_t size() const;

private:
    /* Doubling the capacity keeps growth rare enough that enqueue stays amortised O(1). */
    static constexpr std::size_t kInitialCapacity = 8;

    void grow();

    std::vector<std::optional<T>> buffer_; /* length == capacity */
    std::size_t head_;                     /* index of the front element */
    std::size_t size_;                     /* how many slots are in use */
};
// endregion type

// region core
template <typename T>
Queue<T>::Queue() : buffer_(kInitialCapacity), head_(0), size_(0) {
    /* The vector is created with a fixed length; that length is the capacity. The queue
       does not fill the whole vector, only `size_` slots starting at `head_`. */
}

template <typename T>
void Queue<T>::enqueue(const T &value) {
    /* Grow only when every slot is taken. Note the comparison is against the capacity,
       not against "head is at the end": a ring buffer is full when all slots are in use,
       wherever head happens to be. */
    if (size_ == buffer_.size()) {
        grow();
    }
    /* The back index is where the next element goes. The modulo is what makes this a ring:
       once it runs past the end of the vector it wraps to the start, reusing the slots that
       earlier dequeues freed. */
    const std::size_t back = (head_ + size_) % buffer_.size();
    buffer_[back] = value;
    /* Bump the counter last, so nothing ever sees a size that counts an unwritten slot. */
    ++size_;
}

template <typename T>
T Queue<T>::dequeue() {
    if (size_ == 0) {
        /* C++ has exceptions, so an empty queue simply throws -- far harder to
           ignore than a returned bool. */
        throw std::out_of_range("dequeue from empty queue");
    }
    /* Move the front value out instead of copying it, then clear the slot. Moving matters
       for big elements; clearing matters so the slot stops owning whatever it held. */
    T value = std::move(*buffer_[head_]);
    buffer_[head_].reset();
    /* This is the whole trick: instead of shifting every remaining element down by one
       (O(n)), we only move the head index forward, and the modulo wraps it back to 0 when
       it falls off the end of the vector. */
    head_ = (head_ + 1) % buffer_.size();
    --size_;
    return value;
}

template <typename T>
const T &Queue<T>::front() const {
    if (size_ == 0) {
        throw std::out_of_range("front on empty queue");
    }
    /* Difference from dequeue: read-only. head_ and size_ are untouched, so the queue stays
       exactly as it was. Returning a reference avoids copying the element once more. */
    return *buffer_[head_];
}

template <typename T>
void Queue<T>::grow() {
    const std::size_t old_capacity = buffer_.size();
    std::vector<std::optional<T>> bigger(old_capacity * 2);
    /* Copy the elements in logical order (front to back) into the new vector starting at
       index 0. Copying the old buffer as it lies would be wrong: the queue may be split
       into a run from head_ to the end plus a run from 0 to head_ - 1, and that layout
       would leave the front of the queue in the middle of the new buffer. */
    for (std::size_t i = 0; i < size_; ++i) {
        bigger[i] = std::move(buffer_[(head_ + i) % old_capacity]);
    }
    buffer_ = std::move(bigger);
    head_ = 0; /* the ring has been unrolled, so the front now lives at index 0 */
}
// endregion core

template <typename T>
bool Queue<T>::empty() const {
    return size_ == 0;
}

template <typename T>
std::size_t Queue<T>::size() const {
    return size_;
}

} // namespace algods
