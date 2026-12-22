import { defineConfig } from 'vitepress'
import { withMermaid } from 'vitepress-plugin-mermaid'
import { sidebarEn, sidebarZh } from './sidebar'

/**
 * 站点结构：
 *   docs/*.md        中文（root locale），URL 不带前缀
 *   docs/en/*.md     英文，URL 带 /en/ 前缀
 *
 * 中文放在 root 是为了让已发布的链接（/algorithms-learn/ds/stack）保持不变。
 *
 * 注意：VitePress 1.x 不会自动给链接加语言前缀——只有站点标题和语言切换菜单会处理。
 * 所以英文 locale 的 nav / sidebar / 文档内绝对链接都必须自己写 `/en/...`。
 */
export default withMermaid(
  defineConfig({
    base: '/algorithms-learn/',
    cleanUrls: true,
    title: 'Algorithms Learn',
    description: '用六种语言学算法与数据结构：Python、C、C++、Rust、TypeScript、C#',

    // 两种语言共用的配置。各 locale 的 themeConfig 会与它浅合并。
    themeConfig: {
      search: { provider: 'local' },
      socialLinks: [{ icon: 'github', link: 'https://github.com/SisuMind/algorithms-learn' }]
    },

    // 容器标签在这里注册一次。
    //
    // 注意：不要试图在 locales.en 里覆盖这些标签——实测 VitePress 1.6.4 不支持。
    // markdown 渲染器全站只创建一次，各 locale 的 markdown.container 会互相覆盖，
    // 英文页会渲染出中文的「提示 / 注意」。所以本项目所有容器都写显式标题
    // （`::: warning 空栈 pop`），不依赖默认标签。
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
    },

    locales: {
      root: {
        label: '简体中文',
        lang: 'zh-CN',
        themeConfig: {
          nav: [
            { text: '首页', link: '/' },
            { text: '指南', link: '/guide/', activeMatch: '/guide/' },
            { text: '路线图', link: '/guide/roadmap' }
          ],
          sidebar: sidebarZh,
          outline: { level: [2, 3], label: '本页目录' },
          docFooter: { prev: '上一篇', next: '下一篇' },
          returnToTopLabel: '回到顶部',
          sidebarMenuLabel: '目录',
          darkModeSwitchLabel: '外观',
          footer: {
            message: '讲解只写一遍，代码六种语言各自可编译、可测试。',
            copyright: 'SisuMind'
          }
        }
      },

      en: {
        label: 'English',
        lang: 'en-US',
        link: '/en/',
        description: 'Learn algorithms and data structures in six languages: Python, C, C++, Rust, TypeScript, C#',
        themeConfig: {
          nav: [
            { text: 'Home', link: '/en/' },
            { text: 'Guide', link: '/en/guide/', activeMatch: '/en/guide/' },
            { text: 'Roadmap', link: '/en/guide/roadmap' }
          ],
          sidebar: sidebarEn,
          outline: { level: [2, 3], label: 'On this page' },
          docFooter: { prev: 'Previous page', next: 'Next page' },
          returnToTopLabel: 'Return to top',
          sidebarMenuLabel: 'Menu',
          darkModeSwitchLabel: 'Appearance',
          footer: {
            message: 'Prose written once; six real, compilable, tested implementations.',
            copyright: 'SisuMind'
          }
        }
      }
    }
  })
)
