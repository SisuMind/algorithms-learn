#include "algods/ds/stack.h"

#include <stdio.h>

/*
 * We do not use assert from <assert.h>: a Release build defines NDEBUG and compiles the
 * assertions away entirely, which would turn the tests into an empty run.
 * So we define our own CHECK, which prints where it failed and returns 1.
 */
#define CHECK(cond)                                                              \
    do {                                                                         \
        if (!(cond)) {                                                           \
            fprintf(stderr, "CHECK failed: %s (%s:%d)\n", #cond, __FILE__, __LINE__); \
            return 1;                                                            \
        }                                                                        \
    } while (0)

int main(void) {
    Stack s;
    stack_init(&s);

    // region usage
    /* Push 1, 2, 3 in turn. The top is the 3 that went in last. */
    stack_push(&s, 1);
    stack_push(&s, 2);
    stack_push(&s, 3);

    /* C has no way to carry a value out alongside the return value: the function reports
       success or failure with bool and brings the result back through a pointer parameter. */
    int top;
    stack_peek(&s, &top); /* top is now 3. Note that peek does not change the stack. */

    int v;
    stack_pop(&s, &v); /* v is 3 */
    stack_pop(&s, &v); /* v is 2 */
    stack_pop(&s, &v); /* v is 1 */
    // endregion usage

    CHECK(top == 3);
    CHECK(v == 1);
    CHECK(stack_is_empty(&s));
    CHECK(stack_len(&s) == 0);

    /* An operation on an empty stack must return false and must not scribble on *out. */
    CHECK(!stack_pop(&s, &v));
    CHECK(!stack_peek(&s, &top));

    /* Push 100 elements to force a few grows (initial capacity 8, doubling to 16/32/64/128). */
    for (int i = 0; i < 100; i++) {
        CHECK(stack_push(&s, i));
    }
    CHECK(stack_len(&s) == 100);

    /* Last in, first out: the pop order has to be 99, 98, ..., 0. */
    for (int i = 99; i >= 0; i--) {
        CHECK(stack_pop(&s, &v));
        CHECK(v == i);
    }

    stack_free(&s); /* forget this line and the memory leaks */
    printf("stack tests passed\n");
    return 0;
}
