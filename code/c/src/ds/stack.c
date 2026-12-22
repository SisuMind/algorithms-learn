#include "algods/ds/stack.h"

#include <stdlib.h> /* malloc / realloc / free all come from here */

void stack_init(Stack *s) {
    /* No memory is allocated, so an empty stack has data == NULL. */
    s->data = NULL;
    s->len = 0;
    s->cap = 0;
}

void stack_free(Stack *s) {
    /* free(NULL) is a safe no-op, so there is no need to test whether data is NULL first. */
    free(s->data);
    /* Null the pointer so a later stray use cannot touch the freed memory (use-after-free). */
    s->data = NULL;
    s->len = 0;
    s->cap = 0;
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
static bool stack_grow(Stack *s) {
    size_t cap = s->cap == 0 ? 8 : s->cap * 2;

    /*
     * realloc returns NULL when it fails, but it does NOT free the original block.
     * So we cannot simply write s->data = realloc(s->data, ...) -- on failure s->data
     * would be overwritten with NULL and the original data would leak for good.
     * The right way is to catch the result in a temporary pointer and assign only on success.
     */
    int *data = realloc(s->data, cap * sizeof(int));
    if (data == NULL) {
        return false;
    }
    s->data = data;
    s->cap = cap;
    return true;
}

// region core
bool stack_push(Stack *s, int value) {
    /* Grow only when it is full. Note the short-circuit of &&: while there is room, stack_grow is never called. */
    if (s->len == s->cap && !stack_grow(s)) {
        return false;
    }
    /* Write first, then bump the length. s->len++ "takes the value, then increments", which is
       the same as data[len] = value; len = len + 1; */
    s->data[s->len++] = value;
    return true;
}

bool stack_pop(Stack *s, int *out) {
    if (stack_is_empty(s)) {
        return false;
    }
    /* --s->len "decrements, then takes the value": it shrinks the length by 1 first and then
       uses the new len as the index, so what we read here is exactly the top element. */
    *out = s->data[--s->len];
    return true;
}

bool stack_peek(const Stack *s, int *out) {
    if (stack_is_empty(s)) {
        return false;
    }
    /* The difference from pop: read-only, len is not touched, so the stack stays as it was. */
    *out = s->data[s->len - 1];
    return true;
}
// endregion core

bool stack_is_empty(const Stack *s) {
    return s->len == 0;
}

size_t stack_len(const Stack *s) {
    return s->len;
}
