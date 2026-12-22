#include "algods/algo/searching.hpp"

#include <cstdio>
#include <vector>

/*
 * Deliberately not <cassert>'s assert: a Release build defines NDEBUG and compiles
 * the assertions away entirely, which would turn these tests into an empty run.
 * So we define our own CHECK, which prints the location and returns 1 on failure.
 */
#define CHECK(cond)                                                                  \
    do {                                                                             \
        if (!(cond)) {                                                               \
            std::fprintf(stderr, "CHECK failed: %s (%s:%d)\n", #cond, __FILE__, __LINE__); \
            return 1;                                                                \
        }                                                                            \
    } while (0)

/*
 * One table of cases, checked against all three functions. The very same cases are used
 * by the Python, C, Rust, TypeScript and C# suites.
 */
struct Case {
    std::vector<int> a;
    int target;
    int expected;
};

int main() {
    // region usage
    /* Binary search is only allowed to touch data that is already sorted ascending. */
    const std::vector<int> a = {1, 3, 5, 7, 9, 11};

    /* linear_search looks at every element, so it does not care about the order. */
    int first = algods::linear_search(a, 7);

    /* binary_search halves the candidate range each step: 6 elements need at most 3. */
    int second = algods::binary_search(a, 7);
    int missing = algods::binary_search(a, 4);

    /* The recursive version gives exactly the same answers. */
    int third = algods::binary_search_recursive(a, 7);
    // endregion usage

    CHECK(first == 3);
    CHECK(second == 3);
    CHECK(missing == -1);
    CHECK(third == 3);

    const std::vector<Case> cases = {
        {{1, 3, 5, 7, 9, 11}, 1, 0},  /* present at the first position */
        {{1, 3, 5, 7, 9, 11}, 11, 5}, /* present at the last position */
        {{1, 3, 5, 7, 9, 11}, 7, 3},  /* present in the middle */
        {{1, 3, 5, 7, 9, 11}, 0, -1}, /* absent and smaller than everything */
        {{1, 3, 5, 7, 9, 11}, 99, -1},/* absent and larger than everything */
        {{1, 3, 5, 7, 9, 11}, 4, -1}, /* absent, between two present values */
        {{}, 7, -1},                  /* empty input */
        {{42}, 42, 0},                /* single element, hit */
        {{42}, 7, -1},                /* single element, miss */
    };
    for (const Case &c : cases) {
        CHECK(algods::linear_search(c.a, c.target) == c.expected);
        CHECK(algods::binary_search(c.a, c.target) == c.expected);
        CHECK(algods::binary_search_recursive(c.a, c.target) == c.expected);
    }

    /* linear_search makes no ordering assumption, so an unsorted vector is fine. */
    const std::vector<int> unsorted = {5, 1, 4, 2, 3};
    CHECK(algods::linear_search(unsorted, 2) == 3);

    /*
     * The headline caveat: binary search on unsorted data returns a wrong answer and says
     * nothing about it. It discards half of the vector on every comparison, which is only
     * sound when the vector is sorted; here it walks straight past the 2 at index 3.
     * The exact wrong answer is not a contract - the point is that nothing complains.
     */
    CHECK(algods::binary_search(unsorted, 2) == -1);

    /* With duplicates binary search promises *an* index holding the target, not the first. */
    const std::vector<int> dup = {1, 2, 2, 2, 2, 3};
    int hit = algods::binary_search(dup, 2);
    CHECK(hit != -1);
    CHECK(dup[static_cast<std::size_t>(hit)] == 2);

    /*
     * A few thousand elements, so an off-by-one or an overflow shows up immediately.
     * Only the two binary searches run here: linear_search once per element would be
     * O(n^2) and would dominate the whole test run.
     */
    std::vector<int> big(4096);
    for (std::size_t i = 0; i < big.size(); i++) {
        big[i] = static_cast<int>(i) * 2;
    }
    for (std::size_t i = 0; i < big.size(); i++) {
        CHECK(algods::binary_search(big, big[i]) == static_cast<int>(i));
        CHECK(algods::binary_search_recursive(big, big[i]) == static_cast<int>(i));
    }
    /* Values that are not there: every odd number falls between two present values, and
       4096 * 2 is just past the end. */
    for (int odd = 1; odd < 4096 * 2; odd += 2) {
        CHECK(algods::binary_search(big, odd) == -1);
    }
    CHECK(algods::binary_search(big, 4096 * 2) == -1);

    std::printf("searching tests passed\n");
    return 0;
}
