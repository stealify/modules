/**
 * @file packages/@awesome-os/b8g/lib/v8/v8.component.mts
 * @description V8 Engine Composite Component for Awesome OS.
 *              Unifies and composes the granular V8 sub-components:
 *                - lib/v8-monolith: Prebuilt monolithic V8 binary & headers
 *                - lib/v8-binding: V8 Isolate/Context host bridge & b8g-abi dispatch
 *                - lib/v8-snapshot: Startup snapshot engine, delta branching & LOSNAP framing
 *                - lib/v8-diagnostics: Heap profiler, DevTools snapshots & memory inspection
 */

import {
  Component,
  LibraryModule,
  type ComponentBuildOptions,
  type ApiDefinition,
  compileCxx,
  createArchive,
  ensureComponentStubs,
  isWin,
  targetOS,
  targetArch,
  fs,
  path
} from '@component-manager/b8g-component'

// Sub-components
import { v8Monolith, V8MonolithComponent, V8_VERSION, V8_REPO } from '../v8-monolith/v8-monolith.component.mts'
import { v8Binding, V8BindingComponent } from '../v8-binding/v8-binding.component.mts'
import { v8Snapshot, V8SnapshotComponent, type V8SnapshotOptions } from '../v8-snapshot/v8-snapshot.component.mts'
import { v8Diagnostics, V8DiagnosticsComponent, type V8HeapStatistics } from '../v8-diagnostics/v8-diagnostics.component.mts'

export {
  v8Monolith,
  V8MonolithComponent,
  V8_VERSION,
  V8_REPO,
  v8Binding,
  V8BindingComponent,
  v8Snapshot,
  V8SnapshotComponent,
  type V8SnapshotOptions,
  v8Diagnostics,
  V8DiagnosticsComponent,
  type V8HeapStatistics
}

export class V8Component extends Component {
  monolith: V8MonolithComponent = v8Monolith
  binding: V8BindingComponent = v8Binding
  snapshot: V8SnapshotComponent = v8Snapshot
  diagnostics: V8DiagnosticsComponent = v8Diagnostics

  constructor(compDir?: string) {
    super(compDir)
  }

  get name(): string {
    return 'v8'
  }

  override get aliases(): string[] {
    return ['v8', 'lo']
  }

  override get api(): ApiDefinition {
    return {
      name: 'v8',
      includes: [
        'v8_binding.h',
        'v8_snapshot.h',
        'v8_diagnostics.h',
        'b8g_abi.h'
      ],
      api: {
        ...this.binding.api?.api,
        ...this.snapshot.api?.api,
        ...this.diagnostics.api?.api
      }
    }
  }

  override get includes(): string[] {
    return [
      'v8_binding.h',
      'v8_snapshot.h',
      'v8_diagnostics.h',
      'b8g_abi.h'
    ]
  }

  override get structs(): string[] {
    return [
      'v8_heap_statistics_t',
      'v8_heap_space_statistics_t',
      'v8_snapshot_blob_t',
      'v8_snapshot_options_t',
      'isolate_context',
      'v8_fastcall_t'
    ]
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
    return this.monolith.monolithLibName
  }

  /**
   * Absolute path to the prebuilt or compiled V8 monolithic library artifact
   */
  get monolithLibPath(): string {
    return this.monolith.monolithLibPath
  }

  /**
   * Component static library artifact path (delegates to the monolithic engine library)
   */
  override get lib(): string {
    return this.monolithLibName
  }

  override get libPath(): string {
    const distLib = path.join(this.distDir, isWin ? 'v8.lib' : 'v8.a')
    if (fs.existsSync(distLib)) return distLib
    return this.monolithLibPath
  }

  override get objects(): string[] {
    return ['v8_binding.o', 'v8_diagnostics.o', 'v8_snapshot.o']
  }

  override get extraObjects(): string[] {
    return ['v8_diagnostics.o', 'v8_snapshot.o']
  }

  override get includePaths(): string[] {
    return this.getV8IncludePaths()
  }

  override get native(): any {
    const host: any =
      (typeof globalThis !== 'undefined' &&
        ((globalThis as any).host ||
          (globalThis as any).component ||
          (globalThis as any).b8g ||
          (globalThis as any).lo)) ||
      (typeof (globalThis as any).b8g !== 'undefined' ? (globalThis as any).b8g : null) ||
      (typeof (globalThis as any).lo !== 'undefined' ? (globalThis as any).lo : null)

    if (!host) return {}
    return (
      (typeof host.library === 'function' && host.library('v8')?.v8) ||
      (typeof host.load === 'function' && host.load('v8')?.v8) ||
      host.core ||
      {}
    )
  }

  // ── Monolith & Header Discovery ─────────────────────────────────────────────

  getV8IncludePaths(): string[] {
    const baseIncludes = this.monolith.getV8IncludePaths()
    const candidates = [
      ...baseIncludes,
      this.srcDir,
      this.genDir,
      path.join(this.dir, 'include'),
      path.resolve(this.dir, '../v8-binding'),
      path.resolve(this.dir, '../v8-binding/src'),
      path.resolve(this.dir, '../v8-snapshot'),
      path.resolve(this.dir, '../v8-snapshot/src'),
      path.resolve(this.dir, '../v8-diagnostics'),
      path.resolve(this.dir, '../v8-diagnostics/src'),
      path.resolve(this.dir, '../v8-monolith'),
      path.resolve(this.dir, '../../b8g-abi'),
      this.dir
    ]
    return [...new Set(candidates.filter((p) => fs.existsSync(p)))]
  }

  getV8MonolithPath(): string {
    return this.monolith.getV8MonolithPath()
  }

  async ensureV8Artifacts(options: { force?: boolean } = {}): Promise<{ monolithPath: string; includeDir: string; cached: boolean }> {
    return this.monolith.ensureV8Artifacts(options)
  }

  // ── Build & Lifecycle ───────────────────────────────────────────────────────

  override async build(options: ComponentBuildOptions = {}): Promise<void> {
    console.log(`[v8:component] Building modular V8 subsystem in ${this.dir}...`)

    // 1. Build sub-components independently
    await this.monolith.build(options)
    await this.binding.build(options)
    await this.snapshot.build(options)
    await this.diagnostics.build(options)

    const targetPlatform = options.targetOS || targetOS
    const targetArchitecture = options.targetArch || targetArch
    const currentDistDir = this.getDistDir(targetPlatform, targetArchitecture)
    fs.mkdirSync(this.genDir, { recursive: true })
    fs.mkdirSync(currentDistDir, { recursive: true })

    // 2. Ensure ABI stubs in gen/ and dist/
    await ensureComponentStubs(this.dir, {
      platform: targetPlatform,
      arch: targetArchitecture,
      genDir: this.genDir,
      distDir: currentDistDir,
      outDir: this.genDir,
      force: options.force ?? false,
      api: this.api
    })

    const objectsToArchive: string[] = []

    // Collect compiled objects from sub-components dist/
    const collectObj = (objName: string, subComp: Component) => {
      const subDist = subComp.getDistDir(targetPlatform, targetArchitecture)
      const cand = [
        path.join(subDist, objName),
        path.join(subComp.dir, '.build-cache', `${targetPlatform}-${targetArchitecture}`, objName),
        path.join(subComp.dir, objName)
      ].find(f => fs.existsSync(f))

      if (cand) {
        const dest = path.join(currentDistDir, objName)
        try { fs.copyFileSync(cand, dest) } catch {}
        objectsToArchive.push(dest)
      }
    }

    collectObj('v8_binding.o', this.binding)
    collectObj('v8_snapshot.o', this.snapshot)
    collectObj('v8_diagnostics.o', this.diagnostics)

    const localLib = path.join(currentDistDir, targetPlatform === 'win' || isWin ? 'v8.lib' : 'v8.a')
    if (objectsToArchive.length > 0) {
      createArchive(localLib, objectsToArchive, { cwd: this.dir })
    }

    console.log(`[v8:component] V8 core bridge successfully linked with monolith: ${this.monolithLibPath}`)
  }

  override async clean(): Promise<void> {
    this.invalidateCache()
    await this.binding.clean()
    await this.snapshot.clean()
    await this.diagnostics.clean()
    await super.clean()
  }

  // ── Runtime Diagnostics & Helpers ──────────────────────────────────────────

  getHeapStatistics(): V8HeapStatistics {
    return this.diagnostics.getHeapStatistics()
  }

  getHeapSpaceStatistics(): any[] {
    return this.diagnostics.getHeapSpaceStatistics()
  }

  writeHeapSnapshot(fileName?: string): string {
    return this.diagnostics.writeHeapSnapshot(fileName)
  }

  setFlagsFromString(flags: string): void {
    this.diagnostics.setFlagsFromString(flags)
  }

  cachedDataVersionTag(): number {
    return this.diagnostics.cachedDataVersionTag()
  }

  requestGarbageCollection(): void {
    this.diagnostics.requestGarbageCollection()
  }

  get startupSnapshot() {
    return {
      isBuildingSnapshot: () => {
        const host: any = (globalThis as any).host || (globalThis as any).b8g || (globalThis as any).lo
        return !!host?.isBuildingSnapshot
      },
      addDeserializeCallback: (_cb: any) => {},
      setDeserializeMainFunction: (_fn: any) => {}
    }
  }

  override async test(): Promise<boolean> {
    await this.monolith.test()
    await this.binding.test()
    await this.snapshot.test()
    await this.diagnostics.test()
    return true
  }
}

// Singleton entity instance
export const v8Component = new V8Component(import.meta.dirname)
export const dir = v8Component.dir
export const name = v8Component.name
export const build = (opts?: any) => v8Component.build(opts)
export const generateCC = async (_outPath?: string) => {}

export const getHeapStatistics = () => v8Component.getHeapStatistics()
export const getHeapSpaceStatistics = () => v8Component.getHeapSpaceStatistics()
export const writeHeapSnapshot = (fileName?: string) => v8Component.writeHeapSnapshot(fileName)
export const setFlagsFromString = (flags: string) => v8Component.setFlagsFromString(flags)
export const cachedDataVersionTag = () => v8Component.cachedDataVersionTag()
export const requestGarbageCollection = () => v8Component.requestGarbageCollection()
export const startupSnapshot = v8Component.startupSnapshot

export const v8 = v8Component
export default v8Component
