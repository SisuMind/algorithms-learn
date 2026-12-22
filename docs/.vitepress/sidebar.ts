import topics from './topics.json'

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

export type Locale = 'zh' | 'en'

/**
 * 侧边栏完全由 topics.json 生成：
 * 只有 status 为 done 的主题才会生成链接——VitePress 默认遇到死链会构建失败，
 * 所以「计划中」的主题不产出链接，避免目录里出现点不开的条目。
 *
 * 注意链接前缀：VitePress 1.x 不会自动给链接加语言前缀
 * （只有站点标题和语言切换菜单会处理），所以英文版必须自己写 `/en/...`。
 */
function buildSidebar(locale: Locale) {
  const prefix = locale === 'en' ? '/en' : ''
  const isEn = locale === 'en'

  const guide = isEn
    ? [
        { text: 'How to Read', link: '/en/guide/' },
        { text: 'Setup', link: '/en/guide/setup' },
        { text: 'Roadmap', link: '/en/guide/roadmap' }
      ]
    : [
        { text: '如何阅读', link: '/guide/' },
        { text: '环境准备', link: '/guide/setup' },
        { text: '路线图', link: '/guide/roadmap' }
      ]

  return [
    { text: isEn ? 'Guide' : '指南', items: guide },
    ...(topics.sections as Section[]).map((section) => ({
      text: isEn ? section.titleEn : section.title,
      collapsed: false,
      items: section.topics
        .filter((topic) => topic.status === 'done')
        .map((topic) => ({
          text: isEn ? topic.titleEn : topic.title,
          link: `${prefix}/${section.id}/${topic.id}`
        }))
    }))
  ]
}

export const sidebarZh = buildSidebar('zh')
export const sidebarEn = buildSidebar('en')
