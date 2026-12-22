import topics from './topics.json'

interface Topic {
  id: string
  title: string
  status: 'done' | 'planned'
}

interface Section {
  id: string
  title: string
  topics: Topic[]
}

/**
 * 侧边栏完全由 topics.json 生成：
 * 只有 status 为 done 的主题才会生成链接——VitePress 默认遇到死链会构建失败，
 * 所以「计划中」的主题不产出链接，避免目录里出现点不开的条目。
 */
export const sidebar = [
  {
    text: '指南',
    items: [
      { text: '如何阅读', link: '/guide/' },
      { text: '环境准备', link: '/guide/setup' },
      { text: '路线图', link: '/guide/roadmap' }
    ]
  },
  ...(topics.sections as Section[]).map((section) => ({
    text: section.title,
    collapsed: false,
    items: section.topics
      .filter((topic) => topic.status === 'done')
      .map((topic) => ({
        text: topic.title,
        link: `/${section.id}/${topic.id}`
      }))
  }))
]
