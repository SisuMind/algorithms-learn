# How to Read

This tutorial is organised **like a book**: every chapter has the same rhythm, states its prerequisites and level,
and ends with a recap, graded exercises and a bridge to the next chapter. Read the sidebar top to bottom for a
complete path, or pick a route in the [Roadmap](./roadmap.md).

## The shape of every chapter

| Order | Section | What you get |
| --- | --- | --- |
| 0 | **Chapter header** | Part, prerequisites, level, reading time, and the question this chapter answers |
| 1 | **Intuition first** | An everyday analogy — the picture before the terminology |
| 2 | **Diagram** | One figure that makes the structure or flow visible |
| 3 | **Complexity / key idea** | How many steps each operation takes, and why |
| 4 | **Core implementation** | Six implementations in one tab group; switch languages freely |
| 5 | **Data layout / signature** | What it looks like in memory, or the input, output and error contract |
| 6 | **Sample** | Complete usage imported from tests, plus a step-by-step trace |
| 7 | **Language differences** | Where the same logic diverges across languages, and why |
| 8 | **Why it is correct** | A short loop-invariant or induction argument |
| 9 | **Pitfalls** | Boundary conditions and the details people get wrong |
| 10 | **Graded exercises** | Basic / intermediate / challenge, with collapsible hints |
| 11 | **Chapter recap & next** | The takeaways and how this chapter leads into the next |

## A three-pass reading method

Different goals call for different passes. On a first encounter, try this:

1. **Pass one: stop at Complexity.** Read the intuition, study the diagram, skim the complexity table — **do not touch the code yet**. Aim to explain in one sentence what it is and why it is fast.
2. **Pass two: read the implementation.** Switch to the language you know best, follow the comments line by line, then run the sample.
3. **Pass three: build it.** Solve the Basic exercises; continue to Intermediate and Challenge if you want depth. Expand a hint only when you are stuck.

::: tip About level and reading time
The `Beginner` / `Intermediate` tag and "N min" estimate are **calibrated for a first-time learner**. They set expectations, not grades.
If a chapter feels slow, check its prerequisites — the gap is usually in the previous chapter.
:::

## Prose is written once

The prose (concepts, complexity, diagrams, differences, pitfalls) is **not repeated per language**. You read one explanation
and switch to the language tab you know in "Core implementation". This is also what makes the material adaptable into a book later.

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
