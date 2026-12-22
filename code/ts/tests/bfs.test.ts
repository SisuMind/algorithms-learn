import { describe, expect, it } from 'vitest';
import { UNREACHABLE, bfs, bfsDistances } from '../src/algo/bfs';

describe('BFS', () => {
  it('visits a connected graph ring by ring', () => {
    // region usage
    // A six-vertex graph, written as an adjacency list: adj[v] is the list of
    // vertices you can step to from v.
    //
    //   0 -> 1, 2     1 -> 3     2 -> 3, 4     3 -> 5     4 -> 5     5 -> (nothing)
    const adj: number[][] = [[1, 2], [3], [3, 4], [5], [5], []];

    // BFS takes everything at distance 1 before anything at distance 2, so it
    // visits 0, then 0's neighbours 1 and 2, then 3 and 4, and finally 5.
    const order = bfs(adj, 0); // [0, 1, 2, 3, 4, 5]

    // The same search also reports how many edges away each vertex is.
    const dist = bfsDistances(adj, 0); // [0, 1, 1, 2, 2, 3]
    // endregion usage

    expect(order).toEqual([0, 1, 2, 3, 4, 5]);
    expect(dist).toEqual([0, 1, 1, 2, 2, 3]);
  });

  it('marks unreachable vertices in a disconnected graph', () => {
    // 0 <-> 1 is one component, 3 <-> 4 is another, and 2 is all on its own.
    const adj: number[][] = [[1], [0], [], [4], [3]];

    // Starting at 0 only ever reaches 0 and 1; the other three are never touched.
    expect(bfs(adj, 0)).toEqual([0, 1]);
    expect(bfsDistances(adj, 0)).toEqual([0, 1, UNREACHABLE, UNREACHABLE, UNREACHABLE]);

    // The other component only shows up when the start is inside it.
    expect(bfs(adj, 3)).toEqual([3, 4]);
    expect(bfsDistances(adj, 3)).toEqual([UNREACHABLE, UNREACHABLE, UNREACHABLE, 0, 1]);
  });

  it('visits each vertex of a cycle only once', () => {
    // 0 -> 1 -> 2 -> 0 is a three-step loop.
    const adj: number[][] = [[1], [2], [0]];

    expect(bfs(adj, 0)).toEqual([0, 1, 2]);
    expect(bfsDistances(adj, 0)).toEqual([0, 1, 2]);

    // Starting in the middle rotates the visit order but keeps the distances honest.
    expect(bfs(adj, 1)).toEqual([1, 2, 0]);
    expect(bfsDistances(adj, 1)).toEqual([2, 0, 1]);
  });

  it('handles a single vertex with no edges', () => {
    const adj: number[][] = [[]];
    expect(bfs(adj, 0)).toEqual([0]);
    expect(bfsDistances(adj, 0)).toEqual([0]);
  });

  it('accepts the last vertex as a start', () => {
    const adj: number[][] = [[1, 2], [3], [3, 4], [5], [5], []];
    expect(bfs(adj, 5)).toEqual([5]);
    expect(bfsDistances(adj, 5)).toEqual([
      UNREACHABLE,
      UNREACHABLE,
      UNREACHABLE,
      UNREACHABLE,
      UNREACHABLE,
      0,
    ]);
  });

  it('rejects an out-of-range start', () => {
    const adj: number[][] = [[1], [0]];
    expect(() => bfs(adj, 2)).toThrow('start vertex out of range');
    expect(() => bfs(adj, -1)).toThrow('start vertex out of range');
    expect(() => bfsDistances(adj, 2)).toThrow('start vertex out of range');
    expect(() => bfsDistances(adj, -1)).toThrow('start vertex out of range');
  });

  it('reports the shorter of two paths', () => {
    // Vertex 4 has two paths from 0: one of length 3 (0 -> 1 -> 3 -> 4) and one of
    // length 2 (0 -> 2 -> 4). A search that followed the first path it happened to
    // find would report 3.
    const adj: number[][] = [[1, 2], [3], [4], [4], []];

    expect(bfsDistances(adj, 0)).toEqual([0, 1, 1, 2, 2]);
    expect(bfs(adj, 0)).toEqual([0, 1, 2, 3, 4]);
  });
});
