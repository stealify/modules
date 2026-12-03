import { fs, path, spawnSync } from '@component-manager/b8g-component'
import { ensureDevEnvironment } from '@component-manager/b8g-component/devshell'
import { emitCPPbindingFromAPIBLueprint as bindings } from '@component-manager/b8g-component/generate'
import api from './api.js'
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
    `-I${path.resolve(moduleDir, '../binding')}`,
    `-I${path.resolve(loHome, 'b8g-abi')}`,
    `-I${loHome}`
  ]
  const v8IncludeCandidates = [
    path.join(loHome, 'lib/v8/include'),
    path.join(loHome, 'v8/include')
  ]
  for (const v8Inc of v8IncludeCandidates) {
    if (fs.existsSync(v8Inc)) {
      incFlags.push(`-I${v8Inc}`)
      break
    }
  }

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

export async function build({ force = false, cacheDir = null, targetArch = 'x64' } = {}) {
  console.log('[platform-windows] Compiling Windows platform library in:', moduleDir)

  const outCacheDir = cacheDir || path.join(moduleDir, '.build-cache', targetArch)
  fs.mkdirSync(outCacheDir, { recursive: true })

  const srcPath = 'platform_windows.cc'
  const fullSrcPath = path.join(moduleDir, srcPath)
  if (force || !fs.existsSync(fullSrcPath)) {
    const generated = bindings(api)
    fs.writeFileSync(fullSrcPath, generated, 'utf-8')
    console.log('[platform-windows] Generated platform_windows.cc from api.js')
  }

  const extraFlags = isWin
    ? ['-D_WIN32', '-D_CRT_SECURE_NO_WARNINGS']
    : []

  const objPath = path.join(outCacheDir, 'platform_windows.o')
  const libPath = path.join(outCacheDir, 'platform_windows.a')

  compile(fullSrcPath, objPath, extraFlags)

  console.log(`[platform-windows] Creating archive ${libPath} with ${ar}...`)
  const arArgs = ['crsT', libPath, objPath]
  const arRes = spawnSync(ar, arArgs, {
    cwd: outCacheDir,
    env: process.env,
    stdio: 'inherit'
  })
  if (arRes.status !== 0) {
    console.warn(`[platform-windows] Warning: Archive creation exited with code ${arRes.status}`)
  }

  // Also mirror object artifact to lo/platform_windows.o for top-level runtime linker
  const topObj = path.join(loHome, 'platform_windows.o')
  try {
    fs.copyFileSync(objPath, topObj)
  } catch (err) {
    console.warn('[platform-windows] Warning: Could not mirror platform_windows.o to lo root:', err.message)
  }

  console.log('[platform-windows] Windows platform library built successfully.')
}

export function clean() {
  for (const f of ['platform_windows.o', 'platform_windows.a']) {
    const p = path.join(moduleDir, f)
    if (fs.existsSync(p)) fs.unlinkSync(p)
  }
}

if (process.argv[1] && process.argv[1].endsWith('build.js')) {
  build().catch(err => {
    console.error(err)
    process.exit(1)
  })
}
