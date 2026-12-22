import DefaultTheme from 'vitepress/theme'
import RoadmapTable from './components/RoadmapTable.vue'

export default {
  extends: DefaultTheme,
  enhanceApp({ app }: { app: { component: (name: string, c: unknown) => void } }) {
    // 注册成全局组件，路线图页直接 <RoadmapTable locale="zh" /> 就能用
    app.component('RoadmapTable', RoadmapTable)
  }
}
