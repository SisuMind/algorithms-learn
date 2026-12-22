#include "algods/ds/heap.h"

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
    Heap h;
    heap_init(&h);

    // region usage
    /* Push in a deliberately scrambled order. A heap does not sort on insert; it
       only guarantees that the minimum sits at index 0. */
    heap_push(&h, 5);
    heap_push(&h, 3);
    heap_push(&h, 8);
    heap_push(&h, 1);

    /* C has no way to carry a value out alongside the return value: the function reports
       success or failure with bool and brings the result back through a pointer parameter. */
    int top;
    heap_peek(&h, &top); /* top is now 1. Note that peek does not change the heap. */

    int v;
    heap_pop(&h, &v); /* v is 1 */
    heap_pop(&h, &v); /* v is 3 */
    // endregion usage

    CHECK(top == 1);
    CHECK(v == 3);

    /* Draining the rest proves the heap property really holds everywhere. */
    CHECK(heap_pop(&h, &v));
    CHECK(v == 5);
    CHECK(heap_pop(&h, &v));
    CHECK(v == 8);
    CHECK(heap_is_empty(&h));
    CHECK(heap_size(&h) == 0);

    /* An operation on an empty heap must return false and must not scribble on *out. */
    v = 12345;
    CHECK(!heap_pop(&h, &v));
    CHECK(v == 12345);
    CHECK(!heap_peek(&h, &top));

    /* Duplicates and negative values must not confuse the comparisons. */
    const int mixed[] = {0, -1, 7, -1, 0, 0, -7};
    size_t mixed_len = sizeof(mixed) / sizeof(mixed[0]);
    for (size_t i = 0; i < mixed_len; i++) {
        CHECK(heap_push(&h, mixed[i]));
    }
    CHECK(heap_size(&h) == mixed_len);
    CHECK(heap_peek(&h, &top));
    CHECK(top == -7);
    CHECK(heap_pop(&h, &v));
    CHECK(v == -7);
    CHECK(heap_pop(&h, &v));
    CHECK(v == -1);
    CHECK(heap_pop(&h, &v));
    CHECK(v == -1);
    for (int i = 0; i < 3; i++) {
        CHECK(heap_pop(&h, &v));
        CHECK(v == 0);
    }
    CHECK(heap_pop(&h, &v));
    CHECK(v == 7);
    CHECK(heap_is_empty(&h));

    /* Push 100 elements in a scrambled order to force a few grows (initial capacity 8,
       doubling to 16/32/64/128), then drain and check the order is ascending. */
    for (int i = 0; i < 100; i++) {
        CHECK(heap_push(&h, (i * 37) % 100));
    }
    CHECK(heap_size(&h) == 100);
    for (int i = 0; i < 100; i++) {
        CHECK(heap_pop(&h, &v));
        CHECK(v == i);
    }
    CHECK(heap_is_empty(&h));

    heap_free(&h); /* forget this line and the memory leaks */
    printf("heap tests passed\n");
    return 0;
}
