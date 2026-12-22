---
chapter: "Chapter 4"
part: "Data structures · Linear structures"
goal: "Understand first-in-first-out queues and see how a ring buffer uses modulo arithmetic to keep both ends O(1)."
prereqs:
  - "Stack"
  - "Array indexing and modulo"
difficulty: "Beginner"
readingTime: "~14 min"
summary:
  - "A queue inserts at one end and removes at the other, giving first-in, first-out (FIFO) order."
  - "A ring buffer reuses array space with head and modulo, avoiding element shifts; capacity and size must be tracked separately."
  - "Python list.pop(0) is O(n), so a plain list is not a queue."
nextHint: "That finishes linear structures. Next we organize data into levels: trees first, then the special tree called a heap."
---

# Queue

A queue is a **first in, first out** (FIFO) linear structure: items enter at one end and leave at the other.

## Intuition first

Picture a coffee shop queue.

- Newcomers join at the **back**.
- The person served leaves from the **front**.
- Whoever arrived first is served first — that is FIFO.

Compare with the stack: a stack is a pile of plates where both operations happen at the top;
a queue enters at the back and exits at the front.

## The implementation on this page: a ring buffer

The naive array queue shifts every remaining element down by one on dequeue — O(n) per operation.

A ring buffer never moves data. It keeps:

- a fixed-size array
- `head`, the index of the front element
- `size`, how many elements are present

Dequeue just advances `head` with a modulo to wrap around; enqueue writes at
`(head + size) % capacity`. When full, a larger array is allocated and the elements are copied
in logical order.

| Operation | Time | Notes |
| --- | --- | --- |
| enqueue | amortised O(1) | growth is O(n) but rare |
| dequeue | O(1) | only `head` moves |
| front | O(1) | |
| empty / size | O(1) | |
| Space | O(n) | |

::: tip Why "amortised" O(1)
Growth does not happen on every enqueue; capacity doubles. Total copying over n enqueues is
about 2n, so the average is O(1). A single worst-case call really is O(n).
:::

## Diagram

```mermaid
flowchart LR
  C0["0"] --- C1["1"] --- C2["2"] --- C3["3"]
  H["head=2"] -.-> C2
  C2 -.->|"3, 2, 1"| C1
  C1 -.-> C0
  C0 -.->|"wrap"| C3
```

## Core implementation

::: code-group

<<< @/../code/python/src/algods/ds/queue.py#core [Python]

<<< @/../code/c/src/ds/queue.c#core{c} [C]

<<< @/../code/cpp/include/algods/ds/queue.hpp#core{cpp} [C++]

<<< @/../code/rust/src/ds/queue.rs#core [Rust]

<<< @/../code/ts/src/ds/queue.ts#core [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/Queue.cs#core [C#]

:::

## Data layout

::: code-group

<<< @/../code/python/src/algods/ds/queue.py#type [Python]

<<< @/../code/c/include/algods/ds/queue.h#type{c} [C]

<<< @/../code/cpp/include/algods/ds/queue.hpp#type{cpp} [C++]

<<< @/../code/rust/src/ds/queue.rs#type [Rust]

<<< @/../code/ts/src/ds/queue.ts#type [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/Queue.cs#type [C#]

:::

## Sample

::: code-group

<<< @/../code/python/tests/test_queue.py#usage [Python]

<<< @/../code/c/tests/test_queue.c#usage{c} [C]

<<< @/../code/cpp/tests/test_queue.cpp#usage{cpp} [C++]

<<< @/../code/rust/tests/queue.rs#usage [Rust]

<<< @/../code/ts/tests/queue.test.ts#usage [TypeScript]

<<< @/../code/csharp/tests/AlgorithmsLearn.Tests/QueueTests.cs#usage [C#]

:::

Step by step:

| Step | Operation | Queue (front on the left) | Returned |
| --- | --- | --- | --- |
| 1 | enqueue 1 | `[1]` | |
| 2 | enqueue 2 | `[1, 2]` | |
| 3 | enqueue 3 | `[1, 2, 3]` | |
| 4 | dequeue | `[2, 3]` | `1` |
| 5 | dequeue | `[3]` | `2` |

The dequeue order `1, 2` matches the enqueue order — FIFO, the exact opposite of a stack.

## Language differences

| Language | Growth failure / empty queue |
| --- | --- |
| Python / C++ / TypeScript / C# | throw an exception |
| Rust | returns `Option<T>`; empty is `None` |
| C | returns `bool`, result through an out-pointer |

Storage differs too: Python `list`, C++ `std::vector`, Rust `Vec<T>`, TypeScript `T[]`,
C# `T[]`, and a `malloc`-ed array in C. Only C needs an explicit `free`; the rest reclaim automatically.

## Why it is correct

A ring buffer keeps three invariants: `head` points at the front element; `size` is the number of elements; the elements occupy `(head + i) % capacity` for `i` from 0 to `size - 1`.

Enqueue writes at `(head + size) % capacity` and increments `size` — exactly after the existing elements. Dequeue reads at `head`, then advances `head` to `(head + 1) % capacity` and decrements `size`. Both touch only a constant number of variables, so both are O(1).

Storing arrivals in order and removing from `head` guarantees FIFO. On resize, copying elements starting at `head` into a fresh array and resetting `head` to zero preserves all three invariants.

## Pitfalls

::: warning Using index 0 as the front
`pop(0)` shifts everything down — O(n), and a whole sequence of operations becomes O(n²).
The ring buffer avoids moving data by tracking a `head` index.
:::

::: warning Forgetting to unwrap the ring when growing
A wrapped queue has data spanning the end and the start of the array. Growth must copy in logical
order starting at `head`; a raw `memcpy` of the whole block is wrong.
:::

::: warning Use modulo for wrapping
`head = (head + 1) % capacity`. Forget the modulo and the index runs off the end — a bug that
only appears after the queue has wrapped once.
:::

## Graded exercises

Exercises are grouped by difficulty. Try Basic first, and expand a per-exercise hint only when stuck.

### Basic

1. Add `back()` to peek at the last element.

::: details Hint
1. The back sits at (head + size - 1) % capacity.
:::

### Intermediate

1. Add `clear()` that resets the queue without freeing the array.
2. Implement a queue using two stacks (a classic interview question).

::: details Hint
1. A logical clear only resets head and size; no need to free the backing array.
2. Use in_stack for arrivals and out_stack for removals; transfer only when out_stack is empty.
:::

### Challenge

1. Use a ring buffer to build a fixed-capacity cache that drops the oldest item.

::: details Hint
1. When full, evict the element at head before writing the new one.
:::
