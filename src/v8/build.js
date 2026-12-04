/**
 * @file lo/lib/v8/build.js
 * @description Encapsulated V8 component build orchestration for Awesome OS.
 *              Manages V8 bindings compilation, diagnostics, archive generation,
 *              and V8 engine artifacts (v8_monolith.lib / libv8_monolith.a).
 */

import {
  fs,
  path,
  spawnSync,
  fileURLToPath,
  compileCxx,
  createArchive,
  ensureDevEnvironment,
  ensureComponentStubs,
  platformDetection,
  b8gHome,
  loHome
} from '@component-manager/b8g-component'

ensureDevEnvironment()

const isWin = platformDetection.isWin
const isMac = platformDetection.isMac
const isLinux = platformDetection.isLinux
const targetOS = platformDetection.targetOS
const targetArch = platformDetection.targetArch

const moduleDir = path.dirname(fileURLToPath(import.meta.url))

export const V8_VERSION = '15.3'
export const V8_REPO = 'just-js/v8'

/**
 * Resolves all header search directories for V8 and vendored libc++
 */
export function getV8IncludePaths() {
  const candidates = [
    path.join(moduleDir, 'include'),
    path.join(loHome, 'v8/include'),
    ...(isWin ? [
      path.join(moduleDir, 'third_party/libc++/src/include'),
      path.join(moduleDir, 'buildtools/third_party/libc++')
    ] : []),
    moduleDir,
    path.join(loHome, 'b8g-abi'),
    path.join(loHome, 'lib'),
    loHome
  ]
  return candidates.filter(p => fs.existsSync(p))
}

/**
 * Resolves the path to the prebuilt / compiled V8 monolithic library artifact
 */
export function getV8MonolithPath() {
  const libName = isWin ? 'v8_monolith.lib' : 'libv8_monolith.a'
  const searchPaths = [
    path.join(moduleDir, libName),
    path.join(loHome, 'v8', libName)
  ]
  return searchPaths.find(p => fs.existsSync(p)) || path.join(moduleDir, libName)
}

/**
 * Ensures V8 build artifacts exist; downloads prebuilt releases if missing
 */
export async function ensureV8Artifacts(options = {}) {
  const monolithPath = getV8MonolithPath()
  const includeDir = path.join(moduleDir, 'include')

  if (fs.existsSync(monolithPath) && fs.existsSync(includeDir)) {
    return { monolithPath, includeDir, cached: true }
  }

  console.log(`[v8:artifacts] Monolith or include missing at ${moduleDir}. Attempting download...`)

  const osName = targetOS
  const archName = targetArch
  const curlExe = isWin ? 'curl.exe' : 'curl'

  // Download headers if missing
  if (!fs.existsSync(includeDir)) {
    const incUrl = `https://github.com/${V8_REPO}/releases/download/${V8_VERSION}/include.tar.gz`
    const tarFile = path.join(moduleDir, 'include.tar.gz')
    console.log(`[v8:artifacts] Downloading headers from ${incUrl}...`)
    const res = spawnSync(curlExe, ['-L', '-o', tarFile, incUrl], { cwd: moduleDir, stdio: 'inherit' })
    if (res.status === 0 && fs.existsSync(tarFile)) {
      spawnSync('tar', ['-xzf', 'include.tar.gz'], { cwd: moduleDir, stdio: 'inherit' })
      try { fs.unlinkSync(tarFile) } catch { }
    }
  }

  // Download monolithic library if missing
  if (!fs.existsSync(monolithPath)) {
    if (isWin) {
      const libUrl = `https://github.com/${V8_REPO}/releases/download/${V8_VERSION}/libv8_monolith-${osName}-${archName}.zip`
      const zipFile = path.join(moduleDir, 'v8_monolith.zip')
      console.log(`[v8:artifacts] Downloading Windows V8 monolith from ${libUrl}...`)
      const res = spawnSync(curlExe, ['-L', '-o', zipFile, libUrl], { cwd: moduleDir, stdio: 'inherit' })
      if (res.status === 0 && fs.existsSync(zipFile)) {
        spawnSync('tar', ['-xf', 'v8_monolith.zip'], { cwd: moduleDir, stdio: 'inherit' })
        try { fs.unlinkSync(zipFile) } catch { }
      }
    } else {
      const libUrl = `https://github.com/${V8_REPO}/releases/download/${V8_VERSION}/libv8_monolith-${osName}-${archName}.a.gz`
      const gzFile = path.join(moduleDir, 'libv8_monolith.a.gz')
      console.log(`[v8:artifacts] Downloading Unix V8 monolith from ${libUrl}...`)
      const res = spawnSync(curlExe, ['-L', '-o', gzFile, libUrl], { cwd: moduleDir, stdio: 'inherit' })
      if (res.status === 0 && fs.existsSync(gzFile)) {
        spawnSync('gzip', ['-d', 'libv8_monolith.a.gz'], { cwd: moduleDir, stdio: 'inherit' })
      }
    }
  }

  return { monolithPath, includeDir, cached: false }
}

/**
 * Generates ABI stubs, interface definitions (.ifs, .def), and machine-code-free import libraries
 */
export async function stubs(options = {}) {
  ensureDevEnvironment()
  console.log(`[v8:stubs] Ensuring ABI stubs & interfaces for lib/v8 in ${moduleDir}...`)
  return await ensureComponentStubs(moduleDir, {
    platform: targetOS,
    arch: targetArch,
    force: options.force ?? false,
    ...options
  })
}

/**
 * Standard awesome-os-component build function
 */
export async function build(options = {}) {
  console.log(`[v8:component] Building V8 component in ${moduleDir}...`)

  // 1. Ensure ABI stubs & interfaces are generated for all related files in lib/v8
  await stubs(options)

  // 2. Ensure monolithic library & headers exist
  await ensureV8Artifacts(options)

  const includes = getV8IncludePaths()
  const v8Defines = [
    '-DV8_COMPRESS_POINTERS',
    '-DV8_TYPED_ARRAY_MAX_SIZE_IN_HEAP=64',
    '-DV8_ALLOCATION_FOLDING',
    '-DV8_SHORT_BUILTIN_CALLS',
    '-DV8_HAS_V8=1',
    '-D_LIBCPP_HARDENING_MODE=_LIBCPP_HARDENING_MODE_NONE',
    '-D_LIBCPP_DISABLE_VISIBILITY_ANNOTATIONS'
  ]
  const platformDefines = isWin
    ? ['-D_WIN32', '-D_CRT_SECURE_NO_WARNINGS']
    : []

  const userFlags = isWin ? [] : ['-pthread']

  const arch = options.targetArch || (isWin ? 'x64' : 'x64')
  const cacheDir = options.cacheDir || path.join(moduleDir, '.build-cache', arch)
  fs.mkdirSync(cacheDir, { recursive: true })

  const compileOpts = {
    cwd: moduleDir,
    includes,
    defines: [...platformDefines, ...v8Defines],
    flags: userFlags
  }

  const diagSrc = fs.existsSync(path.join(moduleDir, 'v8_diagnostics.cc')) ? 'v8_diagnostics.cc' : 'v8.cc'
  const bindSrc = fs.existsSync(path.join(moduleDir, 'v8_binding.cc')) ? 'v8_binding.cc' : 'lo.cc'
  const snapSrc = fs.existsSync(path.join(moduleDir, 'v8_snapshot.cc')) ? 'v8_snapshot.cc' : null

  const diagObj = compileCxx(diagSrc, path.join(cacheDir, 'v8_diagnostics.o'), compileOpts)
  const bindObj = compileCxx(bindSrc, path.join(cacheDir, 'v8_binding.o'), compileOpts)
  const snapObj = snapSrc ? compileCxx(snapSrc, path.join(cacheDir, 'v8_snapshot.o'), compileOpts) : null

  // Maintain clean v8 component objects in .build-cache/<arch>/
  const localLib = path.join(cacheDir, isWin ? 'v8.lib' : 'v8.a')
  const objectsToArchive = [diagObj, bindObj]
  if (snapObj) objectsToArchive.push(snapObj)
  const extraObjects = [diagObj]
  if (snapObj) extraObjects.push(snapObj)
  createArchive(localLib, objectsToArchive, { cwd: cacheDir })

  const monolithPath = getV8MonolithPath()
  console.log(`[v8:component] V8 component successfully built with monolith: ${monolithPath}`)

  return {
    name: 'v8',
    dir: moduleDir,
    cacheDir,
    objectPath: bindObj,
    extraObjects,
    libPath: monolithPath,
    localLib
  }
}

/**
 * Clean built artifacts
 */
export function clean() {
  for (const f of ['v8.o', 'v8.a', 'v8.lib', 'v8_diagnostics.o', 'v8_binding.o', 'v8_snapshot.o']) {
    const p = path.join(moduleDir, f)
    if (fs.existsSync(p)) {
      try { fs.unlinkSync(p) } catch { }
    }
  }
}

/**
 * Triggers full source compilation using depot_tools / gn / ninja
 */
export async function buildV8FromSource(options = {}) {
  const scriptName = isWin
    ? 'build-windows-local.js'
    : (isMac ? 'build-mac-local.js' : 'build-linux-local.js')
  const scriptPath = path.join(moduleDir, 'tools', scriptName)

  if (!fs.existsSync(scriptPath)) {
    throw new Error(`Local V8 build script not found: ${scriptPath}`)
  }

  const arch = options.arch || targetArch
  const version = options.version || V8_VERSION
  console.log(`[v8:source] Running ${scriptName} for ${arch} (v8 ${version})...`)

  const res = spawnSync('node', [scriptPath, arch, version], {
    cwd: path.join(moduleDir, 'tools'),
    env: process.env,
    stdio: 'inherit'
  })

  if (res.status !== 0) {
    throw new Error(`V8 source build failed with exit code ${res.status}`)
  }
}

// Execute only if run directly as CLI
if (process.argv[1] && (process.argv[1].endsWith('v8/build.js') || process.argv[1].endsWith('v8\\build.js'))) {
  build().catch(err => {
    console.error(err)
    process.exit(1)
  })
}

export default {
  build,
  stubs,
  clean,
  ensureV8Artifacts,
  buildV8FromSource,
  getV8IncludePaths,
  getV8MonolithPath
}
