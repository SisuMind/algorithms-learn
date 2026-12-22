#include "algods/ds/heap.h"

#include <stdlib.h> /* malloc / realloc / free all come from here */

void heap_init(Heap *h) {
    /* No memory is allocated, so an empty heap has data == NULL. */
    h->data = NULL;
    h->len = 0;
    h->cap = 0;
}

void heap_free(Heap *h) {
    /* free(NULL) is a safe no-op, so there is no need to test whether data is NULL first. */
    free(h->data);
    /* Null the pointer so a later stray use cannot touch the freed memory (use-after-free). */
    h->data = NULL;
    h->len = 0;
    h->cap = 0;
}

/*
 * Grow. The capacity doubles rather than going up by 1 each time.
 *
 * Why double? If it grew by 1, pushing n elements would take n grows, and every grow
 * copies all the elements already stored, so the total cost is 1 + 2 + ... + n ~ n^2/2.
 * Doubling needs only log2(n) grows and the total copying is 1 + 2 + 4 + ... ~ 2n,
 * so the cost amortised over each push is still O(1).
 *
 * Returns false when memory runs out, and guarantees the original data is untouched --
 * see the note about realloc below.
 */
static bool heap_grow(Heap *h) {
    size_t cap = h->cap == 0 ? 8 : h->cap * 2;

    /*
     * realloc returns NULL when it fails, but it does NOT free the original block.
     * So we cannot simply write h->data = realloc(h->data, ...) -- on failure h->data
     * would be overwritten with NULL and the original data would leak for good.
     * The right way is to catch the result in a temporary pointer and assign only on success.
     */
    int *data = realloc(h->data, cap * sizeof(int));
    if (data == NULL) {
        return false;
    }
    h->data = data;
    h->cap = cap;
    return true;
}

// region core
/*
 * Sift up: move the element at index i towards the root until its parent is <= it.
 *
 * The loop stops at i == 0 because index 0 has no parent. size_t is unsigned, so
 * (0 - 1) would wrap around to a huge number and index straight out of bounds --
 * that is why i > 0 must be tested BEFORE computing the parent.
 */
static void heap_sift_up(Heap *h, size_t i) {
    while (i > 0) {
        size_t parent = (i - 1) / 2; /* integer division: the right child and the left child share a parent */
        /* ">= " rather than ">": an equal child is not a violation, and swapping
           equal elements would be pointless work. */
        if (h->data[i] >= h->data[parent]) {
            return;
        }
        int tmp = h->data[i];
        h->data[i] = h->data[parent];
        h->data[parent] = tmp;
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
static void heap_sift_down(Heap *h, size_t i) {
    size_t n = h->len;
    for (;;) {
        size_t left = 2 * i + 1;
        /* No left child means no children at all: the array is filled level by level,
           so a missing left child implies a missing right child. */
        if (left >= n) {
            return;
        }
        size_t right = left + 1;
        size_t smallest = left;
        /* The right child only exists when right < n; reading it otherwise is an out-of-bounds read. */
        if (right < n && h->data[right] < h->data[left]) {
            smallest = right;
        }
        /* Already <= the smaller child, so <= both children: done. */
        if (h->data[smallest] >= h->data[i]) {
            return;
        }
        int tmp = h->data[i];
        h->data[i] = h->data[smallest];
        h->data[smallest] = tmp;
        i = smallest;
    }
}

bool heap_push(Heap *h, int value) {
    /* Grow only when it is full. Note the short-circuit of &&: while there is room, heap_grow is never called. */
    if (h->len == h->cap && !heap_grow(h)) {
        return false;
    }
    /*
     * The new value goes to the very end of the array, which is the next free leaf
     * of the implicit tree. Appending keeps the shape of the tree perfect, but the
     * value may now be smaller than its parent, so it has to be sifted up.
     */
    h->data[h->len] = value;
    /* Sift up from the index we just wrote, then bump the length. Doing it in this
       order keeps the invariant "len is always a valid count" at every step. */
    heap_sift_up(h, h->len);
    h->len++;
    return true;
}

bool heap_pop(Heap *h, int *out) {
    if (heap_is_empty(h)) {
        return false;
    }
    int smallest = h->data[0];
    /* Shrink first: the last element is the bottom-right leaf, and moving it to the
       root is what keeps the tree perfectly shaped after the root is removed. */
    h->len--;
    if (h->len > 0) {
        /* Careful with a one-element heap: len is already 0 here, so writing data[0]
           would be wrong -- the guard above is what makes this safe. */
        h->data[0] = h->data[h->len];
        heap_sift_down(h, 0);
    }
    *out = smallest;
    return true;
}

bool heap_peek(const Heap *h, int *out) {
    if (heap_is_empty(h)) {
        return false;
    }
    /* The difference from pop: read-only, len is not touched, so the heap stays as it was. */
    *out = h->data[0];
    return true;
}
// endregion core

bool heap_is_empty(const Heap *h) {
    return h->len == 0;
}

size_t heap_size(const Heap *h) {
    return h->len;
}
