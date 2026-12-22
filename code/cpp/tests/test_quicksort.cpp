#include "algods/algo/quicksort.hpp"

#include <algorithm>
#include <cstddef>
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

namespace {

/* True when the vector is in ascending order. */
bool is_sorted(const std::vector<int> &v) {
    for (std::size_t i = 1; i < v.size(); ++i) {
        if (v[i - 1] > v[i]) {
            return false;
        }
    }
    return true;
}

} // namespace

int main() {
    // region usage
    /* The vector is sorted in place: nothing comes back, so we check the very vector
       we passed in. */
    std::vector<int> a{5, 2, 8, 1, 9, 3};
    algods::quicksort(a);
    CHECK(a == (std::vector<int>{1, 2, 3, 5, 8, 9}));

    /* partition is the whole algorithm in one step. Here it splits [0..4] around the
       pivot 3, which is the last element of that range. */
    std::vector<int> b{5, 2, 8, 1, 3};
    const std::size_t p = algods::partition(b, 0, 4);
    CHECK(p == 2);      // the pivot came to rest at index 2
    CHECK(b[p] == 3);   // and that element is the pivot itself
    for (std::size_t i = 0; i < p; ++i) {
        CHECK(b[i] <= 3); // everything on its left is <= 3
    }
    for (std::size_t i = p + 1; i < 5; ++i) {
        CHECK(b[i] > 3);  // everything on its right is > 3
    }
    // endregion usage

    /* An empty vector must be accepted. size() - 1 would wrap around to SIZE_MAX here,
       so this is exactly the case a missing early return would blow up on. */
    std::vector<int> empty;
    algods::quicksort(empty);
    CHECK(empty.empty());

    /* A single element is already sorted. */
    std::vector<int> one{42};
    algods::quicksort(one);
    CHECK(one == (std::vector<int>{42}));

    /* Already sorted: the worst case for a last-element pivot, every split is 0 / n-1. */
    std::vector<int> asc{1, 2, 3, 4, 5, 6, 7, 8};
    algods::quicksort(asc);
    CHECK(is_sorted(asc));
    CHECK(asc.front() == 1 && asc.back() == 8);

    /* Reverse sorted: the other worst case. */
    std::vector<int> desc{8, 7, 6, 5, 4, 3, 2, 1};
    algods::quicksort(desc);
    CHECK(is_sorted(desc));
    CHECK(desc.front() == 1 && desc.back() == 8);

    /* Many equal elements make Lomuto degenerate to n-1 / 0 every time. */
    std::vector<int> same(12, 7);
    algods::quicksort(same);
    CHECK(same == std::vector<int>(12, 7));

    /* Duplicates must end up adjacent, and no element may be lost. */
    std::vector<int> dup{3, 1, 3, 2, 1, 3, 2, 1};
    algods::quicksort(dup);
    CHECK(dup == (std::vector<int>{1, 1, 1, 2, 2, 3, 3, 3}));

    /* A few hundred elements: big enough that a wrong partition actually shows up.
       std::sort is used only as an independent reference for the expected order. */
    const std::size_t n = 400;
    std::vector<int> big(n);
    for (std::size_t i = 0; i < n; ++i) {
        big[i] = static_cast<int>((i * 173 + 29) % n); /* a stride coprime with n visits every index once */
    }
    std::vector<int> ref = big;
    std::sort(ref.begin(), ref.end());
    algods::quicksort(big);
    CHECK(big == ref);

    /* The index partition returns must already hold the value that belongs there in the
       fully sorted vector. */
    std::vector<int> c{9, 4, 7, 1, 8, 2, 6, 3, 5};
    std::vector<int> c_ref = c;
    std::sort(c_ref.begin(), c_ref.end());
    const std::size_t q = algods::partition(c, 0, c.size() - 1);
    CHECK(c[q] == c_ref[q]);
    for (std::size_t i = 0; i < q; ++i) {
        CHECK(c[i] <= c[q]);
    }
    for (std::size_t i = q + 1; i < c.size(); ++i) {
        CHECK(c[i] > c[q]);
    }

    /* partition on a sub-range must leave the elements outside it untouched. */
    std::vector<int> d{100, 5, 2, 8, 1, 3, 200};
    const std::size_t r = algods::partition(d, 1, 5);
    CHECK(r >= 1 && r <= 5);
    CHECK(d[0] == 100);
    CHECK(d[6] == 200);
    for (std::size_t i = 1; i < r; ++i) {
        CHECK(d[i] <= d[r]);
    }
    for (std::size_t i = r + 1; i < 6; ++i) {
        CHECK(d[i] > d[r]);
    }

    std::printf("quicksort tests passed\n");
    return 0;
}
