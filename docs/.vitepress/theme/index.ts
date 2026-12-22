import DefaultTheme from 'vitepress/theme'
import type { Theme } from 'vitepress'
import Layout from './Layout.vue'
import RoadmapTable from './components/RoadmapTable.vue'
import './style.css'

const theme: Theme = {
  extends: DefaultTheme,
  Layout,
  enhanceApp({ app }) {
    // 路线图页直接 <RoadmapTable locale="zh" /> 就能用
    app.component('RoadmapTable', RoadmapTable)
  }
}

export default theme
