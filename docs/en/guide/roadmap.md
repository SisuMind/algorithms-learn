# Roadmap

The topic list lives in `docs/.vitepress/topics.json`. Both the table below and the sidebar are generated from it,
so what you see here always matches the actual files. `npm run check` verifies this.

## A recommended reading order

These 14 topics are not isolated entries — they form a path with real dependencies. On a first pass, follow the main line below:

```mermaid
flowchart TD
  S["Struct<br/>how data is laid out"] --> L["Linked List<br/>connecting with pointers"]
  S --> ST["Stack<br/>one end only"]
  L --> ST
  ST --> Q["Queue<br/>in one end, out the other"]
  Q --> T["Tree<br/>from one level to many"]
  T --> H["Heap<br/>fast access to the extreme"]
  T --> G["Graph<br/>storing relationships"]
  G --> DF["DFS<br/>go as deep as possible"]
  G --> BF["BFS<br/>expand level by level"]
  S --> SO["Sorting<br/>from O(n²) to O(n log n)"]
  SO --> QS["Quicksort<br/>divide and conquer"]
  SO --> SE["Searching<br/>why sorted input matters"]
  DF --> DP["Dynamic Programming<br/>remember subproblem answers"]
  BF --> DP
```

Two rules are worth keeping in mind:

- **Structures before algorithms**: sorting, searching and traversal all rest on how data is stored. Without arrays and linked lists, it is hard to see why quicksort is fast or why binary search needs sorted input.
- **Recursion before DP**: dynamic programming is essentially "recursion with memory, written as a table". Without the call stack, the table feels arbitrary.

::: info Two planned foundations
To make the on-ramp smoother for complete beginners, two chapters are planned at the very front:
**Complexity and Asymptotic Analysis** (big-O, amortised cost, recurrences) and
**Arrays and Memory Layout** (contiguous memory, resizing, cache locality).
The amortised O(1) discussion in the Stack chapter and the ring buffer in the Queue chapter are early previews of these.
:::

## All topics

<RoadmapTable locale="en" />

## Language coverage

Every finished topic ships all six implementations, each with its own tests:

- Python
- C
- C++
- Rust
- TypeScript
- C#
