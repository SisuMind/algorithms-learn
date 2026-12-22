---
chapter: "第 7 章"
part: "数据结构 · 图"
goal: "学会用邻接表表示有向图，理解顶点与边的存储开销，以及为什么邻边查询和判边成本取决于顶点度数。"
prereqs:
  - "链表或动态数组"
  - "集合去重"
difficulty: "进阶"
readingTime: "约 14 分钟"
summary:
  - "图由顶点集合和边集合组成；本页实现有向图，0 → 1 并不意味着 1 → 0。"
  - "邻接表只存实际存在的边，空间 O(V + E)，适合稀疏图；邻接矩阵查询边是 O(1)，但空间 O(V²)。"
  - "加边要去重，因此成本与源顶点度数有关；取邻居直接返回列表，是 O(1)。"
nextHint: "图存好了，下一步是「在图上走路」。下一章先学一路走到底的 DFS，它也是后面很多图算法的地基。"
---

# 图 Graph

图是「顶点 + 边」组成的结构。和树不同，图里没有唯一的「起点」，一个节点可以有任意多个邻居。

## 先建立直觉

把城市看成顶点，把公路看成边，就得到了一张图。

- 社交网络：人是顶点，好友关系是边。
- 地图：路口是顶点，道路是边。
- 编译依赖：模块是顶点，「A 依赖 B」是边。

数组、链表、栈、树都有清晰的「顺序」或「父子关系」。图没有——顶点只用编号标识，
「下一个」元素可以是任意多个。这是图最需要习惯的一点。

## 有向 vs 无向

本页实现的是**有向图**：边 `0 -> 1` 不代表 `1 -> 0`。
想表示无向图，就把每条边加两次（两个方向各一次）。

## 邻接表 vs 邻接矩阵

| | 邻接表 | 邻接矩阵 |
| --- | --- | --- |
| 空间 | O(V + E) | O(V²) |
| 有没有边 `u->v` | O(该顶点度数) | O(1) |
| 遍历某顶点的所有邻居 | O(度数) | O(V) |
| 适合 | 稀疏图（现实中大多数） | 稠密图、频繁查边 |

本页用邻接表：每个顶点存一份「它指向哪些顶点」的列表。

## 复杂度

| 操作 | 时间 |
| --- | --- |
| 加顶点 | O(1) 均摊 |
| 加边 | O(度数)，因为要去重 |
| 判断是否有边 | O(度数) |
| 取邻居 | O(1)（返回列表） |
| 空间 | O(V + E) |

## 图示

```mermaid
flowchart LR
  A["0"] --> B["1"]
  A --> C["2"]
  B --> D["3"]
  C --> D
  D --> A
```

## 核心实现

::: code-group

<<< @/../code/python/src/algods/ds/graph.py#core [Python]

<<< @/../code/c/src/ds/graph.c#core{c} [C]

<<< @/../code/cpp/include/algods/ds/graph.hpp#core{cpp} [C++]

<<< @/../code/rust/src/ds/graph.rs#core [Rust]

<<< @/../code/ts/src/ds/graph.ts#core [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/Graph.cs#core [C#]

:::

## 数据布局

::: code-group

<<< @/../code/python/src/algods/ds/graph.py#type [Python]

<<< @/../code/c/include/algods/ds/graph.h#type{c} [C]

<<< @/../code/cpp/include/algods/ds/graph.hpp#type{cpp} [C++]

<<< @/../code/rust/src/ds/graph.rs#type [Rust]

<<< @/../code/ts/src/ds/graph.ts#type [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/Graph.cs#type [C#]

:::

## 示例

::: code-group

<<< @/../code/python/tests/test_graph.py#usage [Python]

<<< @/../code/c/tests/test_graph.c#usage{c} [C]

<<< @/../code/cpp/tests/test_graph.cpp#usage{cpp} [C++]

<<< @/../code/rust/tests/graph.rs#usage [Rust]

<<< @/../code/ts/tests/graph.test.ts#usage [TypeScript]

<<< @/../code/csharp/tests/AlgorithmsLearn.Tests/GraphTests.cs#usage [C#]

:::

逐步执行：

| 步骤 | 操作 | 结果 |
| --- | --- | --- |
| 1 | 加 4 个顶点 | 顶点 0,1,2,3 |
| 2 | 加边 `0 -> 1` | `neighbors(0) == [1]` |
| 3 | 加边 `0 -> 2` | `neighbors(0) == [1, 2]` |
| 4 | 再加一次 `0 -> 1` | 没变化——重复边被忽略 |
| 5 | `has_edge(1, 0)` | `false`（有向！） |
| 6 | `edge_count()` | `2` |

## 各语言差异

| 语言 | 邻居列表的类型 |
| --- | --- |
| C | `int **` 加每组长度 |
| C++ | `std::vector<std::vector<int>>` |
| Rust | `Vec<Vec<usize>>` |
| Python / TypeScript / C# | 嵌套列表 / 数组 |

C 版最麻烦：每个顶点的邻居数组都要单独 `malloc`，释放时要逐个 `free` 再释放外层数组。
其他语言嵌套容器自己管理内存。

## 为什么正确

邻接表的核心约定是：`adj[u]` 恰好保存顶点 `u` 的所有出边终点，且不含重复元素。

`add_vertex(v)` 在 `v` 尚无邻接表时创建一个空列表，否则保持不变，因此顶点集合与邻接表下标一一对应。`add_edge(u, v)` 先检查 `v` 是否已在 `adj[u]` 中，不存在才追加——这保证了「无重复边」的不变量，也决定了它的耗时是 O(deg(u))。

于是 `has_edge(u, v)` 返回真，当且仅当 `v` 出现在 `adj[u]` 中；`neighbors(u)` 直接返回该列表，正是 `u` 的全部出邻居。所有边各存一次，总空间为 O(V + E)。

## 常见坑

::: warning 忘记图是有向的
`add_edge(0, 1)` 不会创建 `1 -> 0`。想要无向图必须加两次。
:::

::: warning 重复边会污染度数
`add_edge` 必须去重。否则同一条边加两次，`neighbors` 里就有两个相同值，
出度数也算错了。
:::

::: warning 顶点编号越界
顶点用 `0..n-1` 编号。传入越界的编号必须报错，不能悄悄写入内存之外。
:::

## 分级练习

题目按难度分档，建议先独立完成「基础」，卡住时再展开每题的提示。

### 基础

1. 实现 `remove_edge(from, to)`。

::: details 思路提示
1. 遍历 adj[from]，找到 to 后移除；顺便判断边是否存在。
:::

### 进阶

1. 实现加权图：在每条边上存一个权重。
2. 实现无向图：封装 `add_edge` 让它自动加两个方向。

::: details 思路提示
1. 把邻接表的值改成「(终点, 权重)」对，或另建边权字典。
2. 无向边要在两个方向各存一次，并各自去重。
:::

### 挑战

1. 判断两个顶点之间是否连通（提示：用 DFS 或 BFS）。

::: details 思路提示
1. 任选起点做一次 DFS 或 BFS，看目标顶点是否被访问到。
:::
