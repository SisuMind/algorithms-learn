/**
 * Depth-first search (DFS): walk a graph by going as deep as possible first.
 *
 * The whole algorithm in one sentence: **go as deep as you can, and only when you
 * hit a dead end do you back up and try the next branch.**
 *
 * Picture a maze. At every junction you take the first corridor you have not
 * walked yet and keep going. When you reach a dead end you walk back to the last
 * junction that still has an unexplored corridor, and take that one. When no
 * junction has anything left, the maze is explored. A nested folder tree behaves
 * the same way: you open a folder, open a subfolder, open a sub-subfolder, and only
 * come back up when a folder has nothing left to open.
 *
 * The graph is a plain adjacency list, not a graph object: `adj[v]` holds the
 * out-neighbours of vertex `v` in insertion order, and vertices are numbered
 * `0 .. adj.length - 1`.
 *
 * Two things are worth remembering before reading the code:
 *
 * - The **visited set is mandatory**. A graph may contain a cycle such as
 *   0 -> 1 -> 2 -> 0, and without the visited check the search walks round it for
 *   ever.
 * - DFS finds *a* path, never the shortest one. If you need hop counts, that is
 *   breadth-first search's job.
 */

// region core
/**
 * Depth-first search from `start`: the vertices in the order they are first reached.
 *
 * `adj` is an adjacency list: `adj[v]` holds the out-neighbours of vertex `v`. Only
 * the vertices reachable from `start` are returned, so a disconnected graph gives
 * back just the component `start` sits in.
 *
 * Time O(V + E), space O(V), where V is the number of vertices and E the number of
 * edges. Throws when `start` is not a vertex id.
 */
export function dfsRecursive(adj: number[][], start: number): number[] {
  // Reject a start that is not a vertex id before touching the graph at all.
  // Without this check a negative start would index a property that does not exist
  // (JavaScript has no negative indexing, so adj[-1] is undefined) and an
  // out-of-range start would blow up deep inside the recursion with a message that
  // says nothing about which argument was actually wrong. Number.isInteger also
  // rejects 1.5 and NaN, which would otherwise slip through the range test and
  // read a hole in the array.
  if (!Number.isInteger(start) || start < 0 || start >= adj.length) {
    throw new Error('start vertex out of range');
  }

  // visited[v] means "v has already been recorded in order". Allocating the whole
  // array up front costs O(V) and lets us test a vertex in one step, instead of
  // scanning a list of seen vertices, which would be O(V) per test and turn the
  // whole search into O(V * (V + E)).
  const visited: boolean[] = new Array<boolean>(adj.length).fill(false);

  // order is the answer we are building: each vertex is appended exactly once, at
  // the moment it is first reached.
  const order: number[] = [];

  visit(adj, start, visited, order);
  return order;
}

/**
 * The recursive step: record v, then dive into each unvisited neighbour.
 *
 * The mark-and-append pair at the top is what makes the search terminate. Drop the
 * `visited[v] = true` line and a graph containing 0 -> 1 -> 2 -> 0 sends this
 * function round that loop until the engine runs out of stack.
 */
function visit(adj: number[][], v: number, visited: boolean[], order: number[]): void {
  visited[v] = true;
  order.push(v);

  // Neighbours are taken in insertion order, front to back. That is what gives DFS
  // its "first branch, then second branch" shape; the iterative version below has
  // to work to reproduce exactly this order.
  // `as number[]` after the index is known to exist: with noUncheckedIndexedAccess
  // an index read is typed `number[] | undefined`.
  const neighbours = adj[v] as number[];
  for (const w of neighbours) {
    // A well-formed adjacency list never points outside 0 .. n-1. Skipping such an
    // edge keeps a malformed input from reading past the end of the visited array.
    if (w < 0 || w >= adj.length) {
      continue;
    }
    if (visited[w] === true) {
      continue;
    }
    visit(adj, w, visited, order);
  }
}

/**
 * Depth-first search with an explicit stack; returns the same order as above.
 *
 * The explicit stack stands in for the call stack, which is the practical reason
 * this version exists: a graph that is one long chain of a million vertices would
 * make the recursive version recurse a million levels deep and crash.
 *
 * Two details make the order come out identical to the recursive version:
 *
 * 1. Neighbours are pushed in REVERSE order. A stack hands back the last thing
 *    pushed, so pushing [a, b, c] would expand c first while recursion expands a
 *    first. Pushing c, then b, then a puts a on top, so a comes out first.
 * 2. A vertex is marked visited when it is POPPED, not when it is pushed. The same
 *    vertex can therefore sit on the stack several times; the first copy to pop is
 *    the one that counts and the later copies are simply discarded. Marking on push
 *    would change the visit order, because a vertex pushed early by one branch could
 *    never be reached "the long way" by another.
 */
export function dfsIterative(adj: number[][], start: number): number[] {
  // Same guard as the recursive version, for the same reasons.
  if (!Number.isInteger(start) || start < 0 || start >= adj.length) {
    throw new Error('start vertex out of range');
  }

  const visited: boolean[] = new Array<boolean>(adj.length).fill(false);
  const order: number[] = [];

  // A plain array used as a stack: push() pushes, pop() takes from the end. Both
  // are amortised O(1); taking from the front with shift() would move every
  // remaining element and cost O(n) per step.
  const stack: number[] = [start];

  while (stack.length > 0) {
    // The emptiness check above guarantees pop() yields a value here, which is what
    // the `as number` tells the type checker.
    const v = stack.pop() as number;

    // A duplicate copy of a vertex we have already expanded. This is not an error,
    // it is exactly the situation described in point 2 above.
    if (visited[v] === true) {
      continue;
    }

    visited[v] = true;
    order.push(v);

    // Walking the row backwards puts the first neighbour on top of the stack, so
    // it is the one that comes out next — matching the recursion.
    const neighbours = adj[v] as number[];
    for (let i = neighbours.length - 1; i >= 0; i--) {
      // `as number` for the same reason as above: the loop bound already proves
      // this slot exists.
      const w = neighbours[i] as number;
      // A well-formed adjacency list never points outside 0 .. n-1.
      if (w < 0 || w >= adj.length) {
        continue;
      }
      // Skipping vertices already known to be visited keeps the stack from filling
      // with entries that would only be thrown away on pop.
      if (visited[w] === true) {
        continue;
      }
      stack.push(w);
    }
  }

  return order;
}
// endregion core
