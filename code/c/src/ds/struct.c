#include "algods/ds/struct.h"

/*
 * Nothing here allocates, so there is no malloc/free pair and nothing that can
 * fail. That is why none of these functions returns bool for "did it work" —
 * there is no failure mode to report.
 */

// region core
int rect_area(const Rectangle *r) {
    /* r->width is shorthand for (*r).width: read the field through the pointer. */
    return r->width * r->height;
}

int rect_perimeter(const Rectangle *r) {
    /* The parentheses matter: 2 * r->width + r->height would count the height only once. */
    return 2 * (r->width + r->height);
}

bool rect_is_square(const Rectangle *r) {
    /*
     * Comparing the two fields is better than storing an "is_square" flag: a
     * flag has to be recomputed on every mutation and a stale flag is a classic
     * source of wrong answers.
     */
    return r->width == r->height;
}

Rectangle rect_scaled(const Rectangle *r, int factor) {
    /*
     * We deliberately build a new struct and return it by value rather than
     * writing r->width *= factor. The parameter is const, so the compiler would
     * reject the mutating version anyway — which is exactly the guarantee we
     * want: a caller holding this rectangle keeps their own copy intact.
     *
     * Designated initialisers name the fields, so adding a third field later
     * cannot silently shift the arguments into the wrong slots.
     */
    Rectangle out = {.width = r->width * factor, .height = r->height * factor};
    return out;
}

bool rect_equals(const Rectangle *a, const Rectangle *b) {
    /*
     * Never compare structs with memcmp: padding bytes hold indeterminate
     * values, so two structs with identical fields can differ byte for byte.
     * Compare the fields one by one instead.
     */
    return a->width == b->width && a->height == b->height;
}
// endregion core
