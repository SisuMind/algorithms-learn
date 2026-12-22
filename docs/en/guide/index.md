# How to Read

Every page follows the same structure. Just read top to bottom:

1. **Intuition first** — an everyday analogy, before any terminology.
2. **Complexity** — how many steps each operation takes, and why it is that number.
3. **Diagram** — one picture builds intuition faster than reading code.
4. **Core implementation** — six implementations side by side in one tab group.
5. **Data layout** — what the structure looks like in memory.
6. **Sample** — complete usage plus a step-by-step trace.
7. **Language differences** — where the same logic diverges across languages, and why.
8. **Pitfalls** — boundary conditions and easy mistakes.
9. **Exercises** — write it yourself.

## Prose is written once

The prose (concepts, complexity, diagrams, pitfalls) is **not repeated per language**. You read one explanation
and switch to the language tab you know in "Core implementation".

## The code is real

Code on these pages is not typed into Markdown by hand. It is **imported** from the repository's `code/` directory:

````md
::: code-group

<<< @/../code/python/src/algods/ds/stack.py#core [Python]

<<< @/../code/rust/src/ds/stack.rs#core [Rust]

:::
````

The source file marks the ranges to display with region markers:

```python
# region core
def push(self, item: int) -> None:
    self._items.append(item)
# endregion core
```

The payoff: **change the source and the docs follow**. If a file or region is deleted or renamed,
the build fails outright instead of leaving a stale snippet in the docs.

::: tip Want to run it yourself
The source lives under `code/<language>/`, each language with its own tests.
See [Setup](./setup.md) for how to run them locally.
:::

## Region marker syntax per language

| Language | Syntax |
| --- | --- |
| Python | `# region core` … `# endregion core` |
| C / C++ / Rust / TypeScript | `// region core` … `// endregion core` |
| C# | `#region core` … `#endregion core` |

::: warning Never write the word "region" in source comments
VitePress pre-filters candidate region boundaries by "does this whole line contain the word region".
A comment like `// the boundary of this region` gets misread as the start of a region.
:::

## Switching language

There is a language switcher in the top navigation bar, right next to the light/dark theme toggle.
Chinese is the default (no path prefix); English lives under `/en/`.
Sidebar, navigation and button labels all follow.

## Coverage

See the [Roadmap](./roadmap.md) for which topics exist and how far each one is done.
