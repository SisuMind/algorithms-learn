<script setup lang="ts">
import DefaultTheme from 'vitepress/theme'
import ChapterHeader from './components/ChapterHeader.vue'
import ChapterEnd from './components/ChapterEnd.vue'
import ReadingProgress from './components/ReadingProgress.vue'

const { Layout } = DefaultTheme
</script>

<template>
  <ReadingProgress />
  <Layout>
    <template #doc-before>
      <ChapterHeader />
    </template>
    <template #doc-after>
      <ChapterEnd />
    </template>
  </Layout>
</template>
