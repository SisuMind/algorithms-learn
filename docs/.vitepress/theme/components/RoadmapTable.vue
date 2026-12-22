<script setup lang="ts">
/**
 * 路线图表格。中英文两套页面共用这一个组件，只靠 locale 区分，
 * 这样 topics.json 一改，两边同时更新，不会出现两种语言进度不一致。
 */
import { withBase } from 'vitepress'
import topics from '../../topics.json'

interface Topic {
  id: string
  title: string
  titleEn: string
  status: 'done' | 'planned'
}

interface Section {
  id: string
  title: string
  titleEn: string
  topics: Topic[]
}

const props = defineProps<{ locale: 'zh' | 'en' }>()

const sections = topics.sections as Section[]
const isEn = props.locale === 'en'
const prefix = isEn ? '/en' : ''

const labels = isEn
  ? { topic: 'Topic', status: 'Status', done: 'Done', planned: 'Planned' }
  : { topic: '主题', status: '状态', done: '已完成', planned: '计划中' }

const titleOf = (item: { title: string; titleEn: string }) => (isEn ? item.titleEn : item.title)
</script>

<template>
  <template v-for="section in sections" :key="section.id">
    <h2>{{ titleOf(section) }}</h2>

    <table>
      <thead>
        <tr>
          <th>{{ labels.topic }}</th>
          <th>{{ labels.status }}</th>
        </tr>
      </thead>
      <tbody>
        <tr v-for="topic in section.topics" :key="topic.id">
          <td>
            <a v-if="topic.status === 'done'" :href="withBase(`${prefix}/${section.id}/${topic.id}`)">
              {{ titleOf(topic) }}
            </a>
            <span v-else>{{ titleOf(topic) }}</span>
          </td>
          <td>{{ topic.status === 'done' ? labels.done : labels.planned }}</td>
        </tr>
      </tbody>
    </table>
  </template>
</template>
