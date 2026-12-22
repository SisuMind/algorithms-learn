# 结构体 Struct

结构体是**把几个相关的值打包成一个整体**的办法。它是最基础的复合类型。

## 先建立直觉

想象你要记录一个矩形的宽和高。不用结构体时，你得传两个独立的整数：

```python
def area(width, height): ...
```

调用方一旦把顺序写反，结果就错了，而且编译器不一定发现得了——两个参数都是整数。
结构体把这两个整数绑成一个有名字的整体：`Rectangle(width=3, height=4)`。
它被当成**一个值**来传递，顺序不可能搞混。

## 关键概念：值 vs 引用

这是本页最重要的东西，也是六种语言分歧最大的地方。

- **值语义**：赋值时整个数据被复制一份。改副本不影响原件。
  C 的 `struct`、Rust 默认的结构体、C# 的 `struct` 都是这样。
- **引用语义**：赋值时复制的是「指向同一个对象的引用」。改一个是改两个。
  Python 的类、TypeScript 的对象、C# 的 `class` 都是这样。

理解这一点，才能解释为什么 C++ 里 `a = b` 之后改 `a` 不影响 `b`，
而 Python 里 `a = b` 之后两个变量指向同一个对象。

## 本页的类型

一个 `Rectangle`，两个整数字段 `width` 和 `height`，五个操作：

| 操作 | 含义 |
| --- | --- |
| `area()` | 宽 × 高 |
| `perimeter()` | 2 × (宽 + 高) |
| `is_square()` | 宽 == 高 |
| `scaled(factor)` | 返回一个**新的**矩形，不修改原对象 |
| `equals(other)` | 逐字段比较 |

`scaled` 返回新对象而不是原地修改，这一点专门用来观察值语义和引用语义的区别。

## 图示

```mermaid
flowchart LR
  subgraph R["Rectangle 值"]
    W["width: 3"]
    H["height: 4"]
  end
  R --> A["area() = 12"]
  R --> S["scaled(2) → 新的 Rectangle(6, 8)"]
  S -.->|"原对象不变"| R
```

## 核心实现

::: code-group

<<< @/../code/python/src/algods/ds/struct.py#core [Python]

<<< @/../code/c/src/ds/struct.c#core{c} [C]

<<< @/../code/cpp/include/algods/ds/struct.hpp#core{cpp} [C++]

<<< @/../code/rust/src/ds/struct.rs#core [Rust]

<<< @/../code/ts/src/ds/struct.ts#core [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/Struct.cs#core [C#]

:::

## 数据布局

先看六个语言各自怎么定义这个复合类型。

::: code-group

<<< @/../code/python/src/algods/ds/struct.py#type [Python]

<<< @/../code/c/include/algods/ds/struct.h#type{c} [C]

<<< @/../code/cpp/include/algods/ds/struct.hpp#type{cpp} [C++]

<<< @/../code/rust/src/ds/struct.rs#type [Rust]

<<< @/../code/ts/src/ds/struct.ts#type [TypeScript]

<<< @/../code/csharp/src/AlgorithmsLearn/Struct.cs#type [C#]

:::

## 示例

::: code-group

<<< @/../code/python/tests/test_struct.py#usage [Python]

<<< @/../code/c/tests/test_struct.c#usage{c} [C]

<<< @/../code/cpp/tests/test_struct.cpp#usage{cpp} [C++]

<<< @/../code/rust/tests/struct.rs#usage [Rust]

<<< @/../code/ts/tests/struct.test.ts#usage [TypeScript]

<<< @/../code/csharp/tests/AlgorithmsLearn.Tests/StructTests.cs#usage [C#]

:::

逐步执行：

| 步骤 | 操作 | 结果 |
| --- | --- | --- |
| 1 | 创建 `Rectangle(3, 4)` | `width=3, height=4` |
| 2 | `area()` | `12` |
| 3 | `perimeter()` | `14` |
| 4 | `is_square()` | `false` |
| 5 | `scaled(2)` | 得到新矩形 `(6, 8)` |
| 6 | 再看原矩形 | 仍是 `(3, 4)`——第 5 步没改它 |

## 各语言差异

| 语言 | 复合类型 | 赋值时发生什么 |
| --- | --- | --- |
| C | `typedef struct` | 整个结构体按字节复制 |
| C++ | `struct` / `class` | 复制全部字段（除非你自定义拷贝构造） |
| Rust | `struct` + `#[derive(Clone, Copy)]` | `Copy` 是显式声明的，默认移动而非复制 |
| Python | `@dataclass` 或普通 `class` | 复制引用 |
| TypeScript | `interface` + 对象字面量 | 复制引用；类型是结构化的 |
| C# | `struct`（值类型）或 `class`（引用类型） | 取决于你选哪个 |

### C 的内存对齐

`sizeof(Rectangle)` 不一定等于两个 `int` 的大小之和。CPU 按「字」读取内存，
编译器会在字段之间插入空白（padding），让每个字段落在对齐的地址上。
有时调换字段顺序就能减小结构体的大小——这是 C 里做性能优化时的常见技巧。

### Python 的 `__slots__`

默认情况下，每个 Python 对象都带一个字典用来存属性名。
`__slots__ = ("width", "height")` 告诉解释器「只有这两个属性」，
省掉那个字典。创建上百万个小对象时差别很明显。

### TypeScript 的结构类型

TypeScript 不看「你声明了什么类型名」，只看「你有哪些字段」。
只要两个类型的形状一样，就能互相赋值。这叫**结构类型**，
和 C# / Java 那种需要显式声明继承关系的**名义类型**正相反。

### C# 的 struct 和 class

同为 `Rectangle`，写成 `struct` 时赋值会复制整个值；写成 `class` 时赋值只复制引用。
这是 C# 里最容易踩的坑之一：以为自己改的是副本，其实改的是原对象。

### Rust 的 Copy 为什么要显式声明

如果所有类型都能被悄悄复制，移动一个很大的 `Vec` 就会默默分配一份拷贝，
内存使用翻倍而代码里看不出来。所以 Rust 要求你显式写 `#[derive(Copy)]`，
等于大声宣告「这个类型足够小，按位复制没问题」。

## 常见坑

::: warning 以为赋值总是复制
Python / TypeScript / C# 的 `class` 赋值只复制引用。想复制内容要显式调用
`copy.copy`、展开运算符或 `Clone()`。
:::

::: warning C 里忘了按指针传参
把大结构体按值传给函数会复制整份数据。只读访问时应该传 `const Rectangle *`。
:::

::: warning scaled 必须是纯函数
本页约定 `scaled` 返回新对象。如果实现成原地修改，示例里的「原对象不变」断言就会失败。
:::

## 练习

1. 给 `Rectangle` 加一个 `contains(point)` 方法，判断点是否落在矩形内。
2. 实现 `intersects(other)`，判断两个矩形是否相交。
3. 在 C 里实验字段顺序，用 `sizeof` 和 `offsetof` 观察 padding 的变化。
4. 把 C# 的 `struct` 改成 `class`，观察示例里哪一条断言会失败。
