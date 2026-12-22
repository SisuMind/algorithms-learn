#ifndef ALGODS_DS_HEAP_H
#define ALGODS_DS_HEAP_H

/* Header guard: it stops the same header being #included twice, which would define everything twice. */
#include <stdbool.h>
#include <stddef.h>

// region type
/*
 * C has no classes and no generics, so a heap here is just a struct plus a set of functions.
 * What it really is: "one contiguous block of memory + the current length":
 *
 *   data:  points at one contiguous block on the heap; the elements sit from data[0] to data[len-1]
 *   len:   how many elements the heap holds right now
 *   cap:   how many elements that block can hold at most (capacity >= length)
 *
 * There is no tree anywhere in memory. The tree is IMPLICIT in the indices:
 *
 *   parent(i) = (i - 1) / 2    integer division
 *   left(i)   = 2 * i + 1
 *   right(i)  = 2 * i + 2
 *
 * so data[0] is the root and therefore always the minimum.
 *
 * A dynamic array in C has to remember its own capacity, because it must decide for itself
 * when to grow and how much to grow by.
 */
typedef struct {
    int *data;
    size_t len;
    size_t cap;
} Heap;

/* Init: the pointer is set to NULL and the length and capacity to 0. Note that this step allocates no memory. */
void heap_init(Heap *h);

/* Free: hand data back to the system. After this the Heap must not be used again unless it is re-initialised. */
void heap_free(Heap *h);

/* Push: append at the end and sift up. Returns true on success; when memory runs out it returns false and the heap is left exactly as it was. */
bool heap_push(Heap *h, int value);

/*
 * Pop: writes the minimum into *out and then removes it from the heap.
 * On an empty heap it returns false and *out is left untouched.
 *
 * C has no exceptions, so an error can only be signalled through a return value;
 * that is why every operation that can fail returns bool.
 */
bool heap_pop(Heap *h, int *out);

/* Peek at the minimum: written into *out but not removed. Returns false on an empty heap. */
bool heap_peek(const Heap *h, int *out);

bool heap_is_empty(const Heap *h);
size_t heap_size(const Heap *h);
// endregion type

#endif /* ALGODS_DS_HEAP_H */
