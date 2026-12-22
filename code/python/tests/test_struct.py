"""Usage examples and tests for Rectangle.

A struct is judged by two things: do the operations compute the right numbers,
and does `scaled` leave the original alone.
"""

from algods.ds.struct import Rectangle


def test_operations() -> None:
    # region usage
    # One value carrying two named fields: no positional guesswork about which
    # int is the width and which is the height.
    r = Rectangle(3, 4)

    # area / perimeter are plain arithmetic on the two fields.
    assert r.area() == 12  # 3 * 4
    assert r.perimeter() == 14  # 2 * (3 + 4)

    # is_square compares the two fields with each other.
    assert not r.is_square()
    assert Rectangle(5, 5).is_square()

    # scaled returns a NEW rectangle. The original must stay 3 x 4 — this is the
    # single most important guarantee on this page.
    bigger = r.scaled(2)
    assert (bigger.width, bigger.height) == (6, 8)
    assert (r.width, r.height) == (3, 4)

    # equals compares field by field, so the order of the two fields matters.
    assert r.equals(Rectangle(3, 4))
    assert not r.equals(Rectangle(4, 3))
    # endregion usage


def test_degenerate_rectangles() -> None:
    """Zero is a legal side length; the arithmetic must still hold."""
    flat = Rectangle(0, 7)
    assert flat.area() == 0
    assert flat.perimeter() == 14
    assert not flat.is_square()

    # Scaling by zero collapses both sides to zero without touching the original.
    r = Rectangle(3, 4)
    assert r.scaled(0).equals(Rectangle(0, 0))
    assert r.equals(Rectangle(3, 4))


def test_equals_is_not_identity() -> None:
    """Two separately built rectangles with the same fields must compare equal."""
    a = Rectangle(3, 4)
    b = Rectangle(3, 4)
    assert a is not b  # different objects ...
    assert a.equals(b)  # ... but equal field by field

    # @dataclass also generates __eq__, so == agrees with equals().
    assert a == b


def test_assignment_copies_the_reference() -> None:
    """Python objects are references: `b = a` does not copy the rectangle.

    This is the opposite of C, C++ and Rust, where a plain assignment copies the
    whole struct. If you want an independent copy here you have to ask for one.
    """
    a = Rectangle(3, 4)
    b = a
    b.width = 10
    assert a.width == 10  # the same object is seen through both names
    assert a is b

    # Asking for a copy really does give you a separate object.
    c = Rectangle(a.width, a.height)
    c.width = 1
    assert a.width == 10
