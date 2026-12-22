import { describe, expect, it } from 'vitest';
import { dfsIterative, dfsRecursive } from '../src/algo/dfs';

// The defining property of DFS is that it dives: it follows the first branch all
// the way to a dead end before it ever looks at the second branch. Both the
// recursive and the iterative version must produce exactly the same order.

// A six-vertex graph, written as an adjacency list: adj[v] is the list of vertices
// you can step to from v.
//
//     0 -> 1, 2      1 -> 3      2 -> 3, 4      3 -> 5      4 -> 5      5 -> (nothing)
const CONNECTED: number[][] = [[1, 2], [3], [3, 4], [5], [5], []];

// 0 <-> 1 is one component, 3 <-> 4 is another, and 2 is all on its own.
const DISCONNECTED: number[][] = [[1], [0], [], [4], [3]];

// 0 -> 1 -> 2 -> 0 is a three-step loop.
const CYCLE: number[][] = [[1], [2], [0]];

describe('DFS', () => {
  it('dives down the first branch before the second', () => {
    // region usage
    // Start at vertex 0 and dive. DFS does not look at 0's second neighbour (2)
    // until it has completely finished with the first one (1): 0 -> 1 -> 3 -> 5.
    const adj: number[][] = [[1, 2], [3], [3, 4], [5], [5], []];
    const order = dfsRecursive(adj, 0);

    // Only after the whole 0 -> 1 -> 3 -> 5 branch is exhausted does it back up
    // and take 0's second corridor, 2, and from there 4.
    expect(order).toEqual([0, 1, 3, 5, 2, 4]);

    // The explicit-stack version has to agree exactly, so both are interchangeable.
    expect(dfsIterative(adj, 0)).toEqual([0, 1, 3, 5, 2, 4]);
    // endregion usage
  });

  it('visits only the reachable component of a disconnected graph', () => {
    // Vertices in another component must never be touched.
    // Starting at 0 only ever reaches 0 and 1; the other three are never seen.
    expect(dfsRecursive(DISCONNECTED, 0)).toEqual([0, 1]);
    expect(dfsIterative(DISCONNECTED, 0)).toEqual([0, 1]);

    // The other component only shows up when the start is inside it.
    expect(dfsRecursive(DISCONNECTED, 3)).toEqual([3, 4]);
    expect(dfsIterative(DISCONNECTED, 3)).toEqual([3, 4]);

    // Vertex 2 has no edges at all, so the answer is a single vertex.
    expect(dfsRecursive(DISCONNECTED, 2)).toEqual([2]);
    expect(dfsIterative(DISCONNECTED, 2)).toEqual([2]);
  });

  it('visits a cycle only once', () => {
    // A cycle must not send the search round for ever. Without the visited check
    // this test would never return at all.
    expect(dfsRecursive(CYCLE, 0)).toEqual([0, 1, 2]);
    expect(dfsIterative(CYCLE, 0)).toEqual([0, 1, 2]);

    // Starting in the middle just rotates the visit order.
    expect(dfsRecursive(CYCLE, 1)).toEqual([1, 2, 0]);
    expect(dfsIterative(CYCLE, 1)).toEqual([1, 2, 0]);

    // Vertex 2's only neighbour is 0, which was already visited, so the edge back
    // to the start must be ignored rather than followed again.
    expect(dfsRecursive(CYCLE, 2)).toEqual([2, 0, 1]);
    expect(dfsIterative(CYCLE, 2)).toEqual([2, 0, 1]);
  });

  it('handles a single vertex with no edges', () => {
    // The smallest possible graph: one vertex and nothing else.
    const adj: number[][] = [[]];
    expect(dfsRecursive(adj, 0)).toEqual([0]);
    expect(dfsIterative(adj, 0)).toEqual([0]);
  });

  it('accepts the last vertex as a start', () => {
    // The last index is a valid start, and here it is a dead end.
    expect(dfsRecursive(CONNECTED, 5)).toEqual([5]);
    expect(dfsIterative(CONNECTED, 5)).toEqual([5]);

    // A start at the last vertex that does have edges still works normally.
    expect(dfsRecursive(DISCONNECTED, 4)).toEqual([4, 3]);
    expect(dfsIterative(DISCONNECTED, 4)).toEqual([4, 3]);
  });

  it('rejects an out-of-range start', () => {
    // A start that is not a vertex id must be refused, never silently clamped.
    const adj: number[][] = [[1], [0]];
    for (const bad of [-1, 2, 99]) {
      expect(() => dfsRecursive(adj, bad)).toThrow('start vertex out of range');
      expect(() => dfsIterative(adj, bad)).toThrow('start vertex out of range');
    }
  });

  it('agrees between the two versions on every graph', () => {
    // The iterative version exists for stack depth, not for a different answer.
    const graphs: number[][][] = [CONNECTED, DISCONNECTED, CYCLE, [[]], [[0, 1], [2], [0], [1]]];
    for (const adj of graphs) {
      for (let start = 0; start < adj.length; start++) {
        expect(dfsIterative(adj, start)).toEqual(dfsRecursive(adj, start));
      }
    }
  });

  it('does not report shortest paths', () => {
    // Vertex 4 has two paths from 0; DFS reports the one it happens to take.
    //   0 -> 1 -> 3 -> 4   is three edges
    //   0 -> 2 -> 4        is two edges
    // DFS dives into 0's first neighbour and never reconsiders, so it walks the
    // three-edge route. A search that reports hop counts would say 2.
    const adj: number[][] = [[1, 2], [3], [4], [4], []];
    expect(dfsRecursive(adj, 0)).toEqual([0, 1, 3, 4, 2]);
    expect(dfsIterative(adj, 0)).toEqual([0, 1, 3, 4, 2]);
  });
});
