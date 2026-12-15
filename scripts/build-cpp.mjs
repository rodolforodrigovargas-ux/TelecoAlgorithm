import fs from 'node:fs'
import path from 'node:path'
import { spawnSync } from 'node:child_process'

const root = process.cwd()
const sourceDir = path.join(root, 'cpp')
const outputDir = path.join(sourceDir, 'bin')
const suffix = process.platform === 'win32' ? '.exe' : ''
fs.mkdirSync(outputDir, { recursive: true })
for (const file of fs.readdirSync(sourceDir).filter((name) => name.endsWith('.cpp'))) {
  const name = path.basename(file, '.cpp')
  const result = spawnSync('g++', ['-std=c++17', '-O2', path.join(sourceDir, file), '-o', path.join(outputDir, `${name}${suffix}`)], { stdio: 'inherit' })
  if (result.status !== 0) process.exit(result.status ?? 1)
  if (process.platform === 'win32') spawnSync('powershell.exe', ['-NoProfile', '-Command', `Unblock-File -LiteralPath '${path.join(outputDir, `${name}${suffix}`).replaceAll("'", "''")}'`])
}
