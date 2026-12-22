---
layout: home

hero:
  name: Algorithms Learn
  text: Learn algorithms and data structures in six languages
  tagline: Python · C · C++ · Rust · TypeScript · C#
  actions:
    - theme: brand
      text: Start with Stack
      link: /en/ds/stack
    - theme: alt
      text: How to read this
      link: /en/guide/

features:
  - title: Prose written once
    details: Concepts, complexity, diagrams and pitfalls are written once, not repeated per language.
  - title: The code is real
    details: Every snippet on a page is imported from compilable, tested source files in the repo — never copy-pasted.
  - title: Six languages side by side
    details: The same logic in six implementations. The differences are the whole point of a multi-language tutorial.
  - title: Change the code, the docs follow
    details: Referencing a missing file or region fails the build, so the docs can never silently go stale.
---

## How this tutorial is organised

Each topic gets one page with a fixed structure: **intuition first → complexity → diagram → core implementation → data layout → sample → language differences → pitfalls → exercises**.

The code under "Core implementation", "Data layout" and "Sample" is imported from the `code/` directory via VitePress snippet imports,
so every line you see here comes from a source file that passes CI.

## Readable from zero

Every page assumes you have **never seen this data structure before**: it starts with an everyday analogy,
introduces the terminology afterwards, explains each complexity figure ("why is it this number?"),
and comments every step of the code.

You don't need to know all six languages — read the tab you are comfortable with and skip the rest.
