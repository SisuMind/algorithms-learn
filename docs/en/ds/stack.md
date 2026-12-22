# Stack

A stack is a **last in, first out** (LIFO) linear data structure: you insert and remove only at the top.

## Intuition first

Picture a pile of plates.

- Adding a plate: only on **top**.
- Taking a plate: only from **top**.
- Want the bottom one? You have to move everything above it first.

That "one end only" rule is a stack. **The last plate you put on is the first one you take off** — hence "last in, first out".

The **top** is the only end you can operate on. The **bottom** is the element you put in first and get out last.

## Diagram

```mermaid
flowchart LR
  subgraph Stack
    direction TB
    T["3 top"]
    M["2"]
    B["1 bottom"]
    T --- M
    M --- B
  end
  P["push(4)"] --> T
  T --> Q["pop() returns 3"]
```

## The three basic operations

| Operation | What it does | Time complexity |
| --- | --- | --- |
| `push` | Put an element on top | Amortised O(1) |
| `pop` | Remove and return the top element | O(1) |
| `peek` | Look at the top without removing it | O(1) |
| `is_empty` | Is there anything in the stack? | O(1) |
| Space | Memory for n elements | O(n) |

::: tip What do "O(1)" and "amortised" mean
**O(1)** means the cost does not depend on how many elements are in the stack.
Whether it holds 3 or 3,000,000 elements, `pop` is the same single step — so it is O(1).

**O(n)** means the cost grows in proportion to the number of elements: n elements, n steps.

**Amortised O(1)** is a bit subtler — explained below.
:::

## Why `push` is *amortised* O(1)

All six implementations use a **dynamic array** underneath: one contiguous block of memory that,
when full, is replaced by a bigger one and the old contents are copied over (this is called **growing**).

- When no growth happens, `push` writes one value at the end of the array — one step, O(1).
- When growth happens, every existing element is copied — that single operation is O(n).

So why call it O(1)? Because growth **does not happen every time**. Capacity doubles: 8 → 16 → 32 → 64…

- 8 pushes: 7 without growth, the 8th copies 8 elements.
- 16 pushes: total copying is 8 + 16 = 24, not 16 × 16.
- n pushes: total copying is roughly n + n/2 + n/4 + … ≈ 2n.

In other words, **n pushes cost O(n) in total, which is O(1) per push on average**. That is what "amortised" means.

If an interviewer asks "is `push` O(1)?", the expected answer is "amortised O(1), worst case O(n) for a single call".

## Core implementation

Six implementations of the same stack, each imported from a compilable, tested source file in the repository.
Switch tabs — note that the comments in the code explain what each step does.

::: code-group

<<< @/../code/python/src/algods/ds/stack.py#core [Python]

<<< @/../code/c/src/ds/stack.c#core{c} [C]

<<< @/../code/cpp/include/algods/ds/stack.hpp#core{cpp} [C++]

<<< @/../code/rust/src/ds/stack.rs#core [Rust]

<<< @/../code/ts/src/ds/stack.ts#core [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/Stack.cs#core [C#]

:::

## Data layout

A stack only needs "one contiguous block of memory plus a current length".
Notice that the C version also stores the **capacity** explicitly — it has to decide when and how much to grow.
The other languages have a ready-made dynamic array and don't need to care.

::: code-group

<<< @/../code/python/src/algods/ds/stack.py#type [Python]

<<< @/../code/c/include/algods/ds/stack.h#type{c} [C]

<<< @/../code/cpp/include/algods/ds/stack.hpp#type{cpp} [C++]

<<< @/../code/rust/src/ds/stack.rs#type [Rust]

<<< @/../code/ts/src/ds/stack.ts#type [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/Stack.cs#type [C#]

:::

## Sample

Each of these is a complete usage sample (excerpted from that language's test file, so CI really runs it).
The rule is simple: **the order of `pop` is the reverse of the order of `push`**.

::: code-group

<<< @/../code/python/tests/test_stack.py#usage [Python]

<<< @/../code/c/tests/test_stack.c#usage{c} [C]

<<< @/../code/cpp/tests/test_stack.cpp#usage{cpp} [C++]

<<< @/../code/rust/tests/stack.rs#usage [Rust]

<<< @/../code/ts/tests/stack.test.ts#usage [TypeScript]

<<< @/../code/csharp/tests/AlgorithmsLearn.Tests/StackTests.cs#usage [C#]

:::

Taking Python as an example, here is the trace:

| Step | Operation | Stack contents (bottom on the left) | Returned |
| --- | --- | --- | --- |
| 1 | `push(1)` | `[1]` | |
| 2 | `push(2)` | `[1, 2]` | |
| 3 | `push(3)` | `[1, 2, 3]` | |
| 4 | `peek()` | `[1, 2, 3]` | `3` |
| 5 | `pop()` | `[1, 2]` | `3` |
| 6 | `pop()` | `[1]` | `2` |
| 7 | `pop()` | `[]` | `1` |

Steps 5–7 yield `3, 2, 1` — exactly the reverse of the `1, 2, 3` we pushed. That is LIFO.

Want to run it yourself? Clone the repository and follow [Setup](/en/guide/setup) for your language.

## Language differences

This is the real value of a multi-language tutorial — the same stack, six quite different treatments.

### How the stack holds arbitrary types

| Language | Approach | Notes |
| --- | --- | --- |
| Python | Type hint `list[int]` | Just a hint for humans and tools; **not checked at runtime** |
| C | No generics, `int` only | Store anything else and you need a copy of the code, or `void*` |
| C++ | Template `Stack<T>` | The compiler emits one copy of the code per type |
| Rust | Generic `Stack<T>` | Monomorphised at compile time, zero runtime cost |
| TypeScript | Generic `<T>` | Erased at compile time; no type information at runtime |
| C# | Generic `Stack<T>` | Full generic type information is kept at runtime |

### What happens on an empty stack

This is where the six languages diverge most. **Popping an empty stack is the most common bug**,
so every language has to decide how to express "it failed":

- **Python / C++ / TypeScript / C#**: throw an exception. Popping an empty stack is the caller's mistake.
- **Rust**: return `Option<T>`. No panic — "there might be no value" is part of the return type,
  and the compiler **forces** you to handle it. You cannot quietly ignore it.
- **C**: return `bool` and hand the real result back through a pointer parameter.
  C has no exceptions, so errors travel through return values.

```rust
// Rust: you must write both match arms; forgetting None does not compile
let mut s = Stack::new();
match s.pop() {
    Some(v) => println!("got {v}"),
    None => println!("the stack is empty"),
}
```

### Who manages memory

- **C**: you call `malloc` / `realloc` / `free` yourself. Forget `free` and you leak; the compiler will not tell you.
- **Rust / C++**: memory is released automatically when the object leaves scope (RAII / `Drop`).
- **Python / TypeScript / C#**: garbage collected, nothing to do.

The C version grows with `realloc`, and on failure returns `false` while **leaving the original data untouched**.
There is a trap here: on failure `realloc` returns `NULL` but **does not** free the original block.
Writing `s->data = realloc(s->data, ...)` would overwrite the only pointer to that memory and leak it forever —
so you must catch the result in a temporary pointer first and assign only on success.

## Pitfalls

::: warning Popping an empty stack
The most common bug. Always check for empty before operating; all six test suites cover this.
:::

::: warning Forgetting to free (C)
Every `stack_init` needs a matching `stack_free`. C has no automatic reclamation,
and in a long-running service this is a real memory leak.
:::

::: warning Saying "O(1)" instead of "amortised O(1)"
A single `push` is O(n) in the worst case (growth copies everything),
but n pushes cost O(n) in total, so the amortised cost is O(1).
:::

::: warning Putting the top at the front of the array
If the top is index 0 (`insert(0, x)` / `pop(0)`), every operation shifts all elements and becomes O(n).
The top belongs at the **end** of the array.
:::

## Exercises

1. Use a stack to check whether a bracket string is balanced: `"([]){}"` is valid, `"([)]"` is not.
2. Implement a queue using two stacks.
3. Evaluate postfix expressions with a stack, e.g. `"3 4 +"` gives 7.
4. Monotonic stack: for each element, find the first larger element to its right.
