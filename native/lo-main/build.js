import { spawnSync } from 'node:child_process'
import path from 'node:path'
import fs from 'node:fs'

const isWin = process.platform === 'win32'
const currentDir = import.meta.dirname || path.dirname(new URL(import.meta.url).pathname.replace(/^\/([a-zA-Z]:)/, '$1'))
const loHome = path.resolve(currentDir, '../..')
const libDir = path.resolve(currentDir, '..')

export async function build(options = {}) {
  const cxx = process.env.CXX || 'clang++'
  const v8Flags = [
    '-DV8_COMPRESS_POINTERS',
    '-DV8_TYPED_ARRAY_MAX_SIZE_IN_HEAP=64',
    '-DV8_ALLOCATION_FOLDING',
    '-DV8_SHORT_BUILTIN_CALLS'
  ]
  const libcxxFlags = [
    `-I${path.join(loHome, 'lib/v8/third_party/libc++/src/include')}`,
    `-I${path.join(loHome, 'lib/v8/buildtools/third_party/libc++')}`,
    `-I${path.join(loHome, 'v8/third_party/libc++/src/include')}`,
    `-I${path.join(loHome, 'v8/buildtools/third_party/libc++')}`,
    '-D_LIBCPP_HARDENING_MODE=_LIBCPP_HARDENING_MODE_NONE',
    '-D_LIBCPP_DISABLE_VISIBILITY_ANNOTATIONS'
  ]
  const incFlags = [
    `-I${loHome}`,
    `-I${libDir}`,
    `-I${path.join(libDir, 'v8')}`,
    `-I${path.join(loHome, 'lib/v8/include')}`,
    `-I${path.join(loHome, 'v8/include')}`,
    `-I${currentDir}`
  ]
  const flags = [
    '-std=c++20',
    '-O3',
    ...v8Flags,
    ...libcxxFlags,
    ...incFlags,
    ...(isWin ? ['-D_WIN32', '-D_CRT_SECURE_NO_WARNINGS'] : ['-fPIC'])
  ]

  const src = path.join(currentDir, 'lo_main.cc')
  const obj = path.join(currentDir, 'lo_main.o')

  console.log(`[lo-main:build] Compiling ${src} -> ${obj}...`)
  const res = spawnSync(cxx, [...flags, '-c', src, '-o', obj], {
    cwd: currentDir,
    env: process.env,
    stdio: 'inherit'
  })

  if (res.status !== 0) {
    throw new Error(`[lo-main:build] Compilation failed with status ${res.status}`)
  }

  return { objectPath: obj }
}

export default { build }
