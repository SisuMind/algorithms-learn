<script setup lang="ts">
import { computed } from 'vue'
import { useData } from 'vitepress'

const { page, localeIndex } = useData()
const isEn = computed(() => localeIndex.value !== 'root')
const fm = computed(() => page.value.frontmatter as Record<string, unknown>)

const labels = computed(() =>
  isEn.value
    ? {
        part: 'Part',
        prereqs: 'Before you read',
        goal: 'In this chapter',
        difficulty: 'Level',
        time: 'Reading time'
      }
    : {
        part: '所属部分',
        prereqs: '前置知识',
        goal: '本章目标',
        difficulty: '难度',
        time: '阅读时长'
      }
)

const prereqs = computed(() => {
  const value = fm.value.prereqs
  if (Array.isArray(value)) return value.map(String)
  if (typeof value === 'string' && value.trim()) return [value]
  return []
})
</script>

<template>
  <div v-if="fm.goal || fm.chapter" class="chapter-head">
    <div class="chapter-eyebrow">
      <span v-if="fm.chapter" class="chapter-number">{{ fm.chapter }}</span>
      <span v-if="fm.part" class="chapter-part">{{ fm.part }}</span>
    </div>

    <p v-if="fm.goal" class="chapter-goal">
      <span class="chapter-goal-label">{{ labels.goal }}</span>
      <span>{{ fm.goal }}</span>
    </p>

    <div class="chapter-meta">
      <span v-if="fm.difficulty" class="meta-item">
        <span class="meta-label">{{ labels.difficulty }}</span>
        {{ fm.difficulty }}
      </span>
      <span v-if="fm.readingTime" class="meta-item">
        <span class="meta-label">{{ labels.time }}</span>
        {{ fm.readingTime }}
      </span>
      <span v-if="prereqs.length" class="meta-item meta-prereqs">
        <span class="meta-label">{{ labels.prereqs }}</span>
        <span v-for="item in prereqs" :key="item" class="prereq-pill">{{ item }}</span>
      </span>
    </div>

  </div>
</template>

<style scoped>
.chapter-head {
  margin: 0 0 2em;
  padding: 1.15em 1.35em;
  border: 1px solid var(--vp-c-divider);
  border-left: 3px solid var(--vp-c-brand-1);
  border-radius: 0 12px 12px 0;
  background: var(--vp-c-bg-soft);
  font-size: 0.94em;
  line-height: 1.7;
}

.chapter-eyebrow {
  display: flex;
  align-items: center;
  flex-wrap: wrap;
  gap: 0.6em;
  margin-bottom: 0.55em;
}

.chapter-number {
  font-family: var(--vp-font-family-mono);
  font-size: 0.8em;
  font-weight: 500;
  padding: 0.12em 0.55em;
  border-radius: 999px;
  background: var(--vp-c-brand-soft);
  color: var(--vp-c-brand-1);
}

.chapter-part {
  color: var(--vp-c-text-2);
  font-size: 0.86em;
}

.chapter-goal {
  margin: 0 0 0.75em !important;
  color: var(--vp-c-text-1);
}

.chapter-goal-label {
  display: inline-block;
  font-weight: 600;
  margin-right: 0.6em;
  color: var(--vp-c-brand-1);
}

.chapter-meta {
  display: flex;
  flex-wrap: wrap;
  gap: 0.45em 1.2em;
  color: var(--vp-c-text-2);
  font-size: 0.88em;
}

.meta-item {
  display: inline-flex;
  align-items: center;
  flex-wrap: wrap;
  gap: 0.35em;
}

.meta-prereqs {
  gap: 0.3em;
}

.meta-label {
  color: var(--vp-c-text-3);
  font-size: 0.92em;
}

.prereq-pill {
  padding: 0.05em 0.5em;
  border: 1px solid var(--vp-c-divider);
  border-radius: 999px;
  background: var(--vp-c-bg);
  color: var(--vp-c-text-2);
  font-size: 0.92em;
}

@media print {
  .chapter-head {
    break-inside: avoid;
  }
}
</style>
