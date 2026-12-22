using System;

namespace AlgorithmsLearn;

#region type
/// <summary>
/// Rectangle: a struct, i.e. a value type.
///
/// This is the single most important thing on this page. In C# a struct and a class look almost
/// identical, but they behave completely differently:
///
///   struct (value type)   — the variable IS the data. Assigning copies every field, so the two
///                           variables are independent. No heap allocation, no null.
///   class  (reference type) — the variable holds a reference to an object on the heap. Assigning
///                           copies the reference, so both variables see the same object, and a
///                           field can be null.
///
/// Rules of thumb: use a struct when the type is small (under about 16 bytes), immutable, and
/// represents a single value — a point, a size, a money amount. Use a class for everything else,
/// and whenever you need inheritance or a null "no value" state.
///
/// Width and Height are settable so that the value-versus-reference difference stays visible in
/// the tests. Real code would make them init-only.
/// </summary>
public struct Rectangle
{
    /// <summary>Auto-properties: the compiler generates the backing field and the accessors.</summary>
    public int Width { get; set; }

    /// <summary>The second side of the rectangle.</summary>
    public int Height { get; set; }

    /// <summary>
    /// A struct constructor must assign every field before it returns — the compiler enforces
    /// this so a freshly built value can never contain leftover stack garbage.
    /// </summary>
    public Rectangle(int width, int height)
    {
        Width = width;
        Height = height;
    }
#endregion type

    #region core
    /// <summary>
    /// Area: Width * Height. O(1).
    ///
    /// The readonly modifier on a struct member promises the method does not change the value.
    /// Without it the compiler may make a defensive copy of the whole struct before calling the
    /// method, which costs time for no reason.
    /// </summary>
    public readonly int Area() => Width * Height;

    /// <summary>
    /// Perimeter: 2 * (Width + Height). O(1).
    ///
    /// The parentheses matter: 2 * Width + Height would count the height only once.
    /// </summary>
    public readonly int Perimeter() => 2 * (Width + Height);

    /// <summary>
    /// Whether the two sides are equal. O(1).
    ///
    /// Comparing the fields is better than caching a flag: a cached flag has to be recomputed
    /// whenever a side changes, and a stale flag is a classic source of wrong answers.
    /// </summary>
    public readonly bool IsSquare() => Width == Height;

    /// <summary>
    /// Returns a NEW rectangle with both sides multiplied by factor. O(1).
    ///
    /// It never writes to this. Because a struct is a value, returning a new one is the natural
    /// way to express a transformation, and the caller's original is untouched by construction.
    /// </summary>
    public readonly Rectangle Scaled(int factor) => new Rectangle(Width * factor, Height * factor);

    /// <summary>
    /// Field-wise equality: same Width and same Height. O(1).
    ///
    /// This overloads Equals(object) rather than replacing it. A production struct should also
    /// override Equals(object) and GetHashCode so that dictionaries and LINQ agree with it —
    /// otherwise two equal rectangles could land in different buckets.
    /// </summary>
    public readonly bool Equals(Rectangle other) => Width == other.Width && Height == other.Height;
    #endregion core
}
