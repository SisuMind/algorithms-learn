#include "algods/ds/queue.h"

#include <stdlib.h> /* malloc / free both come from here */

void queue_init(Queue *q) {
    /* No memory is allocated, so an empty queue has data == NULL and cap == 0. */
    q->data = NULL;
    q->head = 0;
    q->size = 0;
    q->cap = 0;
}

void queue_free(Queue *q) {
    /* free(NULL) is a safe no-op, so there is no need to test whether data is NULL first. */
    free(q->data);
    /* Null the pointer so a later stray use cannot touch the freed memory (use-after-free). */
    q->data = NULL;
    q->head = 0;
    q->size = 0;
    q->cap = 0;
}

/*
 * Grow. The capacity doubles rather than going up by 1 each time.
 *
 * Why double? If it grew by 1, enqueuing n elements would take n grows, and every grow
 * copies all the elements already stored, so the total cost is 1 + 2 + ... + n ~ n^2/2.
 * Doubling needs only log2(n) grows and the total copying is 1 + 2 + 4 + ... ~ 2n,
 * so the cost amortised over each enqueue is still O(1).
 *
 * Note that this uses malloc plus an explicit copy instead of realloc. realloc would keep
 * the old layout, and the old layout may be a ring: the queue can be split into a run
 * from head to the end of the block plus a run from 0 to head - 1. Copying it byte for
 * byte would leave the front of the queue in the middle of the new block. So we allocate
 * a fresh block and copy the elements in logical order (front to back) starting at index 0,
 * which "unrolls" the ring; afterwards head is 0 again.
 *
 * Returns false when memory runs out, and guarantees the original data is untouched.
 */
static bool queue_grow(Queue *q) {
    size_t cap = q->cap == 0 ? 8 : q->cap * 2;
    int *data = malloc(cap * sizeof(int));
    if (data == NULL) {
        return false;
    }

    /* Only walk the live elements: slots outside [head, head + size) hold stale values. */
    for (size_t i = 0; i < q->size; i++) {
        data[i] = q->data[(q->head + i) % q->cap];
    }

    free(q->data); /* the old block is no longer needed; malloc cannot do this for us */
    q->data = data;
    q->cap = cap;
    q->head = 0;
    return true;
}

// region core
bool queue_enqueue(Queue *q, int value) {
    /* Grow only when every slot is taken. Note the short-circuit of &&: while there is room, queue_grow is never called. */
    if (q->size == q->cap && !queue_grow(q)) {
        return false;
    }
    /* The back index is where the next element goes. The modulo is what makes this a ring:
       once it runs past the end of the block it wraps to the start, reusing the slots that
       earlier dequeues freed. */
    size_t back = (q->head + q->size) % q->cap;
    q->data[back] = value;
    /* Bump the counter last, so nothing ever sees a size that counts an unwritten slot. */
    q->size++;
    return true;
}

bool queue_dequeue(Queue *q, int *out) {
    if (queue_is_empty(q)) {
        return false;
    }
    /* Read the front element out before touching head. The slot itself is deliberately
       left alone: the next enqueue will simply overwrite it. */
    *out = q->data[q->head];
    /* This is the whole trick: instead of shifting every remaining element down by one
       (O(n)), we only move the head index forward, and the modulo wraps it back to 0 when
       it falls off the end of the block. */
    q->head = (q->head + 1) % q->cap;
    q->size--;
    return true;
}

bool queue_front(const Queue *q, int *out) {
    if (queue_is_empty(q)) {
        return false;
    }
    /* The difference from dequeue: read-only, head and size are not touched, so the queue
       stays exactly as it was. */
    *out = q->data[q->head];
    return true;
}
// endregion core

bool queue_is_empty(const Queue *q) {
    return q->size == 0;
}

size_t queue_size(const Queue *q) {
    return q->size;
}
