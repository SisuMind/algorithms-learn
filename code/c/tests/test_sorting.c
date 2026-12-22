#include "algods/algo/sorting.h"

#include <stdio.h>

/* Not <assert.h>: Release builds define NDEBUG and compile assertions away. */
#define CHECK(cond)                                                              \
    do {                                                                         \
        if (!(cond)) {                                                           \
            fprintf(stderr, "CHECK failed: %s (%s:%d)\n", #cond, __FILE__, __LINE__); \
            return 1;                                                            \
        }                                                                        \
    } while (0)

static int same(const int *a, const int *b, size_t n) {
    for (size_t i = 0; i < n; ++i) {
        if (a[i] != b[i]) {
            return 0;
        }
    }
    return 1;
}

int main(void) {
    // region usage
    int a[] = {5, 2, 9, 1, 5, 6};
    size_t n = sizeof(a) / sizeof(a[0]);

    insertion_sort(a, n); /* ascending, in place */

    int b[] = {5, 2, 9, 1, 5, 6};
    selection_sort(b, n);

    int c[] = {5, 2, 9, 1, 5, 6};
    CHECK(merge_sort(c, n)); /* returns false only if scratch allocation fails */
    // endregion usage

    const int expected[] = {1, 2, 5, 5, 6, 9};
    CHECK(same(a, expected, n));
    CHECK(same(b, expected, n));
    CHECK(same(c, expected, n));

    /* Empty and single-element arrays are accepted and do nothing. */
    insertion_sort(NULL, 0);
    selection_sort(NULL, 0);
    CHECK(merge_sort(NULL, 0));
    int one[] = {42};
    insertion_sort(one, 1);
    selection_sort(one, 1);
    CHECK(merge_sort(one, 1));
    CHECK(one[0] == 42);

    /* Already sorted, reverse sorted, and all equal. */
    int asc[] = {1, 2, 3, 4, 5};
    int desc[] = {5, 4, 3, 2, 1};
    int equal[] = {7, 7, 7, 7};
    const int asc_expected[] = {1, 2, 3, 4, 5};
    const int equal_expected[] = {7, 7, 7, 7};
    insertion_sort(asc, 5);
    CHECK(same(asc, asc_expected, 5));
    selection_sort(desc, 5);
    CHECK(same(desc, asc_expected, 5));
    CHECK(merge_sort(equal, 4));
    CHECK(same(equal, equal_expected, 4));

    /* Stability is invisible here: these functions sort plain ints, and two
       equal ints are indistinguishable once moved. That is why the C++ and
       TypeScript versions expose a comparator/key overload and test stability
       over records. What we CAN check in C is that duplicates are preserved —
       five equal values must still be five equal values after sorting. */
    int dup[] = {3, 1, 3, 2, 1, 3, 2, 1};
    CHECK(merge_sort(dup, 8));
    const int dup_expected[] = {1, 1, 1, 2, 2, 3, 3, 3};
    CHECK(same(dup, dup_expected, 8));

    /* A larger input catches a broken merge or a wrong boundary. */
    int big[300];
    for (int i = 0; i < 300; ++i) {
        big[i] = 300 - i;
    }
    CHECK(merge_sort(big, 300));
    for (int i = 0; i < 300; ++i) {
        CHECK(big[i] == i + 1);
    }

    printf("sorting tests passed\n");
    return 0;
}
