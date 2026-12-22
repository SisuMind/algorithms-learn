#include "algods/ds/tree.h"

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
    Tree t;
    tree_init(&t);

    // region usage
    /* Insert in a deliberately scrambled order. The tree rearranges them into its
       own shape; the sorted order only shows up when we walk it. */
    tree_insert(&t, 5);
    tree_insert(&t, 2);
    tree_insert(&t, 8);
    tree_insert(&t, 1);
    tree_insert(&t, 9);

    /* C cannot return a growable array, so the caller sizes the buffer from
       tree_size and the function reports how many values it wrote. */
    int values[5];
    size_t n = tree_in_order(&t, values, 5); /* n is 5, values is 1 2 5 8 9 */

    /* find uses the invariant to discard half the tree at every step. */
    bool present = tree_find(&t, 8); /* true */
    bool absent = tree_find(&t, 7);  /* false */

    /* C has no way to carry a value out alongside the return value: the function
       reports success or failure with bool and brings the result back through a
       pointer parameter. */
    int lo;
    int hi;
    tree_min(&t, &lo); /* lo is 1 */
    tree_max(&t, &hi); /* hi is 9 */
    // endregion usage

    CHECK(n == 5);
    CHECK(values[0] == 1 && values[1] == 2 && values[2] == 5 && values[3] == 8 && values[4] == 9);
    CHECK(present);
    CHECK(!absent);
    CHECK(lo == 1);
    CHECK(hi == 9);
    CHECK(tree_height(&t) == 2);
    CHECK(tree_size(&t) == 5);
    CHECK(!tree_is_empty(&t));

    /* Inserting a value that is already present must not change the tree. */
    CHECK(tree_insert(&t, 5));
    CHECK(tree_size(&t) == 5);

    /* An operation on an empty tree must return false and must not scribble on *out. */
    Tree empty;
    tree_init(&empty);
    CHECK(tree_is_empty(&empty));
    CHECK(tree_size(&empty) == 0);
    CHECK(tree_height(&empty) == -1); /* -1, not 0: a single node has height 0 */
    CHECK(!tree_find(&empty, 1));
    CHECK(!tree_min(&empty, &lo));
    CHECK(!tree_max(&empty, &hi));
    CHECK(tree_in_order(&empty, values, 5) == 0);
    tree_free(&empty);

    /*
     * The caveat that motivates balanced trees: already-sorted input makes every
     * new value the largest so far, so each one hangs off the right child of the
     * previous. The tree degenerates into a linked list and every O(h) operation
     * quietly becomes O(n).
     */
    Tree chain;
    tree_init(&chain);
    for (int i = 1; i <= 10; i++) {
        CHECK(tree_insert(&chain, i));
    }
    CHECK(tree_height(&chain) == 9); /* 10 nodes in one chain is 9 edges */
    CHECK(tree_size(&chain) == 10);

    int sorted[10];
    CHECK(tree_in_order(&chain, sorted, 10) == 10);
    for (int i = 0; i < 10; i++) {
        CHECK(sorted[i] == i + 1);
    }
    tree_free(&chain); /* forget this line and every node leaks */

    tree_free(&t);
    printf("tree tests passed\n");
    return 0;
}
