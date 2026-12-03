/**
 * @file packages/@awesome-os/b8g/lib/v8-monolith/v8-monolith.component.mts
 * @description V8 Monolithic Engine Component entity class for Awesome OS.
 *              Encapsulates the prebuilt/compiled monolithic V8 engine (v8_monolith.lib / libv8_monolith.a),
 *              V8 C++ include directories, prebuilt artifact retrieval, and platform link flags.
 */

import {
  Component,
  LibraryModule,
  type ComponentBuildOptions,
  type ApiDefinition,
  isWin,
  isMac,
  isLinux,
  targetOS,
  targetArch,
  fs,
  path,
  spawnSync
} from '@component-manager/b8g-component'
export const V8_VERSION = '15.3'
export const V8_REPO = 'unlicense-code/v8-monolith'

export class V8MonolithComponent extends Component {
  constructor(compDir?: string) {
    super(compDir)
  }

  get name(): string {
    return 'v8-monolith'
  }

  override get aliases(): string[] {
    return ['v8-monolith', 'v8_monolith', 'v8monolith']
  }

  override get api(): ApiDefinition {
    return {
      name: 'v8_monolith',
      includes: [],
      api: {}
    }
  }

  override get includes(): string[] {
    return []
  }

  override get structs(): string[] {
    return []
  }

  override get module(): LibraryModule {
    if (!this._module) {
      this._module = new LibraryModule(this.name, {
        dir: this.dir,
        includeDirs: this.getV8IncludePaths(),
        api: this.api
      })
    }
    return this._module
  }

  /**
   * Monolithic V8 library filename (.lib on Windows, .a on POSIX)
   */
  get monolithLibName(): string {
    return isWin ? 'v8_monolith.lib' : 'libv8_monolith.a'
  }

  /**
   * Absolute path to the prebuilt or compiled V8 monolithic library artifact
   */
  get monolithLibPath(): string {
    return this.getV8MonolithPath()
  }

  /**
   * Component static library artifact path (delegates to monolithic engine library)
   */
  override get lib(): string {
    return this.monolithLibName
  }

  override get libPath(): string {
    return this.monolithLibPath
  }

  override get objects(): string[] {
    return []
  }

  override get extraObjects(): string[] {
    return []
  }

  override get includePaths(): string[] {
    return this.getV8IncludePaths()
  }

  /**
   * Compiler preprocessor definitions required for consuming V8 monolith headers
   */
  get v8Defines(): string[] {
    return [
      '-DV8_COMPRESS_POINTERS',
      '-DV8_TYPED_ARRAY_MAX_SIZE_IN_HEAP=64',
      '-DV8_ALLOCATION_FOLDING',
      '-DV8_SHORT_BUILTIN_CALLS',
      '-DV8_HAS_V8=1',
      '-D_LIBCPP_HARDENING_MODE=_LIBCPP_HARDENING_MODE_NONE',
      '-D_LIBCPP_DISABLE_VISIBILITY_ANNOTATIONS',
      ...(isWin ? ['-D_WIN32', '-D_CRT_SECURE_NO_WARNINGS'] : [])
    ]
  }

  /**
   * OS system libraries required when statically linking V8 monolith
   */
  get systemLibs(): string[] {
    if (isWin) {
      return [
        'user32',
        'gdi32',
        'shell32',
        'ole32',
        'winmm',
        'ws2_32',
        'advapi32',
        'dbghelp',
        'bcrypt',
        'ntdll'
      ]
    }
    return ['pthread', 'dl']
  }

  // ── Monolith & Header Discovery ─────────────────────────────────────────────

  getV8IncludePaths(): string[] {
    const parentV8 = path.resolve(this.dir, '../v8')
    const candidates = [
      path.join(this.dir, 'include'),
      path.join(parentV8, 'include'),
      ...(isWin
        ? [
            path.join(this.dir, 'third_party/libc++/src/include'),
            path.join(parentV8, 'third_party/libc++/src/include'),
            path.join(this.dir, 'buildtools/third_party/libc++'),
            path.join(parentV8, 'buildtools/third_party/libc++')
          ]
        : []),
      path.resolve(this.dir, '../../b8g-abi'),
      path.resolve(this.dir, '..'),
      path.join(this.dir, '..', '..', 'v8/include'),
      this.dir
    ]
    return [...new Set(candidates.filter((p) => fs.existsSync(p)))]
  }

  getV8MonolithPath(): string {
    const libName = this.monolithLibName
    const parentV8 = path.resolve(this.dir, '../v8')
    const searchPaths = [
      path.join(this.dir, libName),
      path.join(parentV8, libName),
      path.join(this.dir, '..', '..', 'v8', libName),
      path.join(this.dir, '..', '..', libName)
    ]
    return searchPaths.find((p) => fs.existsSync(p)) || path.join(this.dir, libName)
  }

  async ensureV8Artifacts(
    options: { force?: boolean } = {}
  ): Promise<{ monolithPath: string; includeDir: string; cached: boolean }> {
    const monolithPath = this.getV8MonolithPath()
    const includePaths = this.getV8IncludePaths()
    const hasIncludes = includePaths.some((p) => p.endsWith('include') && fs.existsSync(path.join(p, 'v8.h')))

    if (!options.force && fs.existsSync(monolithPath) && hasIncludes) {
      const incDir = includePaths.find((p) => p.endsWith('include')) || path.join(this.dir, 'include')
      return { monolithPath, includeDir: incDir, cached: true }
    }

    console.log(`[v8-monolith:artifacts] Ensuring V8 monolith at ${this.dir}...`)
    const osName = targetOS
    const archName = targetArch
    const curlExe = isWin ? 'curl.exe' : 'curl'
    const targetIncludeDir = path.join(this.dir, 'include')

    // 1. Download headers if missing
    if (!hasIncludes) {
      const incUrl = `https://github.com/${V8_REPO}/releases/download/${V8_VERSION}/include.tar.gz`
      const tarFile = path.join(this.dir, 'include.tar.gz')
      console.log(`[v8-monolith:artifacts] Downloading headers from ${incUrl}...`)
      const res = spawnSync(curlExe, ['-L', '-o', tarFile, incUrl], { cwd: this.dir, stdio: 'inherit' })
      if (res.status === 0 && fs.existsSync(tarFile)) {
        spawnSync('tar', ['-xzf', 'include.tar.gz'], { cwd: this.dir, stdio: 'inherit' })
        try {
          fs.unlinkSync(tarFile)
        } catch {}
      }
    }

    // 2. Download monolithic engine library if missing
    if (!fs.existsSync(monolithPath)) {
      if (isWin) {
        const libUrl = `https://github.com/${V8_REPO}/releases/download/${V8_VERSION}/libv8_monolith-${osName}-${archName}.zip`
        const zipFile = path.join(this.dir, 'v8_monolith.zip')
        console.log(`[v8-monolith:artifacts] Downloading Windows V8 monolith from ${libUrl}...`)
        const res = spawnSync(curlExe, ['-L', '-o', zipFile, libUrl], { cwd: this.dir, stdio: 'inherit' })
        if (res.status === 0 && fs.existsSync(zipFile)) {
          spawnSync('tar', ['-xf', 'v8_monolith.zip'], { cwd: this.dir, stdio: 'inherit' })
          try {
            fs.unlinkSync(zipFile)
          } catch {}
        }
      } else {
        const libUrl = `https://github.com/${V8_REPO}/releases/download/${V8_VERSION}/libv8_monolith-${osName}-${archName}.a.gz`
        const gzFile = path.join(this.dir, 'libv8_monolith.a.gz')
        console.log(`[v8-monolith:artifacts] Downloading Unix V8 monolith from ${libUrl}...`)
        const res = spawnSync(curlExe, ['-L', '-o', gzFile, libUrl], { cwd: this.dir, stdio: 'inherit' })
        if (res.status === 0 && fs.existsSync(gzFile)) {
          spawnSync('gzip', ['-d', 'libv8_monolith.a.gz'], { cwd: this.dir, stdio: 'inherit' })
        }
      }
    }

    return { monolithPath: this.getV8MonolithPath(), includeDir: targetIncludeDir, cached: false }
  }

  // ── Build & Lifecycle ───────────────────────────────────────────────────────

  override async build(options: ComponentBuildOptions = {}): Promise<void> {
    console.log(`[v8-monolith:component] Resolving V8 monolithic binary...`)
    const artifacts = await this.ensureV8Artifacts(options)
    console.log(`[v8-monolith:component] Resolved: ${artifacts.monolithPath} (cached: ${artifacts.cached})`)
  }

  override async clean(): Promise<void> {
    this.invalidateCache()
  }

  override async test(): Promise<boolean> {
    const monolith = this.monolithLibPath
    const exists = fs.existsSync(monolith)
    if (!exists) {
      throw new Error(`[v8-monolith:test] Monolith library missing at: ${monolith}`)
    }
    console.log(`[v8-monolith:test] Monolith verified at: ${monolith}`)
    return true
  }
}

// Singleton entity instance
export const v8MonolithComponent = new V8MonolithComponent(import.meta.dirname)
export const dir = v8MonolithComponent.dir
export const name = v8MonolithComponent.name
export const build = (opts?: any) => v8MonolithComponent.build(opts)
export const monolithLibPath = v8MonolithComponent.monolithLibPath
export const getV8IncludePaths = () => v8MonolithComponent.getV8IncludePaths()
export const ensureV8Artifacts = (opts?: any) => v8MonolithComponent.ensureV8Artifacts(opts)

export const v8Monolith = v8MonolithComponent
export default v8MonolithComponent
