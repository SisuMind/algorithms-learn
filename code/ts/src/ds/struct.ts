/**
 * Struct: a composite type that bundles several fields into a single value.
 *
 * A struct is the simplest way to say "these pieces of data belong together".
 * A rectangle has a width and a height; instead of passing two loose numbers
 * around and hoping nobody swaps them, we declare one type that carries both.
 *
 * TypeScript offers two tools for this and they answer different questions:
 * `interface` describes a shape and disappears completely at run time, while
 * `class` describes a shape *and* provides the code that runs when you build
 * one. This page needs behaviour, so it uses a class.
 */

// region type
/**
 * An interface is a pure description of a shape: two fields named width and
 * height, both numbers. It generates no JavaScript at all — after compilation
 * this declaration no longer exists, so nothing at run time can check it.
 */
export interface RectangleShape {
  width: number;
  height: number;
}

/**
 * The class adds the constructor and the methods on top of that shape.
 *
 * `implements RectangleShape` is a promise checked at compile time: if we ever
 * rename a field here without renaming it there, the build fails. It does not
 * add any run-time check.
 *
 * Note there is no `readonly`. Adding it would make the fields immutable, which
 * is a good default in real code but would hide the reference-versus-value
 * distinction this page is about.
 */
export class Rectangle implements RectangleShape {
  width: number;
  height: number;

  constructor(width: number, height: number) {
    // Assigning in the constructor satisfies strictPropertyInitialization:
    // the compiler proves every declared field is set before the object escapes.
    this.width = width;
    this.height = height;
  }
  // endregion type

  // region core
  /** Area: width * height. O(1) — two field reads and one multiplication. */
  area(): number {
    return this.width * this.height;
  }

  /** Perimeter: 2 * (width + height). O(1). */
  perimeter(): number {
    // The parentheses matter: 2 * this.width + this.height would count the
    // height only once.
    return 2 * (this.width + this.height);
  }

  /** Whether the two sides are equal. O(1). */
  isSquare(): boolean {
    // Comparing the fields is better than caching a flag: a cached flag has to
    // be recomputed on every mutation, and a stale flag is a classic bug.
    return this.width === this.height;
  }

  /**
   * Return a NEW rectangle with both sides multiplied by factor. O(1).
   *
   * This must not mutate `this`. A class instance is a reference: several
   * variables can point at the same object, so writing `this.width *= factor`
   * would silently resize every one of them.
   */
  scaled(factor: number): Rectangle {
    return new Rectangle(this.width * factor, this.height * factor);
  }

  /**
   * Field-wise equality: same width and same height. O(1).
   *
   * `===` on objects compares references, not fields, so `a === b` is false for
   * two separate 3x4 rectangles. That is why the comparison has to be written
   * out by hand.
   */
  equals(other: Rectangle): boolean {
    return this.width === other.width && this.height === other.height;
  }
  // endregion core
}
