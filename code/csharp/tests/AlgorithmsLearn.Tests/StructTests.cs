using System;
using Xunit;

namespace AlgorithmsLearn.Tests;

public class StructTests
{
    [Fact]
    public void ComputesAreaPerimeterAndSquareness()
    {
        #region usage
        // The constructor takes width then height, exactly like the other five languages.
        var r = new Rectangle(3, 4);

        int a = r.Area();      // 3 * 4 = 12
        int p = r.Perimeter(); // 2 * (3 + 4) = 14

        // IsSquare compares the two fields with each other.
        bool square = r.IsSquare();              // false
        var unit = new Rectangle(5, 5);
        bool unitSquare = unit.IsSquare();       // true

        // Scaled returns a NEW rectangle; r itself is untouched.
        Rectangle bigger = r.Scaled(2);          // 6 x 8

        // Equals compares field by field, so the order of the two fields matters.
        var same = new Rectangle(3, 4);
        var swapped = new Rectangle(4, 3);
        bool eqSame = r.Equals(same);            // true
        bool eqSwapped = r.Equals(swapped);      // false
        #endregion usage

        Assert.Equal(12, a);
        Assert.Equal(14, p);
        Assert.False(square);
        Assert.True(unitSquare);
        Assert.Equal(6, bigger.Width);
        Assert.Equal(8, bigger.Height);
        Assert.Equal(3, r.Width);  // Scaled must not mutate the original
        Assert.Equal(4, r.Height);
        Assert.True(eqSame);
        Assert.False(eqSwapped);
        Assert.Equal(48, bigger.Area());
    }

    [Fact]
    public void HandlesDegenerateRectangles()
    {
        // Zero is a legal side length; the arithmetic must still hold.
        var flat = new Rectangle(0, 7);
        Assert.Equal(0, flat.Area());
        Assert.Equal(14, flat.Perimeter());
        Assert.False(flat.IsSquare());

        // Scaling by zero collapses both sides without touching the original.
        var r = new Rectangle(3, 4);
        Assert.True(r.Scaled(0).Equals(new Rectangle(0, 0)));
        Assert.True(r.Equals(new Rectangle(3, 4)));
    }

    [Fact]
    public void UsesFieldEqualityNotReferenceEquality()
    {
        var a = new Rectangle(3, 4);
        var b = new Rectangle(3, 4);
        // Two separate variables, but a struct stores the data itself, so the
        // field-wise comparison says they are equal.
        Assert.True(a.Equals(b));
    }

    [Fact]
    public void AssignmentCopiesTheValue()
    {
        // A struct is a value type: `b = a` copies every field, so writing to b
        // cannot be seen through a. This is the single biggest difference from
        // a class, and the reason Rectangle is a struct in the first place.
        var a = new Rectangle(3, 4);
        var b = a;
        b.Width = 10;
        Assert.Equal(3, a.Width);
        Assert.Equal(10, b.Width);
    }

    [Fact]
    public void ClassWouldCopyTheReferenceInstead()
    {
        // The same code with a class behaves in the opposite way: the assignment
        // copies the reference, so both variables see the same object.
        var a = new ClassRectangle(3, 4);
        var b = a;
        b.Width = 10;
        Assert.Equal(10, a.Width);
        Assert.Same(a, b);
    }

    /// <summary>
    /// A reference-type twin of Rectangle, used only to show the contrast.
    /// </summary>
    private sealed class ClassRectangle
    {
        public ClassRectangle(int width, int height)
        {
            Width = width;
            Height = height;
        }

        public int Width { get; set; }

        public int Height { get; set; }
    }
}
