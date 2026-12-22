<script setup lang="ts">
import { onMounted, onUnmounted, ref } from 'vue'

const progress = ref(0)

function update() {
  const el = document.querySelector('.VPDoc') as HTMLElement | null
  const container = el ?? document.documentElement
  const rect = container.getBoundingClientRect()
  const total = container.scrollHeight - window.innerHeight
  if (total <= 0) {
    progress.value = 100
    return
  }
  const scrolled = Math.min(Math.max(-rect.top, 0), total)
  progress.value = (scrolled / total) * 100
}

onMounted(() => {
  update()
  window.addEventListener('scroll', update, { passive: true })
  window.addEventListener('resize', update, { passive: true })
})

onUnmounted(() => {
  window.removeEventListener('scroll', update)
  window.removeEventListener('resize', update)
})
</script>

<template>
  <div class="reading-progress" role="presentation">
    <div class="reading-progress-bar" :style="{ width: `${progress}%` }" />
  </div>
</template>

<style scoped>
.reading-progress {
  position: fixed;
  top: 0;
  left: 0;
  right: 0;
  height: 2px;
  z-index: 100;
  pointer-events: none;
}

.reading-progress-bar {
  height: 100%;
  background: var(--vp-c-brand-1);
  transition: width 0.08s linear;
}
</style>
