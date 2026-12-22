---
layout: home

hero:
  name: Algorithms Learn
  text: Learn algorithms and data structures in six languages
  tagline: From everyday intuition to compilable, tested implementations · Python · C · C++ · Rust · TypeScript · C#
  actions:
    - theme: brand
      text: Start with the guide
      link: /en/guide/
    - theme: alt
      text: See the roadmap
      link: /en/guide/roadmap
---

## Not a glossary — a path you can actually follow

Most algorithm references start with a definition and a wall of code. Beginners rarely get stuck on syntax first;
they get stuck on **what problem this thing even solves**. Each chapter here follows the same rhythm: start with
a familiar everyday example, draw a picture, then introduce the terminology, complexity, implementation and pitfalls.
Once the idea clicks, switch to the language you know.

::: tip The whole idea in one sentence
The prose is written once; six implementations are real. Every snippet is imported from a source file in the repo
that passes CI. Change the source and the docs follow; break a reference and the build fails.
:::

## Four design commitments

<div class="home-grid">
  <div class="home-card">
    <div class="home-card-title">Intuition before terminology</div>
    <p>Each chapter starts with something you can picture — a pile of plates, a queue at a ticket counter — before giving it a name.</p>
  </div>
  <div class="home-card">
    <div class="home-card-title">The code is real</div>
    <p>Not examples typed into Markdown, but compilable, tested implementations imported from <code>code/</code>, with independent tests for all six languages.</p>
  </div>
  <div class="home-card">
    <div class="home-card-title">Comparison teaches</div>
    <p>The same stack: C manages memory by hand, Rust uses <code>Option</code> for emptiness, Python calls <code>append</code>. The differences are the lesson.</p>
  </div>
  <div class="home-card">
    <div class="home-card-title">Chapters connect</div>
    <p>Every page states prerequisites, level and reading time, and ends with a recap, graded exercises and where to go next.</p>
  </div>
</div>

## Pick a route by your goal

| Who you are | Suggested order | How to read |
| --- | --- | --- |
| **Complete beginner** | Stack → Linked List → Queue → Tree → Sorting → Searching | Read *Intuition first*, *Diagram* and *Complexity* first; follow just one language tab |
| **Interview prep** | Stack → Linked List → Tree → Heap → Sorting / Quicksort → Searching → DFS / BFS → DP | Focus on *Complexity*, *Pitfalls*, and the intermediate / challenge exercises |
| **Language comparison** | Any chapter, switching all six tabs | Focus on *Language differences* and *Data layout*, then compare memory and error handling |

## The book map

The tutorial advances through five parts, matching the sidebar order:

1. **Linear structures** — Struct, Linked List, Stack, Queue: how data is arranged and how access is restricted
2. **Hierarchical structures** — Tree, Heap: from one level to many, and why a heap finds the extreme quickly
3. **Core algorithms** — Sorting, Quicksort, Searching: from O(n²) to O(n log n) and then binary search
4. **Graphs and traversal** — Graph, DFS, BFS: storing relationships, visiting everything, finding shortest paths
5. **Advanced technique** — Dynamic Programming: turning repeated computation into a table

::: info Notation used throughout
<span class="complexity">O(1)</span> means the work does not grow with the input size,
<span class="complexity">O(n)</span> means it grows linearly, and <span class="complexity">O(log n)</span> means each step halves the problem.
"Amortised" refers to the average cost over a sequence of operations, not the worst cost of a single one.
:::

**You do not need all six languages.** Follow the tab you know best and skip the rest; come back to the others
when you want to see how the same idea looks in a different language.
