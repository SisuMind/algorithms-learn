#!/usr/bin/env node
/**
 * 校验 topics.json 与仓库实际文件是否一致。
 *
 * 规则：
 *   1. status 为 done 的主题，必须同时具备
 *      - 文档页 docs/<section>/<topic>.md
 *      - 六种语言各自的源码文件与测试文件
 *      - 源码里的 type / core 片段，以及测试里的 usage 片段
 *   2. status 为 planned 的主题，不应该存在文档页（避免目录里出现半成品）
 *   3. 文档页不能是孤立的——必须能在 topics.json 里找到对应条目
 *
 * 这样 topics.json 才是真正的单一索引：侧边栏、路线图、CI 矩阵都从它生成。
 */
import { existsSync, readFileSync, readdirSync } from 'node:fs'
import { dirname, join } from 'node:path'
import { fileURLToPath } from 'node:url'

const root = join(dirname(fileURLToPath(import.meta.url)), '..')
const topicsPath = join(root, 'docs/.vitepress/topics.json')
const topics = JSON.parse(readFileSync(topicsPath, 'utf8'))

/**
 * 每种语言的源码/测试路径模板，以及片段标记的注释风格。
 * {section} / {topic} 由 topics.json 填充；{snake} / {Pascal} 是 topic id 的
 * 两种命名变体——文件名跟着各语言的习惯走，而不是统一用 topic id。
 */
const langs = {
  python: {
    src: 'code/python/src/algods/{section}/{snake}.py',
    test: 'code/python/tests/test_{snake}.py',
    // Python 用 # 注释；region 判定按整行匹配，下面两种写法都会被识别
    markers: (name) => [`# region ${name}`, `# endregion ${name}`]
  },
  c: {
    src: 'code/c/src/{section}/{snake}.c',
    header: 'code/c/include/algods/{section}/{snake}.h',
    test: 'code/c/tests/test_{snake}.c',
    markers: (name) => [`// region ${name}`, `// endregion ${name}`]
  },
  cpp: {
    src: 'code/cpp/include/algods/{section}/{snake}.hpp',
    test: 'code/cpp/tests/test_{snake}.cpp',
    markers: (name) => [`// region ${name}`, `// endregion ${name}`]
  },
  rust: {
    src: 'code/rust/src/{section}/{snake}.rs',
    test: 'code/rust/tests/{snake}.rs',
    markers: (name) => [`// region ${name}`, `// endregion ${name}`]
  },
  ts: {
    src: 'code/ts/src/{section}/{snake}.ts',
    test: 'code/ts/tests/{snake}.test.ts',
    markers: (name) => [`// region ${name}`, `// endregion ${name}`]
  },
  csharp: {
    src: 'code/csharp/src/AlgorithmsLearn/{Pascal}.cs',
    test: 'code/csharp/tests/AlgorithmsLearn.Tests/{Pascal}Tests.cs',
    markers: (name) => [`#region ${name}`, `#endregion ${name}`]
  }
}

const errors = []
const fail = (msg) => errors.push(msg)

/** kebab-case → PascalCase，用于 C# 的文件名约定 */
const pascal = (s) => s.split('-').map((p) => p[0].toUpperCase() + p.slice(1)).join('')

/** kebab-case → snake_case。Python 模块名不能带连字符，C/C++/Rust 也习惯用下划线 */
const snake = (s) => s.replaceAll('-', '_')

const fill = (tpl, section, topic) =>
  tpl
    .replaceAll('{section}', section)
    .replaceAll('{topic}', topic)
    .replaceAll('{snake}', snake(topic))
    .replaceAll('{Pascal}', pascal(topic))

/** 片段标记必须独占一行（允许前导缩进），否则 VitePress 不会把它当成边界 */
const hasRegion = (content, marker) =>
  content.split('\n').some((line) => line.trim() === marker)

let doneCount = 0
let plannedCount = 0
const declaredPages = new Set()

for (const section of topics.sections) {
  for (const topic of section.topics) {
    const page = `docs/${section.id}/${topic.id}.md`

    if (topic.status === 'planned') {
      plannedCount++
      if (existsSync(join(root, page))) {
        fail(`「${topic.title}」标记为 planned，但已存在 ${page}——请改成 done 或删掉该页`)
      }
      continue
    }

    doneCount++
    declaredPages.add(page)

    if (!existsSync(join(root, page))) {
      fail(`「${topic.title}」标记为 done，但缺少文档页 ${page}`)
      continue
    }

    for (const [langId, spec] of Object.entries(langs)) {
      const src = fill(spec.src, section.id, topic.id)
      const test = fill(spec.test, section.id, topic.id)

      if (!existsSync(join(root, src))) {
        fail(`「${topic.title}」缺少 ${langId} 源码：${src}`)
        continue
      }
      if (!existsSync(join(root, test))) {
        fail(`「${topic.title}」缺少 ${langId} 测试：${test}`)
        continue
      }

      const srcText = readFileSync(join(root, src), 'utf8')
      const testText = readFileSync(join(root, test), 'utf8')

      // C 把结构体定义放在头文件里，type 片段在 .h 而不在 .c
      for (const name of spec.header ? ['core'] : ['type', 'core']) {
        for (const marker of spec.markers(name)) {
          if (!hasRegion(srcText, marker)) {
            fail(`${src} 缺少片段标记：${marker}`)
          }
        }
      }
      for (const marker of spec.markers('usage')) {
        if (!hasRegion(testText, marker)) {
          fail(`${test} 缺少片段标记：${marker}`)
        }
      }

      if (spec.header) {
        const header = fill(spec.header, section.id, topic.id)
        if (!existsSync(join(root, header))) {
          fail(`「${topic.title}」缺少 ${langId} 头文件：${header}`)
        } else {
          const headerText = readFileSync(join(root, header), 'utf8')
          for (const marker of spec.markers('type')) {
            if (!hasRegion(headerText, marker)) {
              fail(`${header} 缺少片段标记：${marker}`)
            }
          }
        }
      }
    }
  }
}

// 反向检查：文档目录里不能有 topics.json 没登记的页面
for (const section of topics.sections) {
  const dir = join(root, 'docs', section.id)
  if (!existsSync(dir)) continue
  for (const file of readdirSync(dir)) {
    if (!file.endsWith('.md')) continue
    const page = `docs/${section.id}/${file}`
    if (!declaredPages.has(page)) {
      fail(`${page} 未在 topics.json 中登记为 done`)
    }
  }
}

if (errors.length > 0) {
  console.error(`\n✗ topics.json 校验失败（${errors.length} 项）：\n`)
  for (const e of errors) console.error(`  - ${e}`)
  console.error('')
  process.exit(1)
}

console.log(
  `✓ topics.json 校验通过：${doneCount} 个主题已完成（六语言齐全），${plannedCount} 个计划中`
)
