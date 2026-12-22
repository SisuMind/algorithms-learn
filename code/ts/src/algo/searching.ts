/**
 * Searching: three ways to find a value in an array.
 *
 * All three return the index of the target, or -1 when it is not there. -1 is a safe
 * sentinel because it can never be a real array index.
 *
 * The one thing to remember about binary search: its precondition is that the input is
 * sorted. On unsorted data it does not throw — it silently returns a wrong answer.
 */

// region core
/**
 * Linear search: compare every element in turn.
 *
 * Time O(n), space O(1). No ordering is assumed, so this is the only one of the three
 * that is safe on arbitrary data.
 */
export function linearSearch(a: readonly number[], target: number): number {
  for (let i = 0; i < a.length; i++) {
    // `a[i]` has type `number | undefined` under noUncheckedIndexedAccess. The loop
    // condition already proves i is a real index, so `as number` tells the type checker
    // what we know; without the cast every comparison below would need an undefined check.
    const value = a[i] as number;
    if (value === target) {
      // Return on the first hit: nothing further right can change the answer.
      return i;
    }
  }
  // Ran off the end without a hit.
  return -1;
}

/**
 * Iterative binary search.
 *
 * Precondition: `a` is sorted in ascending order. On unsorted data this returns a wrong
 * answer instead of throwing, so keeping the input sorted is the caller's job.
 *
 * Time O(log n), space O(1) — no recursion, so the call stack cannot grow.
 */
export function binarySearch(a: readonly number[], target: number): number {
  // lo and hi are inclusive bounds: the candidate range is a[lo..hi].
  let lo = 0;
  // hi is a.length - 1, not a.length: the range is closed on both ends, so an empty
  // array gives hi = -1 and the loop below simply never runs.
  let hi = a.length - 1;
  // Loop invariant: if the target is in the array at all, it is inside a[lo..hi]. Each
  // iteration shrinks that range; the loop stops once it is empty, i.e. once lo > hi.
  while (lo <= hi) {
    // lo + Math.floor((hi - lo) / 2), NOT Math.floor((lo + hi) / 2).
    //
    // Every number is a float64 here, so `lo + hi` cannot overflow the way a 32-bit int
    // does — but it can still lose precision once the sum passes 2^53, and the result
    // then points at the wrong element. Subtracting first keeps every intermediate value
    // inside lo..hi, so the midpoint is always exact. Math.floor is there because `/`
    // yields a float and array indices must be integers.
    const mid = lo + Math.floor((hi - lo) / 2);
    // lo <= hi guarantees mid is a real index, so the cast away from `undefined` is safe.
    const value = a[mid] as number;
    if (value === target) {
      return mid;
    }
    if (value < target) {
      // Everything at or before mid is too small, so the answer can only be to the right.
      // mid + 1, not mid: we already compared a[mid], and leaving it in the range is the
      // classic off-by-one that makes the loop spin forever.
      lo = mid + 1;
    } else {
      // Same reasoning on the other side.
      hi = mid - 1;
    }
  }
  // The candidate range became empty without a hit.
  return -1;
}

/**
 * Recursive binary search: same answers and same precondition as `binarySearch`.
 *
 * Time O(log n). Space O(log n): every call keeps a stack frame alive, and the recursion
 * is about log2(n) levels deep, so the call stack grows with the input.
 */
export function binarySearchRecursive(a: readonly number[], target: number): number {
  // The public entry point only fixes the starting bounds.
  return binarySearchRange(a, target, 0, a.length - 1);
}

/** The recursive worker over the closed index range a[lo..hi]. */
function binarySearchRange(a: readonly number[], target: number, lo: number, hi: number): number {
  // Base case: the candidate range is empty, so the target is not in the array. Without
  // this the recursion would never stop.
  if (lo > hi) {
    return -1;
  }
  // Same overflow-safe midpoint as the iterative version.
  const mid = lo + Math.floor((hi - lo) / 2);
  const value = a[mid] as number;
  if (value === target) {
    return mid;
  }
  if (value < target) {
    // Recurse into the right half only. Each level keeps a stack frame alive, which is
    // the O(log n) extra space the iterative version does not need.
    return binarySearchRange(a, target, mid + 1, hi);
  }
  return binarySearchRange(a, target, lo, mid - 1);
}
// endregion core
