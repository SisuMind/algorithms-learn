# 深度优先搜索 DFS

DFS 的策略一句话说完：**能走多深就走多深，走到死路才回头试下一个分支。**

## 先建立直觉

想象在迷宫里探路。你沿着一条通道一直往前，遇到岔路就选一条继续走；
走到死胡同，就退回到上一个岔路口，换一条没走过的路。

这就是 DFS。它和 BFS 的唯一区别是「待访问的顶点放在什么容器里」：
DFS 用**栈**（后进先出），所以往深处走；BFS 用队列（先进先出），所以往宽处走。

## 必须有 visited 集合

没有它，遇到环（比如 `0 -> 1 -> 2 -> 0`）就会永远绕圈。
访问一个顶点时立刻把它标记为「已访问」，之后遇到就跳过。
这是本页最重要的坑。

## 复杂度

| 项目 | 值 |
| --- | --- |
| 时间 | O(V + E) |
| 空间 | O(V) |
| 递归版栈深度 | 最坏 O(V) |

为什么是 O(V + E) 而不是 O(V)？每个顶点只访问一次，但每条边也会被检查一次。

::: warning DFS 不保证最短路径
DFS 找到的是「一条路径」，不是「最短路径」。需要最短跳数请用 BFS。
:::

## 接口

输入是**邻接表**，不是图对象：顶点的 out-neighbours 按插入顺序给出。
两种实现：`dfs_recursive` 和 `dfs_iterative`，都返回首次访问顺序。

## 核心实现

::: code-group

<<< @/../code/python/src/algods/algo/dfs.py#core [Python]

<<< @/../code/c/src/algo/dfs.c#core{c} [C]

<<< @/../code/cpp/include/algods/algo/dfs.hpp#core{cpp} [C++]

<<< @/../code/rust/src/algo/dfs.rs#core [Rust]

<<< @/../code/ts/src/algo/dfs.ts#core [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/Dfs.cs#core [C#]

:::

## 示例

::: code-group

<<< @/../code/python/tests/test_dfs.py#usage [Python]

<<< @/../code/c/tests/test_dfs.c#usage{c} [C]

<<< @/../code/cpp/tests/test_dfs.cpp#usage{cpp} [C++]

<<< @/../code/rust/tests/dfs.rs#usage [Rust]

<<< @/../code/ts/tests/dfs.test.ts#usage [TypeScript]

<<< @/../code/csharp/tests/AlgorithmsLearn.Tests/DfsTests.cs#usage [C#]

:::

对邻接表 `[[1,3],[2],[0],[]]` 从 0 出发：

| 步骤 | 当前顶点 | 动作 | 访问顺序 |
| --- | --- | --- | --- |
| 1 | 0 | 标记 0，先去邻居 1 | `[0]` |
| 2 | 1 | 标记 1，去邻居 2 | `[0, 1]` |
| 3 | 2 | 标记 2，邻居 0 已访问 | `[0, 1, 2]` |
| 4 | 回到 0 | 另一个邻居 3 | `[0, 1, 2, 3]` |

环 `0 -> 1 -> 2 -> 0` 没有导致 0 被第二次访问——visited 集合起作用了。

::: tip 迭代版为什么要倒序压栈
栈是后进先出。想让迭代版和递归版得到**相同**的访问顺序，就要把邻居倒着压进栈，
这样第一个邻居最先被弹出。本项目的测试断言两者结果一致。
:::

## 各语言差异

| 语言 | 邻接表类型 | 无效起点 |
| --- | --- | --- |
| C | `const int *const *` + 每组长度 | 返回 `false` |
| C++ | `const vector<vector<int>>&` | 抛异常 |
| Rust | `&[Vec<usize>]` | 返回 `None` |
| Python / TS / C# | 嵌套列表 / 数组 | 抛异常 |

## 常见坑

::: warning 忘了 visited 集合
有环的图会无限循环。测试里专门有一个三元环用例——去掉 visited 检查它就会挂住。
:::

::: warning 递归版栈溢出
深图会让递归版本溢出调用栈，这是迭代版存在的理由。
:::

::: warning 以为 DFS 给出最短路径
不会。它找到的第一条路径可能很长。要最短路径请用 BFS。
:::

## 练习

1. 用 DFS 检测图中是否有环。
2. 实现拓扑排序（有向无环图）。
3. 统计无向图的连通分量个数。
4. 用 DFS 求解迷宫，记录路径。
