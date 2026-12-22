#include "algods/ds/queue.h"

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
    Queue q;
    queue_init(&q);

    // region usage
    /* Enqueue 1, 2, 3 in turn. The front of the queue is the 1 that went in first. */
    queue_enqueue(&q, 1);
    queue_enqueue(&q, 2);
    queue_enqueue(&q, 3);

    /* C has no way to carry a value out alongside the return value: the function reports
       success or failure with bool and brings the result back through a pointer parameter. */
    int front;
    queue_front(&q, &front); /* front is now 1. Note that front does not change the queue. */

    int v;
    /* v is 1 */
    queue_dequeue(&q, &v);
    /* v is 2 */
    queue_dequeue(&q, &v);
    /* v is 3 */
    queue_dequeue(&q, &v);
    // endregion usage

    CHECK(front == 1);
    CHECK(v == 3);
    CHECK(queue_is_empty(&q));
    CHECK(queue_size(&q) == 0);

    /* An operation on an empty queue must return false and must not scribble on *out. */
    CHECK(!queue_dequeue(&q, &v));
    CHECK(!queue_front(&q, &front));
    CHECK(v == 3); /* still the value from the last successful dequeue */

    /* Wrap-around: enqueue 5 and dequeue 5 so head sits at index 5 with every slot behind
       it free, then enqueue 5 more. Those writes land on indices 5, 6, 7 and then wrap to
       0 and 1, reusing the slots the dequeues freed. */
    for (int i = 0; i < 5; i++) {
        CHECK(queue_enqueue(&q, i));
    }
    for (int i = 0; i < 5; i++) {
        CHECK(queue_dequeue(&q, &v));
        CHECK(v == i);
    }
    CHECK(queue_is_empty(&q));

    for (int i = 100; i < 105; i++) {
        CHECK(queue_enqueue(&q, i));
    }
    CHECK(queue_size(&q) == 5);
    for (int i = 100; i < 105; i++) {
        CHECK(queue_dequeue(&q, &v));
        CHECK(v == i);
    }
    CHECK(queue_is_empty(&q));

    /* Growth: 100 elements need 8 -> 16 -> 32 -> 64 -> 128, so several grows happen. */
    for (int i = 0; i < 100; i++) {
        CHECK(queue_enqueue(&q, i));
    }
    CHECK(queue_size(&q) == 100);

    /* First in, first out: the dequeue order has to be 0, 1, ..., 99. */
    for (int i = 0; i < 100; i++) {
        CHECK(queue_dequeue(&q, &v));
        CHECK(v == i);
    }
    CHECK(queue_is_empty(&q));

    queue_free(&q); /* forget this line and the memory leaks */
    printf("queue tests passed\n");
    return 0;
}
