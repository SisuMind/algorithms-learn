---
chapter: "Chapter 1"
part: "Data structures · Linear foundations"
goal: "Understand how a struct bundles related fields into a custom type, and why value vs reference semantics changes your code."
prereqs:
  - "Variables and functions"
  - "Primitive types"
difficulty: "Beginner"
readingTime: "~12 min"
summary:
  - "A struct groups related fields into one type; fields are laid out in declaration order, possibly with padding for alignment."
  - "Assigning a value type copies the whole object; assigning a reference type copies only a pointer to the same object."
  - "Languages differ on value vs reference by default and on whether fields can have defaults."
nextHint: "Linking several nodes together gives a linked list. Next: how pointers connect them."
---

# Struct

A struct is a way to **bundle several related values into one thing**. It is the simplest composite type.

## Intuition first

Picture recording the width and height of a rectangle. Without a struct you pass two loose integers:

```python
def area(width, height): ...
```

Callers can swap the two arguments and nothing may notice — both are integers.
A struct binds them into one named value: `Rectangle(width=3, height=4)`.
It travels as **one value**, so the order cannot be mixed up.

## The key idea: value vs reference

This is the most important idea on the page, and where the six languages diverge most.

- **Value semantics**: assignment copies the whole data. Changing the copy leaves the original alone.
  C `struct`, Rust structs, and C# `struct` behave this way.
- **Reference semantics**: assignment copies a *reference to the same object*. Changing one changes both.
  Python classes, TypeScript objects, and C# `class` behave this way.

Knowing this explains why `a = b` in C++ copies the fields while `a = b` in Python makes two
names for one object.

## The type on this page

A `Rectangle` with two integer fields, `width` and `height`, and five operations:

| Operation | Meaning |
| --- | --- |
| `area()` | width × height |
| `perimeter()` | 2 × (width + height) |
| `is_square()` | width == height |
| `scaled(factor)` | returns a **new** rectangle; does not mutate the receiver |
| `equals(other)` | field-by-field comparison |

`scaled` deliberately returns a new object so the sample can observe value vs reference semantics.

## Diagram

```mermaid
flowchart LR
  subgraph R["Rectangle value"]
    W["width: 3"]
    H["height: 4"]
  end
  R --> A["area() = 12"]
  R --> S["scaled(2) → new Rectangle(6, 8)"]
  S -.->|"original unchanged"| R
```

## Core implementation

::: code-group

<<< @/../code/python/src/algods/ds/struct.py#core [Python]

<<< @/../code/c/src/ds/struct.c#core{c} [C]

<<< @/../code/cpp/include/algods/ds/struct.hpp#core{cpp} [C++]

<<< @/../code/rust/src/ds/struct.rs#core [Rust]

<<< @/../code/ts/src/ds/struct.ts#core [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/Struct.cs#core [C#]

:::

## Data layout

First, how each language defines the composite type.

::: code-group

<<< @/../code/python/src/algods/ds/struct.py#type [Python]

<<< @/../code/c/include/algods/ds/struct.h#type{c} [C]

<<< @/../code/cpp/include/algods/ds/struct.hpp#type{cpp} [C++]

<<< @/../code/rust/src/ds/struct.rs#type [Rust]

<<< @/../code/ts/src/ds/struct.ts#type [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/Struct.cs#type [C#]

:::

## Sample

::: code-group

<<< @/../code/python/tests/test_struct.py#usage [Python]

<<< @/../code/c/tests/test_struct.c#usage{c} [C]

<<< @/../code/cpp/tests/test_struct.cpp#usage{cpp} [C++]

<<< @/../code/rust/tests/struct.rs#usage [Rust]

<<< @/../code/ts/tests/struct.test.ts#usage [TypeScript]

<<< @/../code/csharp/tests/AlgorithmsLearn.Tests/StructTests.cs#usage [C#]

:::

Step by step:

| Step | Operation | Result |
| --- | --- | --- |
| 1 | Create `Rectangle(3, 4)` | `width=3, height=4` |
| 2 | `area()` | `12` |
| 3 | `perimeter()` | `14` |
| 4 | `is_square()` | `false` |
| 5 | `scaled(2)` | new rectangle `(6, 8)` |
| 6 | Inspect the original | still `(3, 4)` — step 5 did not change it |

## Language differences

| Language | Composite type | What assignment does |
| --- | --- | --- |
| C | `typedef struct` | Copies the whole struct byte by byte |
| C++ | `struct` / `class` | Copies every field (unless you define a copy constructor) |
| Rust | `struct` + `#[derive(Clone, Copy)]` | `Copy` is opt-in; by default a value *moves* |
| Python | `@dataclass` or plain `class` | Copies a reference |
| TypeScript | `interface` + object literal | Copies a reference; typing is structural |
| C# | `struct` (value type) or `class` (reference type) | Depends which one you chose |

### Padding and alignment in C

`sizeof(Rectangle)` is not necessarily the sum of its fields. The CPU reads memory in words,
so the compiler inserts padding to place each field at an aligned address. Reordering fields can
sometimes shrink the struct — a common low-level optimisation.

### Python's `__slots__`

By default every Python object carries a dictionary mapping attribute names to values.
`__slots__ = ("width", "height")` tells the interpreter "only these two attributes exist",
removing that dictionary. It matters when you create millions of small objects.

### Structural typing in TypeScript

TypeScript does not care about the *name* of a type, only its shape. Two types with the same
fields are assignable to each other. This is **structural typing**, the opposite of the
**nominal typing** in C# or Java, where a relationship must be declared explicitly.

### `struct` vs `class` in C#

The same `Rectangle` written as a `struct` copies on assignment; written as a `class` it shares
a reference. This is one of the most common C# surprises: you think you changed a copy but you
changed the original.

### Why Rust's `Copy` is opt-in

If every type could be copied silently, moving a large `Vec` would quietly duplicate it and
double memory use, with nothing in the code to show it. So Rust makes you write
`#[derive(Copy)]` — an explicit declaration that "this type is small enough that a bitwise
copy is fine."

## Why it is correct

A rectangle is fully determined by its width and height, so `area = width * height` and `perimeter = 2 * (width + height)` follow directly from the definition. `is_square` is equivalent to `width == height`; no extra condition is needed.

`scaled(k)` multiplies both sides by k, so the result is similar to the original: its area grows by k² and its perimeter by k. Because it returns a **new** value instead of mutating the receiver, the original rectangle is unchanged — the predictability of value semantics.

`equals` compares field values rather than memory addresses: two distinct objects with equal width and height represent the same rectangle.

## Pitfalls

::: warning Assuming assignment always copies
Python / TypeScript / C# `class` assignment copies a reference. To copy the contents you need
`copy.copy`, a spread, or `Clone()` explicitly.
:::

::: warning Passing a large C struct by value
Passing a big struct by value copies the whole thing. For read-only access pass `const Rectangle *`.
:::

::: warning `scaled` must be a pure function
This page's contract is that `scaled` returns a new object. If you mutate the receiver instead,
the sample's "original unchanged" assertion fails.
:::

## Graded exercises

Exercises are grouped by difficulty. Try Basic first, and expand a per-exercise hint only when stuck.

### Basic

1. Add `contains(point)` to decide whether a point lies inside the rectangle.

::: details Hint
1. Decide the boundary convention: use 0 <= x <= width for closed edges.
:::

### Intermediate

1. Implement `intersects(other)` for two rectangles.

::: details Hint
1. Disjoint means one lies entirely above, below, left or right; negate those four cases.
:::

### Challenge

1. In C, reorder the fields and use `sizeof` / `offsetof` to observe padding changes.
2. Change the C# `struct` to a `class` and see which sample assertion breaks.

::: details Hint
1. Print sizeof and offsetof for each field, then reorder fields and compare.
2. Compare whether assignment copies the value or shares the same object.
:::
