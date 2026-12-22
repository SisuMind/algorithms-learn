# algorithms-learn

用六种语言学算法与数据结构：**Python · C · C++ · Rust · TypeScript · C#**。

📖 在线文档：<https://sisumind.org/algorithms-learn/>

## 设计原则

**讲解只写一遍，代码六种语言各自是真的。**

文档里的代码不是手抄进 Markdown 的，而是从 `code/` 目录用 VitePress 的代码片段引用导入的。
所以你在线上看到的每一行代码，都来自仓库里能通过 CI 的源文件——改了源码，文档自动跟上；
如果引用的文件或片段被删掉，构建会直接失败，文档不会悄悄过期。

## 目录结构

```
algorithms-learn/
├── docs/                        # VitePress 站点
│   ├── .vitepress/
│   │   ├── config.mts           # 站点配置（base、搜索、导航、双语）
│   │   ├── sidebar.ts           # 由 topics.json 生成侧边栏
│   │   ├── topics.json          # 主题清单：单一索引
│   │   └── theme/               # 书卷感样式、阅读进度、章首导览、章末小结
│   ├── guide/                   # 如何阅读 / 环境准备 / 路线图
│   ├── ds/                      # 数据结构
│   └── algo/                    # 算法
├── BOOK_PLAN.md                 # 出版改造规划（书籍定位、章节重排、路线）
├── code/                        # 六语言真实源码（可编译、可测试）
│   ├── python/  pyproject.toml + src/algods/ + tests/
│   ├── c/       CMakeLists.txt + include/ + src/ + tests/
│   ├── cpp/     CMakeLists.txt + include/ + tests/
│   ├── rust/    Cargo.toml + src/ + tests/
│   ├── ts/      package.json + tsconfig.json + src/ + tests/
│   └── csharp/  *.csproj + src/ + tests/
├── scripts/check-topics.mjs     # 校验 topics.json 与实际文件一致
└── .github/workflows/           # 各语言 CI + Pages 部署
```

## 每篇文档的固定结构

按「一本书」的节奏组织，中英文完全对齐：

1. **章首导览** —— 由 frontmatter 自动生成：所属部分、前置知识、难度、阅读时长、本章目标
2. **先建立直觉 → 图示 → 复杂度** —— 先有画面，再谈术语与代价
3. **核心实现 / 数据布局 / 示例** —— 六种语言标签切换，代码全部来自 CI 验证的源文件
4. **各语言差异** —— 多语言教程真正的价值所在
5. **为什么正确** —— 用循环不变量或归纳法简明论证
6. **常见坑** —— 边界条件
7. **分级练习** —— 基础 / 进阶 / 挑战三档，每档附可展开的提示
8. **本章小结与下一章** —— 由 frontmatter 自动生成，串起整条学习路径

章节顺序按依赖递进（先树后堆、递归前置），并配有阅读进度条、复杂度胶囊和适合打印成书稿的打印样式。

## 本地开发

```bash
npm install
npm run docs:dev     # 预览文档
npm run docs:build   # 构建站点
npm run check        # 校验 topics.json 与实际文件是否一致
```

各语言怎么跑测试，见文档的[环境准备](https://sisumind.org/algorithms-learn/guide/setup)。

## 新增一个主题

1. 在 `docs/.vitepress/topics.json` 里加一条，`status` 设为 `done`
2. 写文档页 `docs/<section>/<topic>.md`
3. 补齐六种语言的实现与测试，源码里用 region 标记圈出要展示的片段
4. 跑 `npm run check`——它会告诉你还缺什么

### region 标记写法

| 语言 | 写法 |
| --- | --- |
| Python | `# region core` … `# endregion core` |
| C / C++ / Rust / TypeScript | `// region core` … `// endregion core` |
| C# | `#region core` … `#endregion core` |

每个主题需要 `core`（核心操作）和 `usage`（测试里的示例）两个片段；数据结构主题还需要
`type`（数据布局），算法主题不需要。
`.h` / `.hpp` 在文档里引用时要显式标语言（`{c}` / `{cpp}`），Shiki 认不出这两个扩展名。

## CI

每个语言一个独立工作流，按路径过滤——改哪门语言只跑哪门：

| 工作流 | 内容 |
| --- | --- |
| `ci-python.yml` | pytest |
| `ci-c.yml` / `ci-cpp.yml` | CMake 构建 + ctest |
| `ci-rust.yml` | cargo test + clippy + fmt |
| `ci-ts.yml` | tsc 类型检查 + vitest |
| `ci-csharp.yml` | dotnet test |
| `deploy.yml` | 校验 topics.json → 构建 → 部署到 GitHub Pages |

## 进度

见[路线图](https://sisumind.org/algorithms-learn/guide/roadmap)。14 个主题全部完成，
每个主题都有中英文两份文档、六种语言的真实实现与测试。代码注释统一用英文，讲解用中英文双语。
