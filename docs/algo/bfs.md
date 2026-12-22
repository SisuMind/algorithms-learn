# 广度优先搜索 BFS

BFS 的策略：**先访问距离 1 的所有顶点，再访问距离 2 的，然后距离 3 的……**

## 先建立直觉

往水池里扔一块石头，涟漪一圈一圈向外扩散。同一圈上的东西同时被碰到。
BFS 就是这种「按圈层扩展」的搜索。

它和 DFS 的唯一区别是待访问顶点放在什么容器里：
BFS 用**队列**（先进先出），所以先处理完这一层才进下一层；DFS 用栈，往深处走。

## 为什么 BFS 能求最短路径

队列按「距离从小到大」的顺序处理顶点。因此**第一次到达某个顶点时，走过的边数一定最少**——
这就是 BFS 能求无权图最短路径的原因。

::: warning 只对无权图成立
如果边有权重，跳数最少不等于总权重最小。那需要 Dijkstra 算法。
:::

## 复杂度

| 项目 | 值 |
| --- | --- |
| 时间 | O(V + E) |
| 空间 | O(V)，队列最多装一层的顶点 |

## 接口

输入是**邻接表**（不是图对象）。两个函数：

- `bfs(adj, start)` 返回访问顺序
- `bfs_distances(adj, start)` 返回每个顶点到起点的跳数，不可达用 `-1`（Rust 用 `None`）

## 核心实现

::: code-group

<<< @/../code/python/src/algods/algo/bfs.py#core [Python]

<<< @/../code/c/src/algo/bfs.c#core{c} [C]

<<< @/../code/cpp/include/algods/algo/bfs.hpp#core{cpp} [C++]

<<< @/../code/rust/src/algo/bfs.rs#core [Rust]

<<< @/../code/ts/src/algo/bfs.ts#core [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/Bfs.cs#core [C#]

:::

## 示例

::: code-group

<<< @/../code/python/tests/test_bfs.py#usage [Python]

<<< @/../code/c/tests/test_bfs.c#usage{c} [C]

<<< @/../code/cpp/tests/test_bfs.cpp#usage{cpp} [C++]

<<< @/../code/rust/tests/bfs.rs#usage [Rust]

<<< @/../code/ts/tests/bfs.test.ts#usage [TypeScript]

<<< @/../code/csharp/tests/AlgorithmsLearn.Tests/BfsTests.cs#usage [C#]

:::

邻接表 `[[1,2],[3],[3],[]]` 从 0 出发：

| 步骤 | 出队 | 访问顺序 | 距离 |
| --- | --- | --- | --- |
| 1 | 0 | `[0]` | d[0]=0 |
| 2 | 1 | `[0,1]` | d[1]=1，把 3 入队 |
| 3 | 2 | `[0,1,2]` | d[2]=1 |
| 4 | 3 | `[0,1,2,3]` | d[3]=2 |

顶点 3 有两条路可到（`0->1->3` 和 `0->2->3`），都是 2 跳。BFS 第一次到它时距离就是 2。

::: warning 入队时就标记 visited，不是出队时
出队时才标记的话，同一个顶点会被入队很多次（每条入边一次），队列膨胀到 O(E)，
线性搜索悄悄变成二次。这是 BFS 的经典 bug。
:::

## 各语言差异

| 语言 | 队列实现 | 不可达标记 |
| --- | --- | --- |
| C | 自己维护 head/tail 下标 | `-1` |
| C++ | `std::queue` | `-1` |
| Rust | `VecDeque` | `Option<usize>` |
| Python | `collections.deque` | `-1` |
| TypeScript / C# |  head 指针数组 / `Queue<T>` | `-1` |

::: warning `list.pop(0)` 是 O(n)
Python 列表头部删除要搬动所有元素。用它做 BFS 队列会把整体复杂度变成 O(V²)。
必须用 `collections.deque` 或下标游标。
:::

## 常见坑

::: warning 忘了标记 visited
有环的图会无限循环。
:::

::: warning 出队时才标记 visited
同一个顶点被重复入队，队列膨胀，复杂度从 O(V+E) 退化到 O(V·E)。
:::

::: warning 对带权图用 BFS 求最短路径
BFS 最小化的是**边数**，不是权重和。带权图请用 Dijkstra。
:::

## 练习

1. 实现二叉树的层序遍历（本质是 BFS）。
2. 找出无向图的连通分量。
3. 在网格里求从起点到终点的最少步数。
4. 实现「双向 BFS」并比较访问的顶点数。
