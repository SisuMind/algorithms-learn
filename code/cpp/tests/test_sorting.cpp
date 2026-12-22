#include "algods/algo/sorting.hpp"

#include <cstdio>
#include <functional>
#include <utility>
#include <vector>

/* Not <cassert>: Release builds define NDEBUG and compile assertions away. */
#define CHECK(cond)                                                                  \
    do {                                                                             \
        if (!(cond)) {                                                               \
            std::fprintf(stderr, "CHECK failed: %s (%s:%d)\n", #cond, __FILE__, __LINE__); \
            return 1;                                                                \
        }                                                                            \
    } while (0)

int main() {
    // region usage
    std::vector<int> a{5, 2, 9, 1, 5, 6};

    algods::insertion_sort(a); /* ascending, in place */
    std::vector<int> b{5, 2, 9, 1, 5, 6};
    algods::selection_sort(b);

    std::vector<int> c{5, 2, 9, 1, 5, 6};
    algods::merge_sort(c);
    // endregion usage

    const std::vector<int> expected{1, 2, 5, 5, 6, 9};
    CHECK(a == expected);
    CHECK(b == expected);
    CHECK(c == expected);

    /* Edge cases. */
    std::vector<int> empty;
    algods::insertion_sort(empty);
    algods::selection_sort(empty);
    algods::merge_sort(empty);
    CHECK(empty.empty());

    std::vector<int> one{42};
    algods::merge_sort(one);
    CHECK(one[0] == 42);

    std::vector<int> desc{5, 4, 3, 2, 1};
    algods::insertion_sort(desc);
    CHECK((desc == std::vector<int>{1, 2, 3, 4, 5}));

    /* Stability: the *_by overloads sort records by their first field.
       Equal keys must keep the original order of their labels. */
    using Record = std::pair<int, int>;
    auto by_key = [](const Record &x, const Record &y) { return x.first < y.first; };

    /* Labels are deliberately NOT ascending within each key group, so a sort
       that ordered on the whole pair would fail this test. */
    std::vector<Record> records{{2, 30}, {1, 40}, {2, 10}, {1, 20}, {2, 50}};
    const std::vector<Record> stable{{1, 40}, {1, 20}, {2, 30}, {2, 10}, {2, 50}};

    auto r1 = records;
    algods::insertion_sort_by(r1, by_key);
    CHECK(r1 == stable);

    auto r2 = records;
    algods::merge_sort_by(r2, by_key);
    CHECK(r2 == stable);

    /* A larger input catches a broken merge or a wrong boundary. */
    std::vector<int> big;
    for (int i = 300; i > 0; --i) {
        big.push_back(i);
    }
    algods::merge_sort(big);
    for (int i = 0; i < 300; ++i) {
        CHECK(big[static_cast<std::size_t>(i)] == i + 1);
    }

    std::printf("sorting tests passed\n");
    return 0;
}
