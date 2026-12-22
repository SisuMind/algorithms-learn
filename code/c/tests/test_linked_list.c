#include "algods/ds/linked_list.h"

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
    LinkedList list;
    linked_list_init(&list);

    // region usage
    /* Insert at the front three times. The head always points at the newest node, so the list reads 3 -> 2 -> 1. */
    linked_list_push_front(&list, 1);
    linked_list_push_front(&list, 2);
    linked_list_push_front(&list, 3);

    /* Pop the head node: v gets 3 and the list is left as 2 -> 1. */
    int v;
    linked_list_pop_front(&list, &v);

    /* Reverse in place: 2 -> 1 becomes 1 -> 2. */
    linked_list_reverse(&list);
    // endregion usage

    CHECK(v == 3);
    CHECK(linked_list_len(&list) == 2);
    CHECK(linked_list_find(&list, 1) == 0);
    CHECK(linked_list_find(&list, 2) == 1);
    CHECK(linked_list_find(&list, 99) == -1); /* not found returns -1 */

    CHECK(linked_list_pop_front(&list, &v));
    CHECK(v == 1);
    CHECK(linked_list_pop_front(&list, &v));
    CHECK(v == 2);
    CHECK(linked_list_is_empty(&list));
    CHECK(!linked_list_pop_front(&list, &v)); /* popping an empty list must return false */

    /* Reversing an empty list and a one-node list should both be safe no-ops. */
    linked_list_reverse(&list);
    CHECK(linked_list_is_empty(&list));

    linked_list_push_front(&list, 7);
    linked_list_reverse(&list);
    CHECK(linked_list_len(&list) == 1);
    CHECK(linked_list_find(&list, 7) == 0);

    /* A long list: inserting at the front gives 99..0, and after reversing it has to be exactly 0..99. */
    linked_list_free(&list);
    linked_list_init(&list);
    for (int i = 0; i < 100; i++) {
        CHECK(linked_list_push_front(&list, i));
    }
    CHECK(linked_list_len(&list) == 100);
    linked_list_reverse(&list);
    for (int i = 0; i < 100; i++) {
        CHECK(linked_list_pop_front(&list, &v));
        CHECK(v == i);
    }
    CHECK(linked_list_is_empty(&list));

    linked_list_free(&list); /* frees the nodes one by one; forget it and the memory leaks */
    printf("linked_list tests passed\n");
    return 0;
}
