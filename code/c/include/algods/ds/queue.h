#ifndef ALGODS_DS_QUEUE_H
#define ALGODS_DS_QUEUE_H

/* Header guard: it stops the same header being #included twice, which would define everything twice. */
#include <stdbool.h>
#include <stddef.h>

// region type
/*
 * C has no classes and no generics, so a queue here is just a struct plus a set of functions.
 * What it really is: "one contiguous block of memory + where the front is + how many live elements":
 *
 *   data:  points at one contiguous block on the heap
 *   head:  the index of the front element, i.e. the one dequeue returns next
 *   size:  how many slots are currently in use
 *   cap:   how many elements that block can hold at most (capacity >= size)
 *
 * Nothing is ever shifted. The back of the queue is the index (head + size) % cap, and
 * dequeue only moves head forward. That pair of facts is the whole ring buffer.
 */
typedef struct {
    int *data;
    size_t head;
    size_t size;
    size_t cap;
} Queue;

/* Init: the pointer is set to NULL and the counters to 0. Note that this step allocates no memory. */
void queue_init(Queue *q);

/* Free: hand data back to the system. After this the Queue must not be used again unless it is re-initialised. */
void queue_free(Queue *q);

/* Enqueue. Returns true on success; when memory runs out it returns false and the queue is left exactly as it was. */
bool queue_enqueue(Queue *q, int value);

/*
 * Dequeue: writes the front element into *out and then removes it from the queue.
 * On an empty queue it returns false and *out is left untouched.
 *
 * C has no exceptions, so an error can only be signalled through a return value;
 * that is why every operation that can fail returns bool.
 */
bool queue_dequeue(Queue *q, int *out);

/* Look at the front element: written into *out but not removed. Returns false on an empty queue. */
bool queue_front(const Queue *q, int *out);

bool queue_is_empty(const Queue *q);
size_t queue_size(const Queue *q);
// endregion type

#endif /* ALGODS_DS_QUEUE_H */
