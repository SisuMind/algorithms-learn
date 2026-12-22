#pragma once
/* #pragma once is the modern spelling; it does the same job as an include-guard
   macro: it guarantees this file is compiled only once. */

namespace algods {

// region type
/*
 * In C++ a struct is a class whose members are public by default. That is the
 * *only* difference from the keyword `class`, where members are private until
 * you say otherwise. Use struct for plain data bundles like this one and class
 * when you want to hide invariants behind an interface.
 *
 * The two `= 0` initialisers are default member initialisers: `Rectangle r;`
 * gives a 0 x 0 rectangle instead of uninitialised garbage. They do NOT stop
 * the type from being an aggregate, so brace initialisation still works:
 *
 *     Rectangle r{3, 4};   // aggregate initialisation, fields in order
 *     Rectangle r{};       // uses the default member initialisers
 *
 * No pointer members, so the compiler-generated copy constructor and copy
 * assignment are exactly right and we leave them alone.
 */
struct Rectangle {
    int width = 0;
    int height = 0;

    int area() const;
    int perimeter() const;
    bool is_square() const;
    Rectangle scaled(int factor) const;
    bool equals(const Rectangle &other) const;
};
// endregion type

// region core
/*
 * The definitions live outside the struct and are marked `inline`: this header
 * is included by many translation units, and without `inline` the linker would
 * see several definitions of the same function and refuse to link.
 *
 * Every method is `const` because none of them modifies the object. It is both
 * documentation and a compile-time check — a const method that tried to write
 * to width would not compile.
 */
inline int Rectangle::area() const {
    return width * height;
}

inline int Rectangle::perimeter() const {
    /* The parentheses matter: 2 * width + height would count the height only once. */
    return 2 * (width + height);
}

inline bool Rectangle::is_square() const {
    /* Compare the fields with each other rather than caching a flag that could go stale. */
    return width == height;
}

inline Rectangle Rectangle::scaled(int factor) const {
    /*
     * Build a fresh value instead of writing width *= factor. In C++ a struct
     * assignment copies the whole object, so the caller gets an independent
     * rectangle and `*this` is provably unchanged (the method is const).
     */
    return Rectangle{width * factor, height * factor};
}

inline bool Rectangle::equals(const Rectangle &other) const {
    /*
     * `const Rectangle &` is a reference: no copy is made, and const stops us
     * from modifying the argument by accident. C++20 could generate
     * operator== for us, but spelling the comparison out keeps the six
     * implementations of this page line-for-line comparable.
     */
    return width == other.width && height == other.height;
}
// endregion core

} // namespace algods
