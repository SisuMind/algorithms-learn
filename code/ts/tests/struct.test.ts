import { describe, expect, it } from 'vitest';
import { Rectangle, type RectangleShape } from '../src/ds/struct';

describe('Rectangle', () => {
  it('computes area, perimeter and squareness', () => {
    // region usage
    // `new` runs the constructor; the two arguments are width then height.
    const r = new Rectangle(3, 4);

    const a = r.area(); // 3 * 4 = 12
    const p = r.perimeter(); // 2 * (3 + 4) = 14

    // isSquare compares the two fields with each other.
    const square = r.isSquare(); // false
    const unit = new Rectangle(5, 5);
    const unitSquare = unit.isSquare(); // true

    // scaled returns a NEW rectangle; r itself is untouched.
    const bigger = r.scaled(2); // 6 x 8

    // equals compares field by field, so the order of the two fields matters.
    const same = new Rectangle(3, 4);
    const swapped = new Rectangle(4, 3);
    const eqSame = r.equals(same); // true
    const eqSwapped = r.equals(swapped); // false
    // endregion usage

    expect(a).toBe(12);
    expect(p).toBe(14);
    expect(square).toBe(false);
    expect(unitSquare).toBe(true);
    expect(bigger.width).toBe(6);
    expect(bigger.height).toBe(8);
    expect(r.width).toBe(3); // scaled must not mutate the original
    expect(r.height).toBe(4);
    expect(eqSame).toBe(true);
    expect(eqSwapped).toBe(false);
    expect(bigger.area()).toBe(48);
  });

  it('handles degenerate rectangles', () => {
    // Zero is a legal side length; the arithmetic must still hold.
    const flat = new Rectangle(0, 7);
    expect(flat.area()).toBe(0);
    expect(flat.perimeter()).toBe(14);
    expect(flat.isSquare()).toBe(false);

    // Scaling by zero collapses both sides without touching the original.
    const r = new Rectangle(3, 4);
    expect(r.scaled(0).equals(new Rectangle(0, 0))).toBe(true);
    expect(r.equals(new Rectangle(3, 4))).toBe(true);
  });

  it('uses field equality, not reference equality', () => {
    const a = new Rectangle(3, 4);
    const b = new Rectangle(3, 4);
    // `===` compares references, so two separate objects are never ===.
    expect(a === b).toBe(false);
    // equals() compares the fields, which is what a value type would do.
    expect(a.equals(b)).toBe(true);
  });

  it('copies the reference on assignment', () => {
    // A class instance is a reference: `b = a` copies the handle, not the object.
    const a = new Rectangle(3, 4);
    const b = a;
    b.width = 10;
    expect(a.width).toBe(10); // the same object, seen through two names
    expect(a === b).toBe(true);

    // To get an independent object you have to build one explicitly.
    const c = new Rectangle(a.width, a.height);
    c.width = 1;
    expect(a.width).toBe(10);
  });

  it('is structurally typed', () => {
    // Structural typing: this interface is declared nowhere near RectangleShape
    // and shares no name with it, yet the shapes match, so the assignment type
    // checks. Nominal languages (C#, Java) would reject it.
    interface Size {
      width: number;
      height: number;
    }
    const plain: Size = { width: 3, height: 4 };
    const asShape: RectangleShape = plain;
    expect(asShape.width).toBe(3);

    // The reverse also works: a class instance satisfies any interface with
    // the same fields, which is why "has the right shape" is all TS checks.
    const fromClass: Size = new Rectangle(3, 4);
    expect(fromClass.height).toBe(4);
  });
});
