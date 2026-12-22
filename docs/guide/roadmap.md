<script setup>
import { withBase } from 'vitepress'
import topics from '../.vitepress/topics.json'
</script>

# 路线图

主题清单定义在 `docs/.vitepress/topics.json`，本页和侧边栏都由它生成，
所以这里看到的一定和实际文件一致。

<template v-for="section in topics.sections" :key="section.id">

## {{ section.title }}

<table>
  <thead>
    <tr>
      <th>主题</th>
      <th>状态</th>
    </tr>
  </thead>
  <tbody>
    <tr v-for="topic in section.topics" :key="topic.id">
      <td>
        <a v-if="topic.status === 'done'" :href="withBase(`/${section.id}/${topic.id}`)">{{ topic.title }}</a>
        <span v-else>{{ topic.title }}</span>
      </td>
      <td>{{ topic.status === 'done' ? '已完成' : '计划中' }}</td>
    </tr>
  </tbody>
</table>

</template>

## 语言覆盖

每个已完成的主题都提供全部六种语言的实现：

- Python
- C
- C++
- Rust
- TypeScript
- C#
