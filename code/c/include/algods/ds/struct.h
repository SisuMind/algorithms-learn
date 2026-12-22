#ifndef ALGODS_DS_STRUCT_H
#define ALGODS_DS_STRUCT_H

/* Header guard: it stops the same header being #included twice, which would define everything twice. */
#include <stdbool.h>
#include <stddef.h>

// region type
/*
 * C has no classes, so a "struct" here is literally the language keyword: a
 * named bundle of fields laid out one after another in memory.
 *
 *   width:  bytes 0..3   (int is 4 bytes on every platform we care about)
 *   height: bytes 4..7
 *
 * Two things are worth noticing.
 *
 * 1. The struct holds no pointers and allocates nothing, so there is no
 *    init/free pair to remember: `Rectangle r = {3, 4};` is already usable.
 *
 * 2. The compiler is allowed to insert invisible *padding* bytes between and
 *    after fields so that every field starts at an address that is a multiple
 *    of its own alignment. Two ints give 8 bytes with no padding; swap one of
 *    them for a char and sizeof jumps to 12, not 9. Use offsetof to find out
 *    where a field really starts, and never hard-code the offsets.
 *
 * Assignment copies the whole struct byte for byte (value semantics): after
 * `Rectangle b = a;` the two are completely independent.
 */
typedef struct {
    int width;
    int height;
} Rectangle;

/* Area: width * height. Takes a const pointer so the function cannot modify the rectangle. */
int rect_area(const Rectangle *r);

/* Perimeter: 2 * (width + height). */
int rect_perimeter(const Rectangle *r);

/* Whether the two sides are equal. */
bool rect_is_square(const Rectangle *r);

/*
 * Scaled: returns a brand-new Rectangle by value.
 *
 * C returns small structs by value, which is cheap (two ints) and, more
 * importantly, makes it obvious that the caller now owns an independent copy.
 * The const on the parameter is the compile-time promise that the original is
 * never touched.
 */
Rectangle rect_scaled(const Rectangle *r, int factor);

/* Field-wise equality: same width and same height. C has no operator overloading, so this is a function. */
bool rect_equals(const Rectangle *a, const Rectangle *b);
// endregion type

#endif /* ALGODS_DS_STRUCT_H */
