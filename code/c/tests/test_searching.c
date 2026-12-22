#include "algods/algo/searching.h"

#include <stddef.h>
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

/* The shared sample array: sorted ascending, which is what binary search requires. */
static const int sorted[] = {1, 3, 5, 7, 9, 11};
static const int single[] = {42};

/*
 * One table of cases, checked against all three functions. The very same cases are used
 * by the Python, C++, Rust, TypeScript and C# suites, so the six implementations can be
 * presented as equivalent.
 */
typedef struct {
    const int *a;
    size_t n;
    int target;
    long expected;
} Case;

static const Case cases[] = {
    {sorted, 6, 1, 0},   /* present at the first position */
    {sorted, 6, 11, 5},  /* present at the last position */
    {sorted, 6, 7, 3},   /* present in the middle */
    {sorted, 6, 0, -1},  /* absent and smaller than everything */
    {sorted, 6, 99, -1}, /* absent and larger than everything */
    {sorted, 6, 4, -1},  /* absent, sitting between two present values */
    {sorted, 0, 7, -1},  /* empty input: n == 0, the array is never touched */
    {single, 1, 42, 0},  /* single element, hit */
    {single, 1, 7, -1},  /* single element, miss */
};

int main(void) {
    // region usage
    /* Binary search is only allowed to touch data that is already sorted ascending. */
    const int a[] = {1, 3, 5, 7, 9, 11};
    /* A C array does not carry its own length, so we compute it and pass it along. */
    size_t n = sizeof a / sizeof a[0];

    /* linear_search looks at every element, so it does not care about the order. */
    long first = linear_search(a, n, 7);

    /* binary_search halves the candidate range each step: 6 elements need at most 3. */
    long second = binary_search(a, n, 7);
    long missing = binary_search(a, n, 4);

    /* The recursive version gives exactly the same answers. */
    long third = binary_search_recursive(a, n, 7);
    // endregion usage

    CHECK(first == 3);
    CHECK(second == 3);
    CHECK(missing == -1);
    CHECK(third == 3);

    /* Every case, against all three functions. */
    size_t case_count = sizeof cases / sizeof cases[0];
    for (size_t i = 0; i < case_count; i++) {
        const Case *c = &cases[i];
        CHECK(linear_search(c->a, c->n, c->target) == c->expected);
        CHECK(binary_search(c->a, c->n, c->target) == c->expected);
        CHECK(binary_search_recursive(c->a, c->n, c->target) == c->expected);
    }

    /* linear_search makes no ordering assumption, so an unsorted array is fine. */
    const int unsorted[] = {5, 1, 4, 2, 3};
    CHECK(linear_search(unsorted, 5, 2) == 3);

    /*
     * The headline caveat: binary search on unsorted data returns a wrong answer and says
     * nothing about it. It discards half of the array on every comparison, which is only
     * sound when the array is sorted; here it walks straight past the 2 at index 3.
     * The exact wrong answer is not a contract - the point is that nothing complains.
     */
    CHECK(binary_search(unsorted, 5, 2) == -1);

    /* With duplicates binary search promises *an* index holding the target, not the first. */
    const int dup[] = {1, 2, 2, 2, 2, 3};
    long hit = binary_search(dup, 6, 2);
    CHECK(hit != -1);
    CHECK(dup[hit] == 2);

    /*
     * A few thousand elements, so an off-by-one or an overflow shows up immediately.
     * Only the two binary searches run here: linear_search once per element would be
     * O(n^2) and would dominate the whole test run.
     */
    static int big[4096];
    for (int i = 0; i < 4096; i++) {
        big[i] = i * 2;
    }
    for (int i = 0; i < 4096; i++) {
        CHECK(binary_search(big, 4096, big[i]) == i);
        CHECK(binary_search_recursive(big, 4096, big[i]) == i);
    }
    /* Values that are not there: every odd number falls between two present values, and
       4096 * 2 is just past the end. */
    for (int odd = 1; odd < 4096 * 2; odd += 2) {
        CHECK(binary_search(big, 4096, odd) == -1);
    }
    CHECK(binary_search(big, 4096, 4096 * 2) == -1);

    printf("searching tests passed\n");
    return 0;
}
