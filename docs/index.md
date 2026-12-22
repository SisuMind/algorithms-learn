---
layout: home

hero:
  name: Algorithms Learn
  text: 用六种语言学算法与数据结构
  tagline: Python · C · C++ · Rust · TypeScript · C#
  actions:
    - theme: brand
      text: 从栈开始
      link: /ds/stack
    - theme: alt
      text: 如何阅读
      link: /guide/

features:
  - title: 讲解只写一遍
    details: 概念、复杂度、图示、常见坑各写一份，不为每种语言重复一遍。
  - title: 代码是真的
    details: 文档里的代码片段直接引用仓库里可编译、可测试的源文件，不是复制粘贴。
  - title: 六种语言对照
    details: 同一份逻辑的六种实现并排看，差异正是多语言教程的价值所在。
  - title: 改了代码，文档自动跟上
    details: 引用不存在的文件或片段会让构建直接失败，文档不会悄悄过期。
---

## 这套教程怎么组织

每个主题一页，页面结构固定：**概念与复杂度 → 图示 → 核心实现 → 各语言差异 → 常见坑 → 练习**。

「核心实现」和「各语言差异」里的代码都通过 VitePress 的代码片段引用从 `code/` 目录导入，
所以你在这里看到的每一行代码，都来自仓库里能通过 CI 的源文件。
