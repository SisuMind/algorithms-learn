---
chapter: "Chapter 2"
part: "Data structures · Linear foundations"
goal: "See how nodes form a chain through pointers, master front insertion and reversal, and know where lists beat arrays."
prereqs:
  - "Struct"
  - "Pointers or references"
difficulty: "Beginner"
readingTime: "~15 min"
summary:
  - "A linked list is a chain of nodes, each holding data and a pointer to the next; access walks from the head, so indexing is O(n)."
  - "push_front changes two pointers in O(1); reverse uses prev / curr / next to flip the chain in O(n) time and O(1) space."
  - "Arrays win on contiguous memory and cache locality; lists win when inserting or removing without shifting the rest."
nextHint: "Restrict insertion and deletion to one end and a linked list becomes a stack. Next: a structure that is simple and surprisingly powerful."
---

# Linked List

A linked list is a linear structure that **chains nodes together with pointers**:
each node stores a value plus a reference to the next node.
Elements don't have to be contiguous in memory, so inserting and removing never has to shift anything.

## Intuition first

Picture a treasure hunt. Each slip of paper carries two things: **a clue**, and **where the next slip is hidden**.

You only know where the first slip is. Want the third one? You have to find the first, read where the second is,
then read where the third is. You cannot skip ahead.

That is a linked list. Each slip is a **node**; the clue is the value it stores;
"where the next slip is" is the pointer to the next node.

```mermaid
flowchart LR
  H["head"] --> A["1"]
  A -->|next| B["2"]
  B -->|next| C["3"]
  C -->|next| N["NULL"]
```

`head` is the entry point: it points at the first node. The last node's `next` points at nothing
(`NULL` in C, `None` / `null` in Python / Rust / TypeScript), meaning "end of the line".

## How a linked list really differs from an array

| | Array | Linked list |
| --- | --- | --- |
| Memory | Elements sit **next to each other** in one contiguous block | Nodes are **scattered** across the heap |
| Access by index | O(1) — the address is computed directly | O(n) — walk k steps from the head |
| Insert/remove at a known position | O(n) — everything after shifts | O(1) — just rewire pointers |
| Extra space | None | One pointer per node |
| Cache friendly | Yes (neighbours are adjacent, CPU prefetch helps) | No (nodes are spread out, cache misses are common) |

An array gets O(1) access because its elements are adjacent: given the base address and the element size,
"address of element k = base + k × size". One multiplication and you are there.

A linked list gives that up in exchange for **insert and remove that only touch pointers**.

::: warning "At a known position" is doing a lot of work
The O(1) insert only applies once you **already hold a pointer to the node** at that position.
Finding that position means walking the list — O(n).
So "insert in the middle of a linked list" is still O(n) overall; only "insert at the head" is truly O(1).
:::

## Complexity

| Operation | Time complexity | Notes |
| --- | --- | --- |
| `push_front` | O(1) | Only rewires `head` |
| `pop_front` | O(1) | Only rewires `head` |
| Access by index | O(n) | Walk k steps from the head — the biggest weakness |
| `find` | O(n) | Linear scan |
| `reverse` | O(n) | One pass, rewires pointers in place |
| Space | O(n) | One extra pointer per node |

::: tip Why head insert is O(1) but tail insert isn't
A singly linked list only keeps a `head` pointer. Inserting at the head only touches `head`;
inserting at the tail means walking to the last node first — O(n).
To make tail insert O(1) you would also keep a `tail` pointer. All six implementations here keep only `head`
and demonstrate head operations.
:::

## Complexity

| Operation | Time | Why |
| --- | --- | --- |
| `push_front` | <span class="complexity">O(1)</span> | Point the new node at the old head, then update head |
| `pop_front` | <span class="complexity">O(1)</span> | Advance the head pointer |
| `find` | <span class="complexity">O(n)</span> | Scan from the head until a match |
| `reverse` | <span class="complexity">O(n)</span> | Each node is visited once |
| Space | <span class="complexity">O(n)</span> | Each node also stores one pointer |

## Core implementation

Six implementations of the same singly linked list, each imported from a compilable, tested source file.
Three operations: head insert, head remove, and in-place reversal —
**reversal is the classic linked-list interview question**.

::: code-group

<<< @/../code/python/src/algods/ds/linked_list.py#core [Python]

<<< @/../code/c/src/ds/linked_list.c#core{c} [C]

<<< @/../code/cpp/include/algods/ds/linked_list.hpp#core{cpp} [C++]

<<< @/../code/rust/src/ds/linked_list.rs#core [Rust]

<<< @/../code/ts/src/ds/linked_list.ts#core [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/LinkedList.cs#core [C#]

:::

### Reversal: the core trick

Reversing means **walking the list once and flipping every node's `next` pointer**. Three cursors:

```mermaid
flowchart LR
  P["prev"] -.-> X["(nothing)"]
  C["curr"] --> N1["1"]
  N1 --> N2["2"]
  N2 --> N3["3"]
  N["next"] -.-> N2
```

The loop body is four lines, and each one matters:

1. `next = curr.next` — **save the successor first**. This line is mandatory:
   the next line overwrites `curr.next`, after which the rest of the list is unreachable.
2. `curr.next = prev` — flip the pointer from "forward" to "backward".
3. `prev = curr` — advance `prev`.
4. `curr = next` — advance `curr`.

When the loop ends, `curr` is empty and `prev` sits on what used to be the tail — **which is now the head**.

## Data layout

The layout is where a linked list differs most from a stack: a stack is one contiguous block plus a length,
a linked list is "a node plus a pointer to the next node".

::: code-group

<<< @/../code/python/src/algods/ds/linked_list.py#type [Python]

<<< @/../code/c/include/algods/ds/linked_list.h#type{c} [C]

<<< @/../code/cpp/include/algods/ds/linked_list.hpp#type{cpp} [C++]

<<< @/../code/rust/src/ds/linked_list.rs#type [Rust]

<<< @/../code/ts/src/ds/linked_list.ts#type [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/LinkedList.cs#type [C#]

:::

Look at the C version: inside the node it says `struct Node *next`, not `Node *next`.
The `typedef` only takes effect at the end of that line, so at that point the name `Node` does not exist yet —
hence the `struct` keyword. A classic C detail; C++ does not need it.

## Sample

Head insertion reverses the order: pushing `1`, `2`, `3` at the front gives you `3 → 2 → 1`.

::: code-group

<<< @/../code/python/tests/test_linked_list.py#usage [Python]

<<< @/../code/c/tests/test_linked_list.c#usage{c} [C]

<<< @/../code/cpp/tests/test_linked_list.cpp#usage{cpp} [C++]

<<< @/../code/rust/tests/linked_list.rs#usage [Rust]

<<< @/../code/ts/tests/linked_list.test.ts#usage [TypeScript]

<<< @/../code/csharp/tests/AlgorithmsLearn.Tests/LinkedListTests.cs#usage [C#]

:::

Taking Python as an example, here is the trace:

| Step | Operation | List (head on the left) | Returned |
| --- | --- | --- | --- |
| 1 | `push_front(1)` | `1` | |
| 2 | `push_front(2)` | `2 → 1` | |
| 3 | `push_front(3)` | `3 → 2 → 1` | |
| 4 | `pop_front()` | `2 → 1` | `3` |
| 5 | `reverse()` | `1 → 2` | |

After step 5, `find(1)` returns `0` and `find(2)` returns `1`, because `1` is now first.

Want to run it yourself? Clone the repository and follow [Setup](/en/guide/setup) for your language.

## Language differences

A linked list is where the six languages diverge most, because "a reference to the next node"
means something quite different in each of them.

### How a node holds the next node

| Language | Syntax | Who frees the memory |
| --- | --- | --- |
| Python | `next: Node \| None` | Reference counting + GC |
| C | `struct Node *next` | **You** call `malloc` / `free` |
| C++ | `Node *next` | Destructor deletes each node automatically |
| Rust | `next: Option<Box<Node<T>>>` | `Box` releases when it leaves scope |
| TypeScript | `next: Node<T> \| null` | Garbage collector |
| C# | `Node<T>? Next` | Garbage collector |

### Why Rust writes `Option<Box<Node<T>>>`

This is the most interesting part of the Rust version — each word earns its place:

- **`Box`** is an owning pointer to heap memory. The list therefore forms an **ownership chain**:
  `head` owns the first node, the first node owns the second, and so on.
  Destroying the list needs no cleanup code at all — `Box` releases the whole chain automatically.
- **`Option`** means "there may be no next node". Rust has no null pointer;
  an empty list is simply `head: None`. "Is there a next node?" is part of the type, and the compiler makes you handle it.
- **`take()`** is the key operation: it **moves the value out** of an `Option`, leaving `None` behind.

```rust
// take() is required. Writing `next: self.head` fails to compile —
// that would mean borrowing self.head and moving it at the same time.
let node = Box::new(Node { value, next: self.head.take() });
self.head = Some(node);
```

### What happens on an empty list

Same divergence as with stacks:

- **Python / C++ / TypeScript / C#**: throw an exception. Popping an empty list is the caller's mistake.
- **Rust**: return `Option<T>`. No panic — "there might be no value" is part of the type.
- **C**: return `bool` and pass the result back through an output parameter.
  C has no exceptions, so errors travel through return values.

"Not found" differs too: Python / C / C++ / TypeScript / C# use `-1`,
while Rust returns `Option<usize>` — `-1` is not a valid unsigned index anyway, so `Option` is the more honest type.

### Memory management

This is where a linked list is more work than a stack: a stack is one block you `free` once,
a linked list is scattered nodes you must release one by one.

- **C**: `linked_list_free` walks `next` and `free`s each node. It saves `next` into a local first,
  otherwise reading `curr->next` after `free` is a use-after-free.
- **C++**: the cleanup lives in the destructor, which runs automatically on scope exit — that is RAII.
  But precisely because of that, **the default copy constructor must be deleted** — otherwise two lists
  point at the same nodes and the destructors double-`delete`. Crash.
- **Rust**: `Box` releases recursively, again with no manual cleanup. And because `Box` is exclusive,
  the compiler makes it impossible to copy a list into two owners of the same nodes.
- **Python / TypeScript / C#**: garbage collected, nothing to do.

## Why it is correct

The key to `reverse` is a **loop invariant**: before each iteration, `prev` points to a correctly reversed copy of the prefix already processed, and `curr` points to the first node not yet processed.

Each iteration saves `next`, redirects `curr.next` to `prev`, and advances both pointers. The invariant is restored, and because the list is acyclic `curr` must eventually reach null. At termination `prev` is the head of the fully reversed list.

Only three pointers are used, so the extra space is O(1) rather than a second list.

## Pitfalls

::: warning Head insert reverses the order
Pushing `1`, `2`, `3` at the front gives `3 → 2 → 1`. To preserve insertion order,
either insert at the tail (needs a `tail` pointer) or call `reverse()` at the end.
:::

::: warning Forgetting to save the successor when reversing
`curr.next = prev` overwrites the old successor pointer. You must save `next = curr.next` first,
otherwise the chain breaks halfway — and the compiler will not warn you; you just silently lose data.
:::

::: warning use-after-free in C
Reading `curr->next` after `free(curr)` reads released memory.
The C version stores `next` in a local variable before calling `free(curr)`.
:::

::: warning Assuming a linked list has fast index access
`list[3]` is O(n) in a linked list, not O(1). Use an array when you need index access;
use a linked list when you need frequent insert/remove in the middle.
An LRU cache combines a hash map with a linked list precisely to get both.
:::

## Graded exercises

Exercises are grouped by difficulty. Try Basic first, and expand a per-exercise hint only when stuck.

### Basic

1. Implement `push_back`. Write the O(n) version first, then add a `tail` pointer to make it O(1).

::: details Hint
1. Walk to the end for O(n); with a tail pointer, handle empty and non-empty lists separately.
:::

### Intermediate

1. Find the middle node with fast and slow pointers.

::: details Hint
1. slow advances one, fast two; when fast reaches the end slow is at the middle.
:::

### Challenge

1. Detect whether a list has a cycle (Floyd's tortoise and hare) using O(1) extra space.
2. Check whether a list is a palindrome: reverse the second half and compare element by element.
3. Merge two sorted lists using O(1) extra space.

::: details Hint
1. slow moves one step, fast two; if fast catches slow there is a cycle.
2. Find the middle with fast/slow pointers, reverse the second half, then compare node by node.
3. Point two cursors at the two heads and repeatedly append the smaller value.
:::
