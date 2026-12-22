# 如何阅读

这套教程的每一页结构固定，按顺序读就行：

1. **概念与复杂度** —— 这是什么、什么时候用、时间/空间复杂度是多少。
2. **图示** —— 一张图先建立直觉，比读代码快。
3. **核心实现** —— 六种语言的实现并排放在一个标签组里，点标签切换。
4. **各语言差异** —— 同一份逻辑在不同语言里写法不同的地方，以及为什么。
5. **常见坑** —— 边界条件、容易写错的地方。
6. **练习** —— 自己动手写一遍。

## 讲解只写一遍

页面正文（概念、复杂度、图示、常见坑）**不按语言重复**。你读的是同一份讲解，
只需要在「核心实现」里切到你熟悉的语言标签。

## 代码是真的

文档里出现的代码不是手抄进 Markdown 的，而是从仓库 `code/` 目录**引用**进来的：

````md
::: code-group

<<< @/../code/python/src/algods/ds/stack.py#core [Python]

<<< @/../code/rust/src/ds/stack.rs#core [Rust]

:::
````

源码里用 region 标记圈出要展示的段落：

```python
# region core
def push(self, item: int) -> None:
    self._items.append(item)
# endregion core
```

这样做的好处是：**改了源码，文档自动跟上**。如果某个文件或片段被删掉、改名，
构建会直接报错，而不是让文档里留着一段已经不存在的代码。

::: tip 想动手改代码
源码在仓库的 `code/<语言>/` 目录下，每种语言都有独立的测试。
本地怎么跑，见[环境准备](./setup.md)。
:::

## 六种语言各自的 region 写法

| 语言 | 写法 |
| --- | --- |
| Python | `# region core` … `# endregion core` |
| C / C++ / Rust / TypeScript | `// region core` … `// endregion core` |
| C# | `#region core` … `#endregion core` |

::: warning 源码注释里别写 "region" 这个词
VitePress 判定片段边界时是按「整行含 region 字样」预筛的。
在注释里写「// 这段 region 的边界条件」会被误判成片段开始。
:::

## 覆盖进度

每个主题计划支持哪几种语言、目前完成到什么程度，见[路线图](./roadmap.md)。
