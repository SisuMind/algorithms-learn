<script setup lang="ts">
import { computed } from 'vue'
import { useData, withBase } from 'vitepress'

interface SidebarEntry {
  text?: string
  link?: string
  items?: SidebarEntry[]
}

const { page, theme, localeIndex } = useData()
const isEn = computed(() => localeIndex.value !== 'root')
const fm = computed(() => page.value.frontmatter as Record<string, unknown>)

const summary = computed(() => {
  const value = fm.value.summary
  if (Array.isArray(value)) return value.map(String)
  if (typeof value === 'string' && value.trim()) return [value]
  return []
})

const nextChapter = computed(() => {
  const sidebar = theme.value.sidebar as unknown
  const groups: SidebarEntry[] = Array.isArray(sidebar) ? (sidebar as SidebarEntry[]) : []
  const flat: SidebarEntry[] = []
  for (const group of groups) {
    if (Array.isArray(group.items)) flat.push(...group.items.filter((item) => Boolean(item.link)))
    else if (group.link) flat.push(group)
  }
  const raw = page.value.relativePath.replace(/\.md$/, '')
  const current = isEn.value ? `/en/${raw.replace(/^en\//, '')}` : `/${raw}`
  const index = flat.findIndex((item) => item.link === current)
  return index >= 0 ? flat[index + 1] : undefined
})
</script>

<template>
  <div v-if="summary.length || nextChapter" class="chapter-end">
    <div v-if="summary.length" class="chapter-recap">
      <div class="chapter-recap-title">{{ isEn ? 'Chapter recap' : '本章小结' }}</div>
      <ul>
        <li v-for="line in summary" :key="line">{{ line }}</li>
      </ul>
    </div>

    <p v-if="fm.nextHint" class="chapter-next-hint">{{ fm.nextHint }}</p>

    <a v-if="nextChapter && nextChapter.link" class="chapter-next" :href="withBase(nextChapter.link)">
      <span class="chapter-next-label">{{ isEn ? 'Continue to' : '继续阅读' }}</span>
      <span class="chapter-next-title">{{ nextChapter.text }} →</span>
    </a>
  </div>
</template>

<style scoped>
.chapter-end {
  margin: 3.5em 0 0;
  padding-top: 1.4em;
  border-top: 1px solid var(--vp-c-divider);
}

.chapter-recap {
  border: 1px solid var(--vp-c-divider);
  border-left: 3px solid var(--vp-c-brand-1);
  border-radius: 0 12px 12px 0;
  background: var(--vp-c-bg-soft);
  padding: 1em 1.3em;
  font-size: 0.94em;
  line-height: 1.75;
}

.chapter-recap-title {
  font-weight: 600;
  color: var(--vp-c-text-1);
  margin-bottom: 0.3em;
}

.chapter-recap ul {
  margin: 0;
  padding-left: 1.3em;
  color: var(--vp-c-text-2);
}

.chapter-recap li + li {
  margin-top: 0.25em;
}

.chapter-next-hint {
  margin: 1.1em 0;
  color: var(--vp-c-text-2);
  font-size: 0.94em;
  line-height: 1.75;
}

.chapter-next {
  display: flex;
  flex-direction: column;
  gap: 0.2em;
  margin-top: 1.1em;
  padding: 0.9em 1.2em;
  border: 1px solid var(--vp-c-divider);
  border-radius: 10px;
  background: var(--vp-c-bg-soft);
  text-decoration: none !important;
  transition: border-color 0.2s ease;
}

.chapter-next:hover {
  border-color: var(--vp-c-brand-1);
}

.chapter-next-label {
  font-size: 0.8em;
  color: var(--vp-c-text-3);
}

.chapter-next-title {
  font-size: 1.02em;
  font-weight: 600;
  color: var(--vp-c-brand-1);
}

@media print {
  .chapter-end {
    break-inside: avoid;
  }
}
</style>
