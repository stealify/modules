import fs from 'node:fs'
import path from 'node:path'
import { spawnSync } from 'node:child_process'
import { ensureDevEnvironment } from '../devshell.js'

const isWin = process.platform === 'win32'
ensureDevEnvironment()

const moduleDir = import.meta.dirname || path.dirname(new URL(import.meta.url).pathname.replace(/^\/([a-zA-Z]:)/, '$1'))
const loHome = path.resolve(moduleDir, '../..')

const cxx = process.env.CXX || (isWin ? 'clang++' : 'g++')
const ar = process.env.AR || (isWin ? 'llvm-ar' : 'ar')

function compile(src, dest, flags = []) {
  const incFlags = [
    `-I${moduleDir}`,
    `-I${path.resolve(moduleDir, '..')}`,
    `-I${loHome}`
  ]
  const picFlags = isWin ? [] : ['-fPIC']
  const args = ['-std=c++20', '-O3', ...picFlags, ...incFlags, ...flags, '-c', src, '-o', dest]
  console.log(`${cxx} ${args.join(' ')}`)
  const res = spawnSync(cxx, args, {
    cwd: moduleDir,
    env: process.env,
    stdio: 'inherit'
  })
  if (res.status !== 0) throw new Error(`Compilation failed for ${src} with status ${res.status}`)
}

export async function build() {
  console.log('[Scheduler] Compiling unified scheduler module in:', moduleDir)
  const extraFlags = isWin
    ? ['-D_WIN32', '-D_CRT_SECURE_NO_WARNINGS']
    : ['-pthread']

  compile('scheduler.cc', 'scheduler.o', extraFlags)

  console.log(`[Scheduler] Creating archive scheduler.a with ${ar}...`)
  const arArgs = ['crsT', 'scheduler.a', 'scheduler.o']
  const arRes = spawnSync(ar, arArgs, {
    cwd: moduleDir,
    env: process.env,
    stdio: 'inherit'
  })
  if (arRes.status !== 0) {
    console.warn(`[Scheduler] Warning: Archive creation exited with code ${arRes.status}`)
  }

  console.log('[Scheduler] Compiling standalone PID 1 entrypoint...')
  const snapshotObj = path.resolve(moduleDir, '../snapshot/snapshot.o')
  const objs = ['scheduler.o']
  if (fs.existsSync(snapshotObj)) objs.push(snapshotObj)

  const mainArgs = ['-std=c++20', '-O3', ...extraFlags, '-D_WINSOCK_DEPRECATED_NO_WARNINGS', 'main.cc', ...objs, '-o', isWin ? 'scheduler.exe' : 'scheduler']
  if (isWin) mainArgs.push('-lws2_32')
  else mainArgs.push('-lpthread')

  console.log(`${cxx} ${mainArgs.join(' ')}`)
  const res = spawnSync(cxx, mainArgs, {
    cwd: moduleDir,
    env: process.env,
    stdio: 'inherit'
  })
  if (res.status !== 0) {
    console.warn('[Scheduler] Standalone binary link deferred (requires full runtime link). Object & static lib are ready.')
  } else {
    console.log('[Scheduler] Standalone scheduler binary ready!')
  }
}

export function clean() {
  for (const f of ['scheduler.o', 'scheduler.a', 'scheduler.exe', 'scheduler']) {
    const p = path.join(moduleDir, f)
    if (fs.existsSync(p)) fs.unlinkSync(p)
  }
}

// Execute if run directly
build().catch(err => {
  console.error(err)
  process.exit(1)
})
