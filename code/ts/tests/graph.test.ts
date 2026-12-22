import { describe, expect, it } from 'vitest';
import { Graph } from '../src/ds/graph';

describe('Graph', () => {
  it('stores directed edges and keeps insertion order', () => {
    const g = new Graph();
    expect(g.isEmpty()).toBe(true);

    // region usage
    // Three vertices, so their ids are 0, 1, 2. addVertex hands ids out in order.
    const a = g.addVertex(); // 0
    const b = g.addVertex(); // 1
    const c = g.addVertex(); // 2

    g.addEdge(a, b); // 0 -> 1
    g.addEdge(a, c); // 0 -> 2
    g.addEdge(b, c); // 1 -> 2

    // Adding the same edge a second time must change nothing.
    g.addEdge(a, b);

    // Neighbours come back in insertion order: 1 was added before 2.
    expect(g.neighbors(a)).toEqual([1, 2]);

    // The edge exists in one direction only — this is what "directed" means.
    expect(g.hasEdge(a, b)).toBe(true);
    expect(g.hasEdge(b, a)).toBe(false);
    // endregion usage

    expect(g.vertexCount()).toBe(3);
    expect(g.edgeCount()).toBe(3); // still 3, not 4: the duplicate was ignored
    expect(g.isEmpty()).toBe(false);
  });

  it('treats a duplicate edge as a no-op', () => {
    const g = new Graph();
    const a = g.addVertex();
    const b = g.addVertex();

    g.addEdge(a, b);
    const before = g.edgeCount();
    g.addEdge(a, b);
    g.addEdge(a, b);

    expect(g.edgeCount()).toBe(before);
    expect(g.neighbors(a)).toEqual([b]); // one entry, not three
  });

  it('rejects an out-of-range vertex id', () => {
    const g = new Graph();
    g.addVertex(); // only vertex 0 exists

    expect(() => g.addEdge(0, 99)).toThrow('out of range');
    expect(() => g.addEdge(-1, 0)).toThrow('out of range');
    expect(() => g.neighbors(99)).toThrow('out of range');
    expect(() => g.hasEdge(0, 99)).toThrow('out of range');
    // Nothing was written by the failed calls.
    expect(g.edgeCount()).toBe(0);
  });

  it('models an undirected edge as two directed ones', () => {
    const g = new Graph();
    const u = g.addVertex();
    const v = g.addVertex();

    g.addEdge(u, v);
    g.addEdge(v, u);

    expect(g.hasEdge(u, v)).toBe(true);
    expect(g.hasEdge(v, u)).toBe(true);
    expect(g.edgeCount()).toBe(2); // two directed edges, not one
  });

  it('allows a vertex with no outgoing edges', () => {
    const g = new Graph();
    const lonely = g.addVertex();
    const other = g.addVertex();
    g.addEdge(other, lonely); // an incoming edge does not create an outgoing one

    expect(g.neighbors(lonely)).toEqual([]);
    expect(g.vertexCount()).toBe(2);
    expect(g.edgeCount()).toBe(1);
  });
});
