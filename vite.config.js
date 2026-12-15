import { defineConfig } from 'vite'
import react from '@vitejs/plugin-react'
import fs from 'node:fs'
import path from 'node:path'
import { spawnSync } from 'node:child_process'

const root = process.cwd()
const cppDir = path.join(root, 'cpp')
const binDir = path.join(cppDir, 'bin')
const executableName = (name) => process.platform === 'win32' ? `${name}.exe` : name

function compileIfNeeded(name) {
  fs.mkdirSync(binDir, { recursive: true })
  const source = path.join(cppDir, `${name}.cpp`)
  const output = path.join(binDir, executableName(name))
  if (!fs.existsSync(output) || fs.statSync(output).mtimeMs < fs.statSync(source).mtimeMs) {
    const result = spawnSync('g++', ['-std=c++17', '-O2', source, '-o', output], { encoding: 'utf8' })
    if (result.status !== 0) throw new Error(result.stderr || `No se pudo compilar ${name}`)
  }
  if (process.platform === 'win32') spawnSync('powershell.exe', ['-NoProfile', '-Command', `Unblock-File -LiteralPath '${output.replaceAll("'", "''")}'`])
  return output
}

function cppApiPlugin() {
  const routes = { '/api/union-find': 'union_find', '/api/antennas': 'antennas_5g', '/api/gps': 'shortest_path' }
  return {
    name: 'cpp-api-bridge',
    configureServer(server) {
      server.middlewares.use(async (req, res, next) => {
        const executable = routes[req.url]
        if (req.method !== 'POST' || !executable) return next()
        try {
          let body = ''
          for await (const chunk of req) body += chunk
          const payload = JSON.parse(body || '{}')
          const input = payload.input ?? `${payload.nodes ?? 0}\n0\nfind\n0\n`
          const outputPath = compileIfNeeded(executable)
          const result = spawnSync(outputPath, [], { input, encoding: 'utf8', timeout: 5000 })
          if (result.error || result.status !== 0) throw new Error(result.stderr || result.error?.message || 'Error ejecutando C++')
          JSON.parse(result.stdout)
          res.statusCode = 200
          res.setHeader('Content-Type', 'application/json; charset=utf-8')
          res.end(result.stdout)
        } catch (error) {
          res.statusCode = 500
          res.setHeader('Content-Type', 'application/json; charset=utf-8')
          res.end(JSON.stringify({ error: error.message }))
        }
      })
    },
  }
}

export default defineConfig({ plugins: [react(), cppApiPlugin()] })
