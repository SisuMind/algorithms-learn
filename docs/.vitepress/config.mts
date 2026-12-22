import { defineConfig } from 'vitepress'
import { withMermaid } from 'vitepress-plugin-mermaid'
import { sidebar } from './sidebar'

export default withMermaid(
  defineConfig({
    // 项目站点：https://sisumind.org/algorithms-learn/
    // 用户站点 sisumind.github.io 绑了自定义域名 sisumind.org，
    // 所以 sisumind.github.io/algorithms-learn/ 会 301 跳到上面这个地址。
    // 若改用自定义子域（如 algo.sisumind.org），把这里改成 '/'
    base: '/algorithms-learn/',
    lang: 'zh-CN',
    title: 'Algorithms Learn',
    description: '用六种语言学算法与数据结构：Python、C、C++、Rust、TypeScript、C#',
    cleanUrls: true,

    themeConfig: {
      search: { provider: 'local' },
      sidebar,
      nav: [
        { text: '首页', link: '/' },
        { text: '指南', link: '/guide/', activeMatch: '/guide/' },
        { text: '路线图', link: '/guide/roadmap' }
      ],
      outline: { level: [2, 3], label: '本页目录' },
      docFooter: { prev: '上一篇', next: '下一篇' },
      returnToTopLabel: '回到顶部',
      sidebarMenuLabel: '目录',
      darkModeSwitchLabel: '外观',
      footer: {
        message: '讲解只写一遍，代码六种语言各自可编译、可测试。',
        copyright: 'SisuMind'
      },
      socialLinks: [
        { icon: 'github', link: 'https://github.com/SisuMind/algorithms-learn' }
      ]
    },

    markdown: {
      container: {
        tipLabel: '提示',
        warningLabel: '注意',
        dangerLabel: '警告',
        infoLabel: '说明',
        detailsLabel: '详细信息'
      }
    },

    // 代码片段引用的是 srcDir 之外的 code/ 目录，开发服务器需要放行
    vite: {
      server: { fs: { allow: ['..'] } }
    },

    mermaid: {
      // 浅色/深色主题由插件自动切换，这里不用固定 theme
    },

    mermaidPlugin: {
      class: 'mermaid'
    }
  })
)
