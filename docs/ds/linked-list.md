---
chapter: "第 2 章"
part: "数据结构 · 线性基础"
goal: "理解节点如何用指针串成链表，掌握头插、尾插与反转，并看清链表和数组的性能分界。"
prereqs:
  - "结构体"
  - "指针或引用"
difficulty: "入门"
readingTime: "约 15 分钟"
summary:
  - "链表由节点串成，每个节点保存数据和指向下一个节点的指针；访问必须从头顺着走，所以随机访问是 O(n)。"
  - "头插只需改两个指针，是 O(1)；反转用 prev / curr / next 三个指针一次扫完，时空分别是 O(n) 与 O(1)。"
  - "数组胜在连续内存与缓存局部性，链表胜在任意位置插入删除无需整体搬移。"
nextHint: "如果只允许从一端插入和删除，链表就简化成了栈。下一章看这个受限结构如何变得既简单又好用。"
---

# 链表 Linked List

链表是**用指针把节点串起来的线性结构**：每个节点存一个值，外加一个指向下一个节点的引用。
元素在内存里不要求连续，所以插入和删除不需要搬动其他元素。

## 先建立直觉

想象一场寻宝游戏：每张纸条上写着两样东西——**一条线索**，和**下一张纸条藏在哪里**。

你只知道第一张纸条在哪。想找到第三张？只能先找到第一张，读出第二张的位置，再读出第三张的位置。
不能跳过中间的纸条。

这就是链表。每个「纸条」叫一个**节点**（node），线索就是节点里存的值，
「下一张纸条的位置」就是指向下一个节点的指针。

```mermaid
flowchart LR
  H["head"] --> A["1"]
  A -->|next| B["2"]
  B -->|next| C["3"]
  C -->|next| N["NULL"]
```

`head` 是链表的入口，指向第一个节点。最后一个节点的 `next` 指向空（在 C 里是 `NULL`，
在 Python / Rust / TypeScript 里是 `None` / `null`），表示「到头了」。

## 链表和数组到底差在哪

| | 数组 | 链表 |
| --- | --- | --- |
| 内存 | 元素**紧挨着**排在一块连续内存里 | 节点**散落**在堆上各处 |
| 按下标访问 | O(1)，一步算出地址 | O(n)，必须从头走 k 步 |
| 已知位置插入/删除 | O(n)，要搬动后面的元素 | O(1)，只改指针 |
| 额外空间 | 无 | 每个节点多存一个指针 |
| 缓存友好 | 是（相邻元素在相邻内存，CPU 预取有效） | 否（节点分散，容易缓存未命中） |

数组能 O(1) 访问，是因为元素紧挨着：只要知道首地址和元素大小，
「第 k 个元素的地址 = 首地址 + k × 元素大小」，算一下就到了。

链表放弃了这个优势，换来的是**插入和删除只改指针**。

::: warning 「已知位置」这三个字很重要
链表 O(1) 插入的前提是你**已经拿到了那个位置的节点指针**。
而「找到那个位置」本身要遍历，是 O(n)。
所以「在链表中间插入一个元素」整体还是 O(n)——只有「在头部插入」才是真的 O(1)。
:::

## 复杂度

| 操作 | 时间复杂度 | 说明 |
| --- | --- | --- |
| 头插 `push_front` | O(1) | 只改头指针 |
| 头删 `pop_front` | O(1) | 只改头指针 |
| 按下标访问 | O(n) | 必须从头走 k 步——链表最大的短板 |
| 查找 `find` | O(n) | 顺序扫描 |
| 反转 `reverse` | O(n) | 一趟遍历，原地改指针 |
| 空间 | O(n) | 每个节点多存一个指针 |

::: tip 为什么头插是 O(1) 而尾插不一定
单链表只有 `head` 指针。头插只需要改 `head`；尾插要先遍历到最后一个节点，是 O(n)。
想 O(1) 尾插就得多存一个 `tail` 指针——本教程的六份实现都只持有 `head`，只演示头插。
:::

## 复杂度

| 操作 | 时间复杂度 | 说明 |
| --- | --- | --- |
| 头插 `push_front` | <span class="complexity">O(1)</span> | 新节点指向旧头，再更新头指针 |
| 头删 `pop_front` | <span class="complexity">O(1)</span> | 头指针后移一格 |
| 查找 `find` | <span class="complexity">O(n)</span> | 从表头逐个比对，最坏扫完全表 |
| 反转 `reverse` | <span class="complexity">O(n)</span> | 每个节点只处理一次 |
| 空间 | <span class="complexity">O(n)</span> | 每个节点还要额外存一个指针 |

## 核心实现

下面六份代码是同一个单链表的六种实现，都来自仓库里可编译、可测试的源文件。
三个操作分别是头插、头删和原地反转——**反转是链表最经典的面试题**。

::: code-group

<<< @/../code/python/src/algods/ds/linked_list.py#core [Python]

<<< @/../code/c/src/ds/linked_list.c#core{c} [C]

<<< @/../code/cpp/include/algods/ds/linked_list.hpp#core{cpp} [C++]

<<< @/../code/rust/src/ds/linked_list.rs#core [Rust]

<<< @/../code/ts/src/ds/linked_list.ts#core [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/LinkedList.cs#core [C#]

:::

### 反转：链表最核心的技巧

反转的思路是**遍历一遍，把每个节点的 `next` 指针掉头**。用三个游标：

```mermaid
flowchart LR
  P["prev"] -.-> X["(空)"]
  C["curr"] --> N1["1"]
  N1 --> N2["2"]
  N2 --> N3["3"]
  N["next"] -.-> N2
```

循环体只有四行，每一步都要想清楚：

1. `next = curr.next` —— **先把后继存下来**。这一步绝对不能省：
   下一步就要改 `curr.next` 了，改完就再也找不到后面的节点。
2. `curr.next = prev` —— 指针掉头，从「指向后一个」变成「指向前一个」。
3. `prev = curr` —— `prev` 往前挪一格。
4. `curr = next` —— `curr` 也往前挪一格。

循环结束时 `curr` 已经是空了，而 `prev` 正好停在原来的尾巴上——**它就是新链表的头**。

## 数据布局

链表和栈最大的区别在数据布局：栈是一块连续内存加一个长度，
链表是「节点 + 指向节点的指针」。

::: code-group

<<< @/../code/python/src/algods/ds/linked_list.py#type [Python]

<<< @/../code/c/include/algods/ds/linked_list.h#type{c} [C]

<<< @/../code/cpp/include/algods/ds/linked_list.hpp#type{cpp} [C++]

<<< @/../code/rust/src/ds/linked_list.rs#type [Rust]

<<< @/../code/ts/src/ds/linked_list.ts#type [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/LinkedList.cs#type [C#]

:::

注意 C 的写法：节点里写的是 `struct Node *next` 而不是 `Node *next`。
原因是 `typedef` 要到那一行结束才生效，此时 `Node` 这个名字还不存在，
所以必须带上 `struct` 关键字。这是 C 的经典细节，C++ 里不需要。

## 示例

头插会让链表顺序和插入顺序**相反**：依次 `push_front(1)(2)(3)` 得到的是 `3 → 2 → 1`。

::: code-group

<<< @/../code/python/tests/test_linked_list.py#usage [Python]

<<< @/../code/c/tests/test_linked_list.c#usage{c} [C]

<<< @/../code/cpp/tests/test_linked_list.cpp#usage{cpp} [C++]

<<< @/../code/rust/tests/linked_list.rs#usage [Rust]

<<< @/../code/ts/tests/linked_list.test.ts#usage [TypeScript]

<<< @/../code/csharp/tests/AlgorithmsLearn.Tests/LinkedListTests.cs#usage [C#]

:::

以 Python 为例，执行过程是这样的：

| 步骤 | 操作 | 链表（head 在最左边） | 返回值 |
| --- | --- | --- | --- |
| 1 | `push_front(1)` | `1` | |
| 2 | `push_front(2)` | `2 → 1` | |
| 3 | `push_front(3)` | `3 → 2 → 1` | |
| 4 | `pop_front()` | `2 → 1` | `3` |
| 5 | `reverse()` | `1 → 2` | |

第 5 步之后 `find(1)` 得到 `0`，`find(2)` 得到 `1`——因为 `1` 排到了第一个。

想自己跑一遍？克隆仓库后按[环境准备](/guide/setup)里的命令运行对应语言的测试。

## 各语言差异

链表是多语言对比里差异最大的结构，因为「指向下一个节点的引用」在每种语言里有完全不同的含义。

### 节点怎么持有下一个节点

| 语言 | 写法 | 谁来释放内存 |
| --- | --- | --- |
| Python | `next: Node \| None` | 引用计数 + 垃圾回收 |
| C | `struct Node *next` | **自己** `malloc` / `free` |
| C++ | `Node *next` | 析构函数自动逐个 `delete` |
| Rust | `next: Option<Box<Node<T>>>` | `Box` 离开作用域自动释放 |
| TypeScript | `next: Node<T> \| null` | 垃圾回收 |
| C# | `Node<T>? Next` | 垃圾回收 |

### Rust 的 `Option<Box<Node<T>>>` 为什么这么写

这是 Rust 链表最值得琢磨的地方，三个词各司其职：

- **`Box`** 表示「堆上的独占指针」。链表因此形成一条**所有权链**：
  `head` 拥有第一个节点，第一个节点拥有第二个……
  所以销毁链表不需要写任何释放代码，`Box` 会顺着链条自动释放。
- **`Option`** 表示「可能没有下一个节点」。Rust 没有空指针，
  空链表就是 `head: None`，「有没有下一个」被写进了类型里，编译器强制你处理。
- **`take()`** 是关键操作：把 `Option` 里的值**搬出来**，原地留下一个 `None`。

```rust
// 必须用 take()。直接写 next: self.head 会被借用检查器拦下——
// 那等于「一边借用 self.head，一边又要移动它」。
let node = Box::new(Node { value, next: self.head.take() });
self.head = Some(node);
```

### 空链表怎么处理

和栈一样，这是六种语言分歧最大的地方：

- **Python / C++ / TypeScript / C#**：抛异常。空链表 `pop_front()` 是调用方的错误。
- **Rust**：返回 `Option<T>`。不 panic，把「可能没有值」写进类型里。
- **C**：返回 `bool`，结果通过输出参数带回。C 没有异常，错误必须靠返回值传递。

查找的失败约定也有分歧：Python / C / C++ / TypeScript / C# 用 `-1` 表示没找到，
Rust 返回 `Option<usize>`——`-1` 在无符号索引里本来就不是合法值，用 `Option` 表达更准确。

### 内存管理

这是链表比栈更麻烦的地方：栈是一整块内存，`free` 一次就完事；链表的节点是散落的，必须逐个释放。

- **C**：`linked_list_free` 顺着 `next` 一路 `free` 下去。中途把 `next` 存到局部变量再 `free`，
  否则会 use-after-free（读已释放的内存）。
- **C++**：把释放逻辑放进析构函数，离开作用域自动跑完，这叫 RAII。
  但正因如此，**必须禁掉默认的拷贝构造**——否则两个链表会指向同一批节点，析构时双重 `delete`，直接崩。
- **Rust**：`Box` 递归释放，同样不需要手写释放代码。而且 `Box` 是独占的，
  编译器从类型上就不允许你拷贝出一个「共享节点」的链表。
- **Python / TypeScript / C#**：垃圾回收，不用管。

## 为什么正确

`reverse` 的关键是一条**循环不变量**：每次循环开始前，`prev` 指向的链表已经是原链表前半段的反转，而 `curr` 指向尚未处理的第一个节点。

一轮迭代先用 `next` 记住后继，再把 `curr.next` 改指向 `prev`，然后整体前进一格。这样不变量在下一轮继续成立，且 `curr` 必然向前走一步（链表无环），循环必定终止。结束时 `prev` 正是整条链反转后的头节点。

由于只用了 `prev`、`curr`、`next` 三个指针，额外空间是 O(1)，而不是新建一条链表。

## 常见坑

::: warning 头插会让顺序反过来
依次 `push_front(1)(2)(3)` 得到的是 `3 → 2 → 1`。想要保持插入顺序，
要么改用尾插（需要 `tail` 指针），要么最后 `reverse()` 一次。
:::

::: warning 反转时忘了先存后继
`curr.next = prev` 会覆盖掉原来的后继指针。必须在改之前 `next = curr.next` 存下来，
否则遍历到一半就断链了——而且编译器不会报错，只会给你一段丢失的数据。
:::

::: warning C 的 use-after-free
`free(curr)` 之后再读 `curr->next` 就是读已释放的内存。
C 版的写法是先把 `next` 存进局部变量，再 `free(curr)`。
:::

::: warning 以为链表能按下标快速访问
`list[3]` 在链表里是 O(n)，不是 O(1)。需要频繁按下标访问就用数组；
需要频繁在中间插入删除才用链表。LRU 缓存把哈希表和链表组合起来，就是为了同时拿到两者。
:::

## 分级练习

题目按难度分档，建议先独立完成「基础」，卡住时再展开每题的提示。

### 基础

1. 实现 `push_back`（尾插）。先写出 O(n) 版本，再加一个 `tail` 指针改成 O(1)。

::: details 思路提示
1. 先写 O(n) 遍历到尾部；加 tail 指针后空链表与非空链表分别处理。
:::

### 进阶

1. 找出链表的中间节点（快慢指针）。

::: details 思路提示
1. slow 一步、fast 两步；fast 到末尾时 slow 正好在中间。
:::

### 挑战

1. 判断链表是否有环（Floyd 龟兔赛跑算法），要求 O(1) 额外空间。
2. 判断链表是否为回文：反转后半段再和前半段逐个比较。
3. 合并两个有序链表，要求 O(1) 额外空间。

::: details 思路提示
1. slow 每次一步、fast 每次两步；若 fast 追上 slow 则有环。
2. 先用快慢指针找中点，反转后半段再逐个比较。
3. 两指针各自指向两条有序链表的头，每次取较小者接到结果尾部。
:::
