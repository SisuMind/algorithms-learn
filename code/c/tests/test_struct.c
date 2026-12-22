#include "algods/ds/struct.h"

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

/*
 * A struct whose fields need padding. "tag" is 1 byte, but "width" must start
 * at an address that is a multiple of 4, so the compiler silently inserts 3
 * filler bytes after tag. Never assume sizeof equals the sum of the fields.
 */
struct Padded {
    char tag;
    int width;
    int height;
};

int main(void) {
    // region usage
    /* Brace initialisation lists the fields in declaration order: width then height. */
    Rectangle r = {3, 4};

    /* The operations take a pointer, so we pass the address of r. */
    int a = rect_area(&r);      /* 3 * 4 = 12 */
    int p = rect_perimeter(&r); /* 2 * (3 + 4) = 14 */

    /* is_square compares the two fields with each other. */
    bool square = rect_is_square(&r);          /* false */
    Rectangle unit = {5, 5};
    bool unit_square = rect_is_square(&unit);   /* true */

    /* scaled returns a new struct by value; r itself is untouched. */
    Rectangle bigger = rect_scaled(&r, 2);      /* 6 x 8 */

    /* equals compares field by field, so the order of the two fields matters. */
    Rectangle same = {3, 4};
    Rectangle swapped = {4, 3};
    bool eq_same = rect_equals(&r, &same);      /* true */
    bool eq_swapped = rect_equals(&r, &swapped); /* false */
    // endregion usage

    CHECK(a == 12);
    CHECK(p == 14);
    CHECK(!square);
    CHECK(unit_square);
    CHECK(bigger.width == 6 && bigger.height == 8);
    CHECK(r.width == 3 && r.height == 4); /* scaled must not mutate the original */
    CHECK(eq_same);
    CHECK(!eq_swapped);
    CHECK(rect_area(&bigger) == 48);

    /* Zero is a legal side length; the arithmetic must still hold. */
    Rectangle flat = {0, 7};
    CHECK(rect_area(&flat) == 0);
    CHECK(rect_perimeter(&flat) == 14);
    CHECK(!rect_is_square(&flat));

    /* Scaling by zero collapses both sides without touching the original. */
    Rectangle collapsed = rect_scaled(&r, 0);
    CHECK(collapsed.width == 0 && collapsed.height == 0);
    CHECK(rect_equals(&r, &same));

    /*
     * Assignment copies the whole struct: b is an independent object, so
     * writing to b cannot be seen through a. This is the opposite of Python,
     * TypeScript and C# classes, where the assignment would copy a reference.
     */
    Rectangle b = r;
    b.width = 10;
    CHECK(r.width == 3);

    /*
     * Layout facts. Two ints need no padding, so sizeof(Rectangle) is exactly
     * twice sizeof(int) and height starts right after width.
     */
    CHECK(sizeof(Rectangle) == 2 * sizeof(int));
    CHECK(offsetof(Rectangle, width) == 0);
    CHECK(offsetof(Rectangle, height) == sizeof(int));

    /* The padded struct is strictly larger than the raw sum of its fields. */
    CHECK(sizeof(struct Padded) > sizeof(char) + 2 * sizeof(int));
    CHECK(offsetof(struct Padded, width) == sizeof(int));

    printf("struct tests passed\n");
    return 0;
}
