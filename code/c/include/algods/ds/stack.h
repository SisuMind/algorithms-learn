#ifndef ALGODS_DS_STACK_H
#define ALGODS_DS_STACK_H

/* Header guard: it stops the same header being #included twice, which would define everything twice. */
#include <stdbool.h>
#include <stddef.h>

// region type
/*
 * C has no classes and no generics, so a stack here is just a struct plus a set of functions.
 * What it really is: "one contiguous block of memory + the current length":
 *
 *   data:  points at one contiguous block on the heap; the elements sit from data[0] to data[len-1]
 *   len:   how many elements the stack holds right now. The top of the stack is data[len - 1]
 *   cap:   how many elements that block can hold at most (capacity >= length)
 *
 * A dynamic array in C has to remember its own capacity, because it must decide for itself
 * when to grow and how much to grow by.
 */
typedef struct {
    int *data;
    size_t len;
    size_t cap;
} Stack;

/* Init: the pointer is set to NULL and the length and capacity to 0. Note that this step allocates no memory. */
void stack_init(Stack *s);

/* Free: hand data back to the system. After this the Stack must not be used again unless it is re-initialised. */
void stack_free(Stack *s);

/* Push. Returns true on success; when memory runs out it returns false and the stack is left exactly as it was. */
bool stack_push(Stack *s, int value);

/*
 * Pop: writes the top element into *out and then removes it from the stack.
 * On an empty stack it returns false and *out is left untouched.
 *
 * C has no exceptions, so an error can only be signalled through a return value;
 * that is why every operation that can fail returns bool.
 */
bool stack_pop(Stack *s, int *out);

/* Peek at the top: written into *out but not removed. Returns false on an empty stack. */
bool stack_peek(const Stack *s, int *out);

bool stack_is_empty(const Stack *s);
size_t stack_len(const Stack *s);
// endregion type

#endif /* ALGODS_DS_STACK_H */
