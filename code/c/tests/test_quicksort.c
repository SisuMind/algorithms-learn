#include "algods/algo/quicksort.h"

#include <stdio.h>
#include <stdlib.h> /* qsort, used only as an independent reference for the expected order */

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

#define N 400

/* Reference comparator for qsort. We only ever sort ints, so the cast is safe. */
static int cmp_int(const void *x, const void *y) {
    int a = *(const int *)x;
    int b = *(const int *)y;
    return (a > b) - (a < b);
}

/* True when a[0..n-1] is in ascending order. */
static int is_sorted(const int *a, size_t n) {
    for (size_t i = 1; i < n; i++) {
        if (a[i - 1] > a[i]) {
            return 0;
        }
    }
    return 1;
}

int main(void) {
    // region usage
    /* The array is sorted in place: no new array comes back, so we check the very
       array we passed in. */
    int a[] = {5, 2, 8, 1, 9, 3};
    size_t n = sizeof(a) / sizeof(a[0]);
    quicksort(a, n);
    CHECK(a[0] == 1 && a[1] == 2 && a[2] == 3 && a[3] == 5 && a[4] == 8 && a[5] == 9);

    /* partition is the whole algorithm in one step. Here it splits [0..4] around the
       pivot 3, which is the last element of that range. */
    int b[] = {5, 2, 8, 1, 3};
    size_t p = quicksort_partition(b, 0, 4);
    CHECK(p == 2);     /* the pivot came to rest at index 2 */
    CHECK(b[p] == 3);  /* and that element is the pivot itself */
    /* everything on its left is <= 3, everything on its right is > 3 */
    for (size_t i = 0; i < p; i++) {
        CHECK(b[i] <= 3);
    }
    for (size_t i = p + 1; i < 5; i++) {
        CHECK(b[i] > 3);
    }
    // endregion usage

    /* An empty array must be accepted. n - 1 would wrap around to SIZE_MAX here, so this
       is exactly the case a missing early return would blow up on. */
    quicksort(NULL, 0);

    /* A single element is already sorted. */
    int one[] = {42};
    quicksort(one, 1);
    CHECK(one[0] == 42);

    /* Already sorted: the worst case for a last-element pivot, every split is 0 / n-1. */
    int asc[] = {1, 2, 3, 4, 5, 6, 7, 8};
    quicksort(asc, 8);
    CHECK(is_sorted(asc, 8));
    CHECK(asc[0] == 1 && asc[7] == 8);

    /* Reverse sorted: the other worst case. */
    int desc[] = {8, 7, 6, 5, 4, 3, 2, 1};
    quicksort(desc, 8);
    CHECK(is_sorted(desc, 8));
    CHECK(desc[0] == 1 && desc[7] == 8);

    /* Many equal elements make Lomuto degenerate to n-1 / 0 every time. */
    int same[12];
    for (int i = 0; i < 12; i++) {
        same[i] = 7;
    }
    quicksort(same, 12);
    for (int i = 0; i < 12; i++) {
        CHECK(same[i] == 7);
    }

    /* Duplicates must end up adjacent, and no element may be lost. */
    int dup[] = {3, 1, 3, 2, 1, 3, 2, 1};
    quicksort(dup, 8);
    int dup_expected[] = {1, 1, 1, 2, 2, 3, 3, 3};
    for (int i = 0; i < 8; i++) {
        CHECK(dup[i] == dup_expected[i]);
    }

    /* A few hundred elements: big enough that a wrong partition actually shows up. */
    int big[N];
    int ref[N];
    for (int i = 0; i < N; i++) {
        big[i] = (i * 173 + 29) % N; /* a stride coprime with N visits every index once */
        ref[i] = big[i];
    }
    qsort(ref, N, sizeof(int), cmp_int); /* independent reference order */
    quicksort(big, N);
    for (int i = 0; i < N; i++) {
        CHECK(big[i] == ref[i]);
    }

    /* The index partition returns must already hold the value that belongs there in the
       fully sorted array. */
    int c[] = {9, 4, 7, 1, 8, 2, 6, 3, 5};
    int c_ref[] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    size_t q = quicksort_partition(c, 0, 8);
    CHECK(c[q] == c_ref[q]);
    for (size_t i = 0; i < q; i++) {
        CHECK(c[i] <= c[q]);
    }
    for (size_t i = q + 1; i < 9; i++) {
        CHECK(c[i] > c[q]);
    }

    /* partition on a sub-range must leave the elements outside it untouched. */
    int d[] = {100, 5, 2, 8, 1, 3, 200};
    size_t r = quicksort_partition(d, 1, 5);
    CHECK(r >= 1 && r <= 5);
    CHECK(d[0] == 100);
    CHECK(d[6] == 200);
    for (size_t i = 1; i < r; i++) {
        CHECK(d[i] <= d[r]);
    }
    for (size_t i = r + 1; i < 6; i++) {
        CHECK(d[i] > d[r]);
    }

    printf("quicksort tests passed\n");
    return 0;
}
