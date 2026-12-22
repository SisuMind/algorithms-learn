#include "algods/algo/recursion.h"

#include <stdio.h>

/* Not <assert.h>: Release builds define NDEBUG and compile assertions away. */
#define CHECK(cond)                                                              \
    do {                                                                         \
        if (!(cond)) {                                                           \
            fprintf(stderr, "CHECK failed: %s (%s:%d)\n", #cond, __FILE__, __LINE__); \
            return 1;                                                            \
        }                                                                        \
    } while (0)

int main(void) {
    long v;

    // region usage
    /* Every fallible function writes through an out-parameter and returns bool. */
    CHECK(factorial(5, &v));
    CHECK(v == 120);

    CHECK(fibonacci(10, &v));
    CHECK(v == 55);

    CHECK(fibonacci_memo(10, &v));
    CHECK(v == 55);

    CHECK(power(2, 10, &v));
    CHECK(v == 1024);

    int values[] = {1, 2, 3, 4};
    CHECK(sum_list(values, 4) == 10);
    // endregion usage

    /* Base cases. */
    CHECK(factorial(0, &v) && v == 1);
    CHECK(fibonacci(0, &v) && v == 0);
    CHECK(fibonacci(1, &v) && v == 1);
    CHECK(fibonacci_memo(0, &v) && v == 0);
    CHECK(power(7, 0, &v) && v == 1);
    CHECK(sum_list(NULL, 0) == 0);

    /* Invalid input must be rejected, never recursed into. */
    CHECK(!factorial(-1, &v));
    CHECK(!fibonacci(-1, &v));
    CHECK(!fibonacci_memo(-1, &v));
    CHECK(!power(2, -1, &v));

    /* Naive and memoised versions must agree over a range where the naive one
       is still fast — no timing, just equality. */
    for (int n = 0; n <= 20; ++n) {
        long naive, memo;
        CHECK(fibonacci(n, &naive));
        CHECK(fibonacci_memo(n, &memo));
        CHECK(naive == memo);
    }

    printf("recursion tests passed\n");
    return 0;
}
