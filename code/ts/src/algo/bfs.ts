/**
 * Breadth-first search (BFS): explore a graph one ring at a time.
 *
 * Start at one vertex, look at all of its neighbours, then all of *their*
 * neighbours, and so on. Picture a stone dropped in a pond: the ripples spread
 * outwards, and everything the same distance from the centre is touched by the
 * same ripple.
 *
 * The graph is a plain adjacency list, not a graph object: `adj[v]` holds the
 * out-neighbours of vertex `v`, and vertices are numbered `0 .. adj.length - 1`.
 *
 * The whole difference between BFS and a depth-first search is the container the
 * pending vertices wait in: a queue here (first in, first out), so the search goes
 * wide; a depth-first search uses a stack (last in, first out) and goes deep.
 */

/**
 * The distance reported for a vertex that has no path from the start vertex.
 * -1 is safe: a real hop count is never negative, so it cannot collide.
 */
export const UNREACHABLE = -1;

// region core
/**
 * Breadth-first search from `start`: the vertices in the order they are reached.
 *
 * Time O(V + E), space O(V). Throws when `start` is not a vertex id.
 */
export function bfs(adj: number[][], start: number): number[] {
  // Reject a start that is not a vertex id before touching the graph at all.
  // Number.isInteger also rejects 1.5 and NaN, which would otherwise slip through
  // the range test and index a hole in the array.
  if (!Number.isInteger(start) || start < 0 || start >= adj.length) {
    throw new Error('start vertex out of range');
  }

  // visited[v] means "v has already been put in the queue". Allocating the whole
  // array up front costs O(V) and lets us test a vertex in one step, instead of
  // scanning a list of seen vertices (which would be O(V) per test).
  const visited: boolean[] = new Array<boolean>(adj.length).fill(false);

  // Mark the start visited at the moment it goes INTO the queue, not when it comes
  // out. Marking on dequeue is the classic BFS bug: a vertex would then be enqueued
  // once per incoming edge, the queue could swell to O(E) entries, and a dense
  // graph would silently turn a linear search into a quadratic one.
  visited[start] = true;

  // The queue is an array plus a read index rather than Array.shift(): shift()
  // re-indexes every remaining element, so each dequeue is O(n) and the whole
  // search degrades to O(V^2) with no warning at all.
  const queue: number[] = [start];
  let head = 0;
  const order: number[] = [];

  while (head < queue.length) {
    // Take the vertex that has been waiting longest. Everything enqueued later
    // sits behind it, so vertices come out in non-decreasing distance from the
    // start: first the whole distance-1 ring, then distance 2, ...
    // `as number` tells the type checker "trust me": with noUncheckedIndexedAccess
    // an index read is typed `number | undefined`, but the loop condition above
    // already guarantees this slot exists.
    const v = queue[head++] as number;
    order.push(v);

    const neighbours = adj[v] as number[];
    for (const w of neighbours) {
      // A well-formed adjacency list never points outside 0 .. n-1. Skipping such
      // an edge keeps a malformed input from reading past the end.
      if (w < 0 || w >= adj.length) {
        continue;
      }
      if (visited[w] === true) {
        continue;
      }
      // Mark first, then enqueue. The two have to happen together, because the
      // mark is exactly what stops the next edge enqueuing w again.
      visited[w] = true;
      queue.push(w);
    }
  }

  return order;
}

/**
 * The hop distance from `start` to every vertex, UNREACHABLE for the rest.
 *
 * Time O(V + E), space O(V). Throws when `start` is not a vertex id.
 */
export function bfsDistances(adj: number[][], start: number): number[] {
  if (!Number.isInteger(start) || start < 0 || start >= adj.length) {
    throw new Error('start vertex out of range');
  }

  // Here the distance array doubles as the visited array: UNREACHABLE means "not
  // seen yet", so no separate visited array is needed.
  const dist: number[] = new Array<number>(adj.length).fill(UNREACHABLE);
  dist[start] = 0;

  const queue: number[] = [start];
  let head = 0;

  while (head < queue.length) {
    const v = queue[head++] as number;
    const neighbours = adj[v] as number[];
    for (const w of neighbours) {
      if (w < 0 || w >= adj.length) {
        continue;
      }
      if (dist[w] !== UNREACHABLE) {
        continue;
      }
      // The first time we reach w is through v, and the queue guarantees v is at
      // the smallest possible distance, so dist[v] + 1 is the length of a shortest
      // path. That argument only works because every edge costs the same; a
      // weighted graph needs Dijkstra instead.
      dist[w] = (dist[v] as number) + 1;
      queue.push(w);
    }
  }

  return dist;
}
// endregion core
