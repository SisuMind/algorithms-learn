# 环境准备

仓库里每种语言的代码都是独立的工程，互不影响。你只需要装自己关心的那一种。

## 通用

```bash
git clone https://github.com/SisuMind/algorithms-learn.git
cd algorithms-learn
```

## 文档

文档用 [VitePress](https://vitepress.dev/) 构建，需要 Node.js 20 以上。

```bash
npm install
npm run docs:dev      # 本地预览，默认 http://localhost:5173
npm run docs:build    # 构建到 docs/.vitepress/dist
npm run check         # 校验 topics.json 与实际文件是否一致
```

## Python

需要 Python 3.10 以上。

```bash
cd code/python
python -m venv .venv && source .venv/bin/activate
pip install -e ".[dev]"
pytest
```

## C

需要 CMake 3.20 以上和任意 C11 编译器（gcc 或 clang）。

```bash
cd code/c
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## C++

需要 CMake 3.20 以上和支持 C++17 的编译器。

```bash
cd code/cpp
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## Rust

需要 Rust 1.70 以上。

```bash
cd code/rust
cargo test
```

## TypeScript

需要 Node.js 20 以上。

```bash
cd code/ts
npm install
npm test
npm run typecheck
```

## C#

需要 .NET SDK 10。

```bash
cd code/csharp
dotnet test tests/AlgorithmsLearn.Tests/AlgorithmsLearn.Tests.csproj
```

::: info C# 目前只在 CI 里验证
本仓库的 C# 代码没有在本地跑过测试，只由 GitHub Actions 验证。
如果你发现实现有问题，欢迎提 issue 或 PR。
:::

## 目录约定

| 路径 | 内容 |
| --- | --- |
| `docs/` | VitePress 站点；中文页在根目录，英文页在 `docs/en/` |
| `docs/.vitepress/topics.json` | 主题清单，驱动侧边栏与覆盖检查 |
| `code/<语言>/` | 该语言的实现与测试 |
| `scripts/check-topics.mjs` | 校验脚本 |

新增一个主题时，在 `topics.json` 里加一条、把 `status` 改成 `done`，
再补齐六种语言的实现，以及**中英文两份**文档页，`npm run check` 会告诉你还缺什么。
