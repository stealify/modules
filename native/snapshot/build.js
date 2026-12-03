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
  console.log('[Snapshot] Compiling universal snapshot library in:', moduleDir)
  const extraFlags = isWin
    ? ['-D_WIN32', '-DLO_SNAPSHOT_BUILD_DLL', '-DLO_CORE_EXPORTS', '-D_CRT_SECURE_NO_WARNINGS']
    : ['-pthread']

  const srcPath = 'snapshot.cc'
  const objPath = 'snapshot.o'
  const libPath = 'snapshot.a'

  compile(srcPath, objPath, extraFlags)

  console.log(`[Snapshot] Creating archive ${libPath} with ${ar}...`)
  const arArgs = ['crsT', libPath, objPath]
  const arRes = spawnSync(ar, arArgs, {
    cwd: moduleDir,
    env: process.env,
    stdio: 'inherit'
  })
  if (arRes.status !== 0) {
    console.warn(`[Snapshot] Warning: Archive creation exited with code ${arRes.status}`)
  }

  console.log('[Snapshot] Snapshot library built successfully.')
}

export function clean() {
  for (const f of ['snapshot.o', 'snapshot.a']) {
    const p = path.join(moduleDir, f)
    if (fs.existsSync(p)) fs.unlinkSync(p)
  }
}

// Execute if run directly
if (process.argv[1] && (process.argv[1].endsWith('snapshot/build.js') || process.argv[1].endsWith('snapshot\\build.js'))) {
  build().catch(err => {
    console.error(err)
    process.exit(1)
  })
}

