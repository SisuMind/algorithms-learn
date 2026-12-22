# Setup

Each language in this repository is an independent project — they don't affect each other.
Install only the one you care about.

## Common

```bash
git clone https://github.com/SisuMind/algorithms-learn.git
cd algorithms-learn
```

## Docs

The site is built with [VitePress](https://vitepress.dev/) and needs Node.js 20 or newer.

```bash
npm install
npm run docs:dev      # local preview, http://localhost:5173 by default
npm run docs:build    # build into docs/.vitepress/dist
npm run check         # verify topics.json against the actual files
```

## Python

Needs Python 3.10 or newer.

```bash
cd code/python
python -m venv .venv && source .venv/bin/activate
pip install -e ".[dev]"
pytest
```

## C

Needs CMake 3.20 or newer and any C11 compiler (gcc or clang).

```bash
cd code/c
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## C++

Needs CMake 3.20 or newer and a compiler with C++17 support.

```bash
cd code/cpp
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## Rust

Needs Rust 1.70 or newer.

```bash
cd code/rust
cargo test
```

## TypeScript

Needs Node.js 20 or newer.

```bash
cd code/ts
npm install
npm test
npm run typecheck
```

## C#

Needs .NET SDK 10.

```bash
cd code/csharp
dotnet test tests/AlgorithmsLearn.Tests/AlgorithmsLearn.Tests.csproj
```

::: info C# is verified by CI only
The C# code in this repository is not tested locally — only by GitHub Actions.
If you find a problem with the implementation, please open an issue or PR.
:::

## Directory conventions

| Path | Contents |
| --- | --- |
| `docs/` | VitePress site — Chinese pages at the root, English under `docs/en/` |
| `docs/.vitepress/topics.json` | Topic list; drives the sidebar and the coverage check |
| `code/<language>/` | That language's implementation and tests |
| `scripts/check-topics.mjs` | The validation script |

To add a topic: add an entry in `topics.json`, flip `status` to `done`,
then fill in all six implementations plus the Chinese **and** English doc pages.
`npm run check` will tell you what is still missing.
