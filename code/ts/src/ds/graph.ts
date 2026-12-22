/**
 * Graph: vertices joined by edges, stored as an adjacency list.
 *
 * A graph is the most general structure in this tutorial. An array, a linked list
 * and a tree all hand you a canonical order and a single "next" element; a graph
 * hands you neither. A vertex is identified only by its id, and the only question
 * you can ask about it is "which vertices does this one point at?".
 *
 * This implementation is a *directed* graph over the vertex ids 0 .. n-1, so the
 * edge 0 -> 1 does not imply the edge 1 -> 0.
 *
 * Storage is an adjacency list: one growable array of out-neighbours per vertex.
 * The alternative, an adjacency matrix, would be a V x V grid of booleans that
 * answers "is there an edge?" in O(1) but costs O(V^2) memory even when the graph
 * has almost no edges.
 */

// region type
export class Graph {
  // adjacency[v] holds the ids of the vertices that v points at, in the order the
  // edges were added. The vertex id *is* the index into this outer array, so ids run
  // 0, 1, 2, ... and are never reused.
  private readonly adjacency: number[][] = [];
  // A counter, so edgeCount() is O(1) instead of summing every list.
  private edges = 0;
  // endregion type

  /**
   * Throw unless v is the id of an existing vertex.
   *
   * Every public method that takes a vertex id calls this first. Without it a bad id
   * would either produce a confusing "cannot read properties of undefined", or — worse —
   * silently do nothing, and the caller would believe the edge had been added.
   *
   * Number.isInteger is here because JavaScript numbers are floats: without it the id
   * 1.5 would pass the range check and end up stored as a neighbour.
   */
  private check(v: number): void {
    if (!Number.isInteger(v) || v < 0 || v >= this.adjacency.length) {
      throw new Error(`vertex id ${v} out of range`);
    }
  }

  // region core
  /**
   * Append a new vertex with no edges and return its id. O(1).
   *
   * The id is simply "how many vertices existed before this call", which is what makes
   * this.adjacency[id] a valid lookup afterwards.
   */
  addVertex(): number {
    this.adjacency.push([]);
    return this.adjacency.length - 1;
  }

  /**
   * Add the directed edge from -> to. O(degree of from).
   *
   * Adding an edge that already exists is a no-op. Without the hasEdge check below a
   * repeated addEdge would append a second copy of the same neighbour, and then every
   * traversal would visit that vertex twice.
   */
  addEdge(from: number, to: number): void {
    this.check(from);
    this.check(to);
    if (this.hasEdge(from, to)) {
      return;
    }
    // The checks above guarantee this index exists; `as number[]` tells the type
    // checker so, because with noUncheckedIndexedAccess it is `number[] | undefined`.
    (this.adjacency[from] as number[]).push(to);
    this.edges += 1;
  }

  /**
   * Whether the directed edge from -> to exists. O(degree of from).
   *
   * There is no index to jump to: we scan from's neighbour array. That scan is the
   * price an adjacency list pays for using only O(V + E) memory.
   */
  hasEdge(from: number, to: number): boolean {
    this.check(from);
    this.check(to);
    return (this.adjacency[from] as number[]).includes(to);
  }

  /**
   * The out-neighbours of v, in the order the edges were added. O(degree of v).
   *
   * A copy is returned rather than the internal array. Handing out the real array would
   * let a caller push into it and corrupt the graph behind the class's back — and the
   * edge counter would not know about the extra edge.
   */
  neighbors(v: number): number[] {
    this.check(v);
    return [...(this.adjacency[v] as number[])];
  }
  // endregion core

  /** How many vertices the graph has. O(1). */
  vertexCount(): number {
    return this.adjacency.length;
  }

  /** How many directed edges the graph has. O(1), because it is a counter. */
  edgeCount(): number {
    return this.edges;
  }

  /**
   * Whether the graph has no vertices at all. O(1).
   *
   * Note that "empty" means "no vertices". A graph with vertices but no edges is not
   * empty, it just has edgeCount() === 0.
   */
  isEmpty(): boolean {
    return this.adjacency.length === 0;
  }
}
