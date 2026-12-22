/**
 * Sorting: three comparison sorts, side by side.
 *
 * All three leave the array in ascending order, and all three modify the array that
 * is handed to them — none of them returns a new array. What differs is the price
 * and the promises:
 *
 * - `insertionSort` — in place, stable. O(n^2) in the worst case, but O(n) when the
 *   input is already sorted or almost sorted.
 * - `selectionSort` — in place, NOT stable. Always O(n^2) comparisons, no matter what
 *   the input looks like.
 * - `mergeSort` — NOT in place: it needs O(n) of scratch memory. Stable, and always
 *   O(n log n), whatever the input looks like.
 *
 * "Stable" means that two elements whose keys are equal keep the relative order they
 * had in the input. Sorting plain numbers can never show the difference, because two
 * equal numbers are indistinguishable once they have been moved. That is why every
 * function here also accepts a key selector: the tests use it to sort pairs, where
 * stability is actually observable.
 */

// region core
/**
 * A key selector: it turns an element into the number the sort compares.
 *
 * Leaving it out means "the element is its own key", which is the plain-number case.
 */
export type KeyOf<T> = (item: T) => number;

/**
 * The key selector used when the caller does not supply one.
 *
 * It is only reachable through the `number[]` overloads below, where the element
 * really is a number, so the cast is honest. Keeping it in one helper means a single
 * cast instead of one copy inside every sort.
 */
function identityKey(item: unknown): number {
  return item as number;
}

/**
 * Insertion sort: grow a sorted prefix one element at a time.
 *
 * Walk from left to right. For each element, shift every larger element of the sorted
 * prefix one place to the right and drop the element into the gap that opens up —
 * exactly how you sort a hand of playing cards.
 *
 * In place, stable. Time O(n^2) worst and average case; O(n) on input that is already
 * sorted, because the inner loop then never shifts anything. Space O(1).
 */
export function insertionSort(a: number[]): void;
export function insertionSort<T>(a: T[], keyOf: KeyOf<T>): void;
export function insertionSort<T>(a: T[], keyOf?: KeyOf<T>): void {
  const keyOfItem: KeyOf<T> = keyOf ?? identityKey;

  // Start at 1, not 0: a prefix of one element is sorted by definition, so there is
  // nothing to insert until the second element.
  for (let i = 1; i < a.length; i++) {
    // Lift the element out of the array first. If we did not, the shifting below would
    // overwrite it and the value would be lost for good.
    const current = a[i] as T;
    const currentKey = keyOfItem(current);

    // j walks left over the sorted prefix a[0..i-1].
    let j = i - 1;

    // Strictly greater, NOT >=. With >= the loop would also shift elements whose key
    // equals currentKey, which still produces a correctly sorted array but swaps equal
    // elements past each other and destroys stability. That single character is the
    // whole difference between a stable and an unstable insertion sort.
    while (j >= 0 && keyOfItem(a[j] as T) > currentKey) {
      // Move the bigger element one place right. This overwrites a[j+1], which is fine:
      // on the first round a[j+1] is `current`, and we are already holding it in a
      // local variable.
      a[j + 1] = a[j] as T;
      j--;
    }

    // j stopped at the last element that is not bigger, so j+1 is the gap the shifting
    // opened up — and on the very first round, when nothing shifted, j+1 is simply i,
    // which puts the element back where it came from.
    a[j + 1] = current;
  }
}

/**
 * Selection sort: repeatedly pick the smallest remaining element.
 *
 * The array is split into a sorted prefix and an unsorted rest. Each pass scans the
 * rest for its smallest element and swaps that element into the first unsorted slot.
 *
 * In place, NOT stable. Time O(n^2) always — the scan of the rest runs in full even
 * when the array is already sorted, because nothing in this algorithm can notice that.
 * Space O(1).
 */
export function selectionSort(a: number[]): void;
export function selectionSort<T>(a: T[], keyOf: KeyOf<T>): void;
export function selectionSort<T>(a: T[], keyOf?: KeyOf<T>): void {
  const keyOfItem: KeyOf<T> = keyOf ?? identityKey;

  // Stop at length - 1: once every slot but the last has been filled, the last element
  // left over is necessarily the largest one, so a final pass would only swap it with
  // itself.
  for (let i = 0; i < a.length - 1; i++) {
    // `min` is the index of the smallest element seen so far in a[i..end]. Starting it
    // at i rather than at i+1 means the first candidate is the element already in the
    // target slot, so an already sorted array needs no swap at all.
    let min = i;

    for (let j = i + 1; j < a.length; j++) {
      // Strictly less, so among equal keys the one closest to i keeps the slot. That
      // looks like it should make the sort stable, but it does not: the swap below is a
      // long-distance move, and the element that was at i can jump over equal elements
      // on its way to `min`. Selection sort is unstable because of that swap, not
      // because of this comparison.
      if (keyOfItem(a[j] as T) < keyOfItem(a[min] as T)) {
        min = j;
      }
    }

    // The `if` avoids a pointless self-swap when the element was already in place. It
    // is not needed for correctness, but it makes "already sorted input performs zero
    // writes" true, which is a nice property to be able to state.
    if (min !== i) {
      const tmp = a[i] as T;
      a[i] = a[min] as T;
      a[min] = tmp;
    }
  }
}

/**
 * Merge sort: split, sort the halves, merge them back together.
 *
 * NOT in place. It needs O(n) of scratch memory, because merging two sorted halves
 * cannot be done inside the array without a second copy of the data. The sorted result
 * is still written back into the array that was passed in, so all three sorts in this
 * file are called the same way.
 *
 * Stable, and always O(n log n): the array is halved log2(n) times, and every level
 * does a single linear merge pass. Space O(n) for the scratch buffer, plus O(log n)
 * of call stack for the recursion.
 */
export function mergeSort(a: number[]): void;
export function mergeSort<T>(a: T[], keyOf: KeyOf<T>): void;
export function mergeSort<T>(a: T[], keyOf?: KeyOf<T>): void {
  // Fewer than two elements cannot be out of order. This is also what keeps an empty
  // array from allocating a buffer and recursing.
  if (a.length < 2) {
    return;
  }
  const keyOfItem: KeyOf<T> = keyOf ?? identityKey;

  // One scratch buffer for the whole sort, allocated once. Allocating a fresh array
  // inside every merge would still be correct, but it would turn O(n) extra memory
  // into O(n log n) allocations and make the cost much harder to reason about.
  const scratch = new Array<T>(a.length);
  mergeRange(a, scratch, keyOfItem, 0, a.length - 1);
}

/** Sort the closed index range a[lo..hi]. */
function mergeRange<T>(a: T[], scratch: T[], keyOf: KeyOf<T>, lo: number, hi: number): void {
  // Base case: a range of one element (or none) is already sorted. Without this the
  // recursion would split forever.
  if (lo >= hi) {
    return;
  }

  // lo + floor((hi - lo) / 2), not floor((lo + hi) / 2): subtracting first keeps every
  // intermediate value inside lo..hi, so the midpoint stays exact even for enormous
  // indices.
  const mid = lo + Math.floor((hi - lo) / 2);

  mergeRange(a, scratch, keyOf, lo, mid);
  // mid + 1, not mid: mid itself belongs to the left half. Recursing on [lo, mid] and
  // [mid, hi] would overlap and never shrink.
  mergeRange(a, scratch, keyOf, mid + 1, hi);

  merge(a, scratch, keyOf, lo, mid, hi);
}

/** Merge the sorted halves a[lo..mid] and a[mid+1..hi] into one sorted run. */
function merge<T>(a: T[], scratch: T[], keyOf: KeyOf<T>, lo: number, mid: number, hi: number): void {
  // Copy the range out first: the merge writes into a[lo..hi] while still reading from
  // it, so without this copy the first writes would destroy values that are still to
  // be merged.
  for (let i = lo; i <= hi; i++) {
    scratch[i] = a[i] as T;
  }

  // left and right are read cursors into the two halves of the scratch buffer; out is
  // the write cursor into a.
  let left = lo;
  let right = mid + 1;
  let out = lo;

  while (left <= mid && right <= hi) {
    // <= and not <: on a tie we must take from the LEFT half first, because the left
    // half holds the elements that came earlier in the input. Using < would put the
    // right-half element first and silently turn merge sort into an unstable sort.
    if (keyOf(scratch[left] as T) <= keyOf(scratch[right] as T)) {
      a[out] = scratch[left] as T;
      left++;
    } else {
      a[out] = scratch[right] as T;
      right++;
    }
    out++;
  }

  // Whatever is left of one half is already sorted and at least as large as everything
  // written so far, so it can be copied straight over. Exactly one of these two loops
  // has work to do; both are written out because which one it is depends on the data.
  while (left <= mid) {
    a[out] = scratch[left] as T;
    left++;
    out++;
  }
  while (right <= hi) {
    a[out] = scratch[right] as T;
    right++;
    out++;
  }
}
// endregion core
