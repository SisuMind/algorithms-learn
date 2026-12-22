#include "algods/ds/struct.hpp"

#include <cstdio>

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

int main() {
    // region usage
    /* Aggregate initialisation: the values are matched to the fields in declaration order. */
    algods::Rectangle r{3, 4};

    int a = r.area();      // 3 * 4 = 12
    int p = r.perimeter(); // 2 * (3 + 4) = 14

    /* is_square compares the two fields with each other. */
    bool square = r.is_square();               // false
    algods::Rectangle unit{5, 5};
    bool unit_square = unit.is_square();       // true

    /* scaled returns a NEW rectangle by value; r itself is untouched. */
    algods::Rectangle bigger = r.scaled(2);    // 6 x 8

    /* equals compares field by field, so the order of the two fields matters. */
    algods::Rectangle same{3, 4};
    algods::Rectangle swapped{4, 3};
    bool eq_same = r.equals(same);             // true
    bool eq_swapped = r.equals(swapped);       // false
    // endregion usage

    CHECK(a == 12);
    CHECK(p == 14);
    CHECK(!square);
    CHECK(unit_square);
    CHECK(bigger.width == 6 && bigger.height == 8);
    CHECK(r.width == 3 && r.height == 4); /* scaled must not mutate the original */
    CHECK(eq_same);
    CHECK(!eq_swapped);
    CHECK(bigger.area() == 48);

    /* Zero is a legal side length; the arithmetic must still hold. */
    algods::Rectangle flat{0, 7};
    CHECK(flat.area() == 0);
    CHECK(flat.perimeter() == 14);
    CHECK(!flat.is_square());

    /* Scaling by zero collapses both sides without touching the original. */
    algods::Rectangle collapsed = r.scaled(0);
    CHECK(collapsed.width == 0 && collapsed.height == 0);
    CHECK(r.equals(same));

    /*
     * Assignment copies the whole struct: b is an independent object, so
     * writing to b cannot be seen through r. The opposite of what happens with
     * a Python or TypeScript class, where the assignment copies a reference.
     */
    algods::Rectangle b = r;
    b.width = 10;
    CHECK(r.width == 3);

    /* Default construction uses the default member initialisers, not garbage. */
    algods::Rectangle zero{};
    CHECK(zero.width == 0 && zero.height == 0);
    CHECK(zero.is_square());

    std::printf("struct tests passed\n");
    return 0;
}
