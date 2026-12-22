# 链表 Linked List

链表是**用指针把节点串起来的线性结构**：每个节点存一个值，外加一个指向下一个节点的引用。
元素在内存里不要求连续，所以插入和删除不需要搬动其他元素。

## 概念与复杂度

数组把元素摆在连续内存里，于是可以用「首地址 + 下标 × 元素大小」一步算出地址，这是 O(1) 随机访问的来源。
链表放弃了这一点：节点散落在堆上各处，只能从 `head` 出发顺着 `next` 一个一个走。

换来的是**插入删除只改指针**——只要已经拿到了目标位置的节点指针，插一个节点就是 O(1)，
不需要像数组那样把后面的元素整体往后挪。

| 操作 | 时间复杂度 | 说明 |
| --- | --- | --- |
| 头插 `push_front` | O(1) | 只改头指针 |
| 头删 `pop_front` | O(1) | 只改头指针 |
| 按下标访问 | O(n) | 必须从头走 k 步——这是链表最大的短板 |
| 查找 `find` | O(n) | 顺序扫描 |
| 反转 `reverse` | O(n) | 一趟遍历，原地改指针 |
| 已知位置插入/删除 | O(1) | 但「找到位置」本身是 O(n) |
| 空间 | O(n) | 每个节点多存一个指针 |

链表的典型用途：LRU 缓存（配合哈希表）、邻接表、栈与队列的底层实现、频繁插入删除的序列。

::: tip 为什么头插是 O(1) 而尾插不一定？
单链表只有 `head` 指针。头插只需要改 `head`；尾插要先遍历到最后一个节点，是 O(n)。
想 O(1) 尾插就得多存一个 `tail` 指针——本教程的六份实现都只持有 `head`，只演示头插。
:::

## 图示

```mermaid
flowchart LR
  H["head"] --> A["1"]
  A -->|next| B["2"]
  B -->|next| C["3"]
  C -->|next| N["NULL"]
```

## 核心实现

下面六份代码是同一个单链表的六种实现，都来自仓库里可编译、可测试的源文件。
三个操作分别是头插、头删和原地反转——反转是链表最经典的面试题。

::: code-group

<<< @/../code/python/src/algods/ds/linked_list.py#core [Python]

<<< @/../code/c/src/ds/linked_list.c#core{c} [C]

<<< @/../code/cpp/include/algods/ds/linked_list.hpp#core{cpp} [C++]

<<< @/../code/rust/src/ds/linked_list.rs#core [Rust]

<<< @/../code/ts/src/ds/linked_list.ts#core [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/LinkedList.cs#core [C#]

:::

反转的三行指针改写是链表的核心技巧，值得单独说一遍：

1. `next = curr.next` —— 先把后继存下来。**这一步不能省**，否则下一步改掉 `curr.next` 就再也找不到后面的节点了。
2. `curr.next = prev` —— 把指针掉头。
3. `prev = curr; curr = next` —— 两个游标一起往前推。

遍历结束时 `curr` 是 `None`（或 `NULL`），而 `prev` 正好停在原来的尾巴上，也就是新链表的头。

## 数据布局

链表和栈最大的区别在数据布局：栈是一块连续内存加一个长度，链表是「节点 + 指向节点的指针」。

::: code-group

<<< @/../code/python/src/algods/ds/linked_list.py#type [Python]

<<< @/../code/c/include/algods/ds/linked_list.h#type{c} [C]

<<< @/../code/cpp/include/algods/ds/linked_list.hpp#type{cpp} [C++]

<<< @/../code/rust/src/ds/linked_list.rs#type [Rust]

<<< @/../code/ts/src/ds/linked_list.ts#type [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/LinkedList.cs#type [C#]

:::

注意 C 的写法：`struct Node` 里面引用的是 `struct Node *next` 而不是 `Node *next`——
在 `typedef` 生效之前，`Node` 这个名字还不存在，所以必须带上 `struct` 关键字。
这是 C 的经典细节，C++ 里不需要。

## 用法

头插会让链表顺序和插入顺序相反：依次 `push_front(1)(2)(3)` 得到的是 `3 → 2 → 1`。

::: code-group

<<< @/../code/python/tests/test_linked_list.py#usage [Python]

<<< @/../code/c/tests/test_linked_list.c#usage{c} [C]

<<< @/../code/cpp/tests/test_linked_list.cpp#usage{cpp} [C++]

<<< @/../code/rust/tests/linked_list.rs#usage [Rust]

<<< @/../code/ts/tests/linked_list.test.ts#usage [TypeScript]

<<< @/../code/csharp/tests/AlgorithmsLearn.Tests/LinkedListTests.cs#usage [C#]

:::

## 各语言差异

链表是多语言对比里差异最大的结构，因为「指向下一个节点的引用」在每种语言里有完全不同的含义。

### 节点怎么持有下一个节点

| 语言 | 写法 | 所有权语义 |
| --- | --- | --- |
| Python | `next: Node \| None` | 引用计数 + GC，循环引用要靠分代回收兜底 |
| C | `struct Node *next` | 裸指针，节点要手动 `malloc` / `free` |
| C++ | `Node *next` | 裸指针，但可以靠析构函数自动释放 |
| Rust | `next: Option<Box<Node<T>>>` | `Box` 独占所有权，离开作用域自动释放 |
| TypeScript | `next: Node<T> \| null` | GC |
| C# | `Node<T>? Next` | GC |

### Rust 的 `Option<Box<Node<T>>>` 为什么这么写

这是 Rust 链表最值得琢磨的地方：

- `Box` 表示**独占所有权**。链表从头到尾是一条所有权链，`head` 拥有第一个节点，第一个节点拥有第二个……
  所以链表销毁时不需要写任何释放代码，`Box` 会递归 `drop` 掉整条链。
- `Option` 表示**可能没有下一个节点**。Rust 没有空指针，空链表就是 `head: None`，
  「有没有下一个」被写进了类型里，编译器强制你处理。
- `self.head.take()` 是关键操作。`take()` 把 `Option` 里的值**搬出来**并留下一个 `None`。
  如果直接读 `self.head`，借用检查器会认为你一边持有引用一边又要移动它，直接编译失败。

```rust
// push_front 里必须用 take()，不能用 self.head.clone()
let node = Box::new(Node { value, next: self.head.take() });
self.head = Some(node);
```

### 空链表怎么处理

和栈一样，这是六种语言分歧最大的地方：

- **Python / C++ / TypeScript / C#**：抛异常。空链表 `pop_front()` 是调用方的错误。
- **Rust**：返回 `Option<T>`。不 panic，把「可能没有值」写进类型里。
- **C**：返回 `bool`，通过输出参数带回结果。C 没有异常，错误必须靠返回值传递。

查找的失败约定也有分歧：Python / C / C++ / TypeScript / C# 用 `-1` 表示没找到，
Rust 返回 `Option<usize>`——`-1` 在无符号索引里本来就不是合法值，用 `Option` 表达更准确。

### 内存管理

这是链表比栈更麻烦的地方：栈是一整块内存，`free` 一次就完事；链表的节点是散落的，必须逐个释放。

- **C**：`linked_list_free` 顺着 `next` 一路 `free` 下去。中途把 `next` 存到局部变量再 `free`，
  否则会 use-after-free。
- **C++**：把释放逻辑放进析构函数，离开作用域自动跑完。这叫 RAII。
  但正因如此，**必须禁掉默认的拷贝构造**——否则两个链表会指向同一批节点，析构时双重 `delete`。
- **Rust**：`Box` 递归释放，同样不需要手写释放代码；而且 `Box` 是独占的，
  编译器从类型上就不允许你拷贝出一个「共享节点」的链表。
- **Python / TypeScript / C#**：垃圾回收，不用管。

C++ 版禁掉拷贝、Python 版用 `__slots__` 省内存、C# 版把节点类型定义成独立的 `Node<T>` 类，
这些细节都写在上面的源码里。

## 常见坑

::: warning 头插会让顺序反过来
依次 `push_front(1)(2)(3)` 得到的是 `3 → 2 → 1`。想要保持插入顺序，
要么改用尾插（需要 `tail` 指针），要么最后 `reverse()` 一次。
:::

::: warning 反转时先存后继
`curr.next = prev` 会覆盖掉原来的后继指针。必须在改之前 `next = curr.next` 存下来，
否则遍历到一半就断链了——而且编译器不会报错，只会给你一段丢失的数据。
:::

::: warning C 的 use-after-free
`free(curr)` 之后再读 `curr->next` 就是读已释放的内存。
C 版的写法是先把 `next` 存进局部变量，再 `free(curr)`。
:::

::: warning 链表没有下标访问
`list[3]` 在链表里是 O(n)，不是 O(1)。需要频繁按下标访问就用数组；
需要频繁在中间插入删除才用链表。LRU 缓存把哈希表和链表组合起来，就是为了同时拿到两者。
:::

## 练习

1. 实现 `push_back`（尾插）。先写出 O(n) 版本，再加一个 `tail` 指针改成 O(1)。
2. 判断链表是否有环（Floyd 龟兔赛跑算法），要求 O(1) 额外空间。
3. 找出链表的中间节点（快慢指针）。
4. 判断链表是否为回文：反转后半段再和前半段逐个比较。
5. 合并两个有序链表，要求 O(1) 额外空间。
