/**
 * Quicksort: an in-place sorting algorithm built on a single "partition" step.
 *
 * Quicksort never moves elements one position at a time. It picks one element as the
 * **pivot**, rearranges the array so that everything <= the pivot ends up on its left
 * and everything > the pivot ends up on its right, and then sorts the two sides
 * independently. The pivot is then already in its final position and never moves again.
 *
 * This implementation uses the **Lomuto partition scheme**, which always takes the LAST
 * element of the range as the pivot. It is the easiest scheme to read and to reproduce
 * from memory, which is why it is taught first — but it is not the fastest one.
 *
 * Everything happens inside the array that is passed in, so the only extra memory is
 * the recursion stack.
 */

// region core
/**
 * Partition `a[lo..hi]` around the pivot `a[hi]` and return the pivot's final index.
 *
 * Afterwards, with `p` being the returned index:
 *
 * - every element in `a[lo..p-1]` is <= the pivot
 * - `a[p]` is the pivot itself, already in its final sorted position
 * - every element in `a[p+1..hi]` is > the pivot
 *
 * Two indices walk the range:
 *
 * - `i` is the **boundary**: everything before it has already been confirmed to be
 *   <= the pivot.
 * - `j` is the **scan index**: it looks at each element of the range exactly once,
 *   from `lo` up to `hi - 1`.
 *
 * The scan stops at `hi - 1` on purpose: `a[hi]` is the pivot, so scanning it would
 * compare the pivot against itself and then swap it with itself.
 */
export function partition(a: number[], lo: number, hi: number): number {
  // With `noUncheckedIndexedAccess` on, reading `a[i]` is typed `number | undefined` —
  // the type checker cannot know that an index inside the bounds really holds a value.
  // So we validate the range once, up front, and from then on use `as number`. The
  // check is not decoration: it is what makes those casts honest.
  if (lo < 0 || lo > hi || hi >= a.length) {
    throw new RangeError(`partition: range [${lo}, ${hi}] is outside the array`);
  }

  // The pivot is the last element of the range.
  const pivot = a[hi] as number;

  // `i` starts at `lo`: before the loop nothing has been examined, so the stretch of
  // "confirmed <= pivot" elements is empty, and an empty stretch starts at `lo`.
  let i = lo;

  for (let j = lo; j < hi; j++) {
    if ((a[j] as number) <= pivot) {
      // Move this small element to the end of the "<= pivot" stretch. When `i === j`
      // this exchanges an element with itself, which is a harmless no-op — and keeping
      // it means no `if (i !== j)` branch, which is the main reason this scheme is so
      // short. JavaScript has no tuple assignment, so a temporary is needed.
      const tmp = a[i] as number;
      a[i] = a[j] as number;
      a[j] = tmp;
      // Only now has the stretch actually grown, so the boundary moves right.
      i++;
    }
  }

  // Drop the pivot into the gap at `i`. Just before this swap `a[lo..i-1]` holds the
  // "<= pivot" elements, `a[i..hi-1]` the "> pivot" ones, and `a[hi]` still holds the
  // pivot; swapping `a[i]` with `a[hi]` puts the pivot exactly between the two
  // stretches. Leaving this final swap out is the most common bug in a hand-written
  // quicksort: the partition looks plausible, but the pivot never lands.
  const tmp = a[i] as number;
  a[i] = a[hi] as number;
  a[hi] = tmp;

  return i;
}

/**
 * Sort `a[lo..hi]` in place. `quicksort` below only supplies the initial bounds.
 */
function quicksortRange(a: number[], lo: number, hi: number): void {
  // A stretch with fewer than two elements is already sorted. This guard is also what
  // stops the recursion — without it the calls would run past the ends of the array.
  if (lo >= hi) {
    return;
  }

  const p = partition(a, lo, hi);

  // The pivot at `p` is already final, so it is excluded from both sides: the calls are
  // `[lo, p-1]` and `[p+1, hi]`. Including `p` would recurse on a one-element stretch
  // forever. The two `if`s are not optional: when `p === lo`, `lo..p-1` would be an
  // inverted range, and `partition` would then reject it.
  if (p > lo) {
    quicksortRange(a, lo, p - 1);
  }
  if (p < hi) {
    quicksortRange(a, p + 1, hi);
  }
}

/**
 * Sort the whole array ascending, in place. Average O(n log n), worst case O(n^2).
 *
 * The array is modified in place and nothing is returned; a caller that needs to keep
 * the original has to copy it first.
 */
export function quicksort(a: number[]): void {
  // `a.length - 1` is the index of the last element, so an empty array has to be handled
  // before the subtraction — otherwise the range check in `partition` would reject -1.
  if (a.length < 2) {
    return;
  }
  quicksortRange(a, 0, a.length - 1);
}
// endregion core
