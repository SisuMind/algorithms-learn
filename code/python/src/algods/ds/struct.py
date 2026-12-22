"""Struct: a composite type that bundles several fields into a single value.

A struct is the simplest way to say "these pieces of data belong together".
A rectangle has a width and a height; instead of passing two loose ints around
and hoping nobody swaps them, we declare one type that carries both.

Two ideas matter more than the arithmetic here:

1. The fields are *named*, so `r.width` reads far better than `coords[0]`.
2. Whether a struct behaves like a value or like a reference differs per language.
   In Python a struct built with a class is a reference: `b = a` copies the
   handle, not the object, so both names point at the same rectangle.
"""

# Defer evaluation of type annotations (PEP 563). This way methods inside the class can write
# Rectangle directly instead of the string form "Rectangle".
from __future__ import annotations

# dataclass is the standard-library decorator that turns a plain class into a
# "data-carrying" class: it writes __init__ and __repr__ for us from the fields.
from dataclasses import dataclass


# region type
@dataclass(slots=True)
class Rectangle:
    """A rectangle: two integer fields, width and height.

    Why @dataclass? Writing __init__ by hand for every field is boilerplate, and
    forgetting to add a new field to __init__ is a classic silent bug. @dataclass
    reads the field declarations below and generates __init__(self, width, height)
    for us, so the two can never drift apart.

    Why slots=True? By default every Python object carries a per-instance
    dictionary (__dict__) that maps attribute names to values, which costs memory
    and lets you invent typos like r.widht at runtime. slots=True replaces that
    dictionary with a fixed set of slots, so the fields are faster, smaller, and
    a misspelled attribute raises AttributeError instead of silently working.
    """

    width: int
    height: int


# endregion type

    # region core
    def area(self) -> int:
        """Area: width * height. O(1) — two field reads and one multiplication.

        Reading a field is a dictionary (or slot) lookup, which does not grow with
        anything, so every operation on this type is constant time.
        """
        return self.width * self.height

    def perimeter(self) -> int:
        """Perimeter: 2 * (width + height). O(1).

        The parentheses are not decoration: 2 * width + height would add height
        only once, which is the perimeter of an L-shape, not a rectangle.
        """
        return 2 * (self.width + self.height)

    def is_square(self) -> bool:
        """Whether the two sides are equal. O(1).

        This compares the two fields *with each other*, not with a stored flag.
        A stored "is_square" field would have to be kept in sync with width and
        height on every mutation, and stale flags are a very common bug.
        """
        return self.width == self.height

    def scaled(self, factor: int) -> Rectangle:
        """Return a new rectangle with both sides multiplied by factor. O(1).

        This must NOT mutate self. We build a brand-new Rectangle instead of
        writing self.width *= factor, because a caller that holds another name
        for the same object (Python objects are references) would silently see
        its own rectangle change underneath it.
        """
        return Rectangle(self.width * factor, self.height * factor)

    def equals(self, other: Rectangle) -> bool:
        """Field-wise equality: same width and same height. O(1).

        We write the comparison out by hand instead of relying on `self == other`.
        A plain class with no __eq__ falls back to identity ("is it literally the
        same object?"), so two distinct 3x4 rectangles would compare unequal —
        which surprises almost everyone. @dataclass does generate an __eq__ that
        compares fields, but spelling the rule out makes the contract explicit
        and keeps this method identical across all six languages.
        """
        return self.width == other.width and self.height == other.height

    # endregion core
