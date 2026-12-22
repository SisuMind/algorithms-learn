#pragma once
/* #pragma once is the modern spelling; it does the same job as an include-guard
   macro: it guarantees this file is compiled only once. */

#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

namespace algods {

// region type
/*
 * A binary min-heap of ints.
 *
 * There is no tree in memory at all. The whole state is one std::vector, and the
 * tree shape is IMPLICIT in the indices:
 *
 *   parent(i) = (i - 1) / 2    integer division
 *   left(i)   = 2 * i + 1
 *   right(i)  = 2 * i + 2
 *
 * so data_[0] is the root, and therefore always the minimum.
 *
 * This class is not a template on purpose: the topic is the index arithmetic, and
 * hard-wiring int keeps the six implementations byte-for-byte comparable.
 * data_ is a std::vector -- already a dynamic array -- so growing and releasing
 * memory is its own job, which is why this heap is so short.
 */
class Heap {
public:
    void push(int value);
    int pop();
    int peek() const;
    bool is_empty() const;
    std::size_t size() const;

private:
    void sift_up(std::size_t i);
    void sift_down(std::size_t i);
    std::vector<int> data_;
};
// endregion type

// region core
/*
 * Sift up: move the element at index i towards the root until its parent is <= it.
 *
 * The loop stops at i == 0 because index 0 has no parent. std::size_t is unsigned,
 * so (0 - 1) would wrap around to a huge number and index straight out of bounds --
 * that is why i > 0 must be tested BEFORE computing the parent.
 */
inline void Heap::sift_up(std::size_t i) {
    while (i > 0) {
        const std::size_t parent = (i - 1) / 2; /* integer division: both children share one parent */
        /* ">= " rather than ">": an equal child is not a violation, and swapping
           equal elements would be pointless work. */
        if (data_[i] >= data_[parent]) {
            return;
        }
        std::swap(data_[i], data_[parent]);
        /* Keep walking from the parent: the value may still be smaller than the grandparent. */
        i = parent;
    }
}

/*
 * Sift down: move the element at index i towards the leaves until it is <= both children.
 *
 * The child we swap with must be the SMALLER of the two. Swapping with the larger one
 * would leave a value at index i that is bigger than the smaller child still sitting
 * below it, which breaks the heap property outright -- and the bug only shows up later,
 * as a wrong pop order.
 */
inline void Heap::sift_down(std::size_t i) {
    const std::size_t n = data_.size();
    for (;;) {
        const std::size_t left = 2 * i + 1;
        /* No left child means no children at all: the array is filled level by level,
           so a missing left child implies a missing right child. */
        if (left >= n) {
            return;
        }
        const std::size_t right = left + 1;
        std::size_t smallest = left;
        /* The right child only exists when right < n; reading it otherwise is an out-of-bounds read. */
        if (right < n && data_[right] < data_[left]) {
            smallest = right;
        }
        /* Already <= the smaller child, so <= both children: done. */
        if (data_[smallest] >= data_[i]) {
            return;
        }
        std::swap(data_[i], data_[smallest]);
        i = smallest;
    }
}

inline void Heap::push(int value) {
    /*
     * The new value goes to the very end of the vector, which is the next free leaf
     * of the implicit tree. Appending keeps the shape of the tree perfect, but the
     * value may now be smaller than its parent, so it has to be sifted up.
     */
    data_.push_back(value);
    /* Sift up from the element we just appended; computing the index from size()
       rather than hard-coding 0 is what makes push work on a non-empty heap too. */
    sift_up(data_.size() - 1);
}

inline int Heap::pop() {
    if (data_.empty()) {
        /* C++ has exceptions, so an empty heap simply throws -- far harder to
           ignore than a returned bool. */
        throw std::out_of_range("pop from empty heap");
    }
    const int smallest = data_[0];
    /* The minimum is index 0, so removing it leaves a hole at the root. Fill that hole
       with the LAST element: it is the bottom-right leaf, and moving it to the root keeps
       the tree perfectly shaped. It is almost certainly too big to be a root though. */
    const int last = data_.back();
    data_.pop_back();
    /* Careful: with a one-element heap the vector is already empty here, so writing
       index 0 would be undefined behaviour. The guard is not optional. */
    if (!data_.empty()) {
        data_[0] = last;
        sift_down(0);
    }
    return smallest;
}

inline int Heap::peek() const {
    if (data_.empty()) {
        throw std::out_of_range("peek from empty heap");
    }
    /* The difference from pop: read-only, nothing is removed, so the heap stays as it was.
       Index 0 is the root of the implicit tree, i.e. the minimum. */
    return data_[0];
}
// endregion core

inline bool Heap::is_empty() const {
    return data_.empty();
}

inline std::size_t Heap::size() const {
    return data_.size();
}

} // namespace algods
