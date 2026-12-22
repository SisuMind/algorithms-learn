# 树 Tree

这里说的是**二叉搜索树**（BST）：每个节点最多两个孩子，并且满足一条简单的规则。

## 先建立直觉

想象一个「猜数字」游戏。每次猜完，对方告诉你「大了」还是「小了」，
于是你就能排除掉一半的可能性。二叉搜索树用的是同一个想法：

- 一个节点的**左子树**里所有值都比它小；
- **右子树**里所有值都比它大；
- 左右两边继续遵守同样的规则。

这条规则叫 **BST 不变量**。所有操作都靠它决定往左走还是往右走。

```mermaid
flowchart TB
  R["5"] --> L["2"]
  R --> G["9"]
  L --> LL["1"]
  L --> LR["3"]
  G --> GL["7"]
  G --> GR["11"]
```

## 复杂度

| 操作 | 时间 | 说明 |
| --- | --- | --- |
| 插入 | O(h) | h 是树的高度 |
| 查找 | O(h) | 每一步排除一半（如果树是平衡的） |
| 最小 / 最大 | O(h) | 一直往左 / 往右 |
| 中序遍历 | O(n) | 每个节点访问一次 |
| 高度 | O(n) | 最坏情况要遍历所有节点 |
| 空间 | O(n) | 每个节点一个 |

**关键提醒**：h 不一定等于 log n。如果按 1, 2, 3, ..., n 的顺序插入，
树会变成一条链，h = n-1，所有操作退化成 O(n)。这是本页最重要的坑。

## 核心实现

::: code-group

<<< @/../code/python/src/algods/ds/tree.py#core [Python]

<<< @/../code/c/src/ds/tree.c#core{c} [C]

<<< @/../code/cpp/include/algods/ds/tree.hpp#core{cpp} [C++]

<<< @/../code/rust/src/ds/tree.rs#core [Rust]

<<< @/../code/ts/src/ds/tree.ts#core [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/Tree.cs#core [C#]

:::

## 数据布局

树用真正的节点对象，每个节点持有值和左右两个孩子。

::: code-group

<<< @/../code/python/src/algods/ds/tree.py#type [Python]

<<< @/../code/c/include/algods/ds/tree.h#type{c} [C]

<<< @/../code/cpp/include/algods/ds/tree.hpp#type{cpp} [C++]

<<< @/../code/rust/src/ds/tree.rs#type [Rust]

<<< @/../code/ts/src/ds/tree.ts#type [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/Tree.cs#type [C#]

:::

## 示例

::: code-group

<<< @/../code/python/tests/test_tree.py#usage [Python]

<<< @/../code/c/tests/test_tree.c#usage{c} [C]

<<< @/../code/cpp/tests/test_tree.cpp#usage{cpp} [C++]

<<< @/../code/rust/tests/tree.rs#usage [Rust]

<<< @/../code/ts/tests/tree.test.ts#usage [TypeScript]

<<< @/../code/csharp/tests/AlgorithmsLearn.Tests/TreeTests.cs#usage [C#]

:::

逐步执行（插入 `5, 2, 9, 1, 5`）：

| 步骤 | 操作 | 树 |
| --- | --- | --- |
| 1 | insert 5 | 根是 5 |
| 2 | insert 2 | 5 的左孩子 |
| 3 | insert 9 | 5 的右孩子 |
| 4 | insert 1 | 2 的左孩子 |
| 5 | insert 5 | 已存在，什么都不做 |
| 6 | in_order() | `[1, 2, 5, 9]` |

**中序遍历**（左 → 自己 → 右）对 BST 来说永远是有序的。这不是巧合：
左子树的值都比自己小，所以先输出左子树，再输出自己，再输出右子树，正好升序。

## 各语言差异

| 语言 | 节点怎么持有孩子 | 谁来释放 |
| --- | --- | --- |
| C | `struct Node *left/right` | 自己写递归 `free` |
| C++ | `Node *left/right` + 析构函数 | RAII 自动释放 |
| Rust | `Option<Box<Node<T>>>` | `Box` 自动释放 |
| Python / TS / C# | 普通对象引用 | 垃圾回收 |

Rust 版最值得看：修改树里的节点必须用 `Option::take()` 把孩子的所有权搬出来，
否则借用检查器不允许你一边持有引用一边移动它。

C++ 版必须禁掉拷贝构造——默认拷贝会让两棵树指向同一批节点，析构时双重 delete。

## 常见坑

::: warning 有序插入会让树退化
按升序插入 1..n 得到一条链，高度 n-1，查找变成 O(n)。
这就是平衡树（AVL、红黑树）存在的原因——本页不实现它们，但你应该知道这个坑。
:::

::: warning 忘了处理空树
`min` / `max` 在空树上必须报错，不能返回 0 或随便一个值。六种语言各有自己的错误表达方式。
:::

::: warning C 里忘了释放所有节点
释放整棵树要递归：先释放左子树，再释放右子树，最后释放自己。
直接 `free(root)` 会泄漏所有其他节点。
:::

## 练习

1. 实现 `delete(value)`——这是 BST 最难的 operation，要处理三种情况。
2. 实现 `contains` 的非递归版本。
3. 实现层序遍历（用队列，见「队列」一页）。
4. 验证：插入 1..n 后高度是 n-1，并把这一点写成测试。
