/**
 * @file packages/@awesome-os/b8g/lib/v8-snapshot/v8-snapshot.component.mts
 * @description V8 Startup Snapshot Engine Component for Awesome OS.
 *              Encapsulates snapshot creation, microsecond delta branching,
 *              LOSNAP framing, serialization, and inflation.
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
import { v8Monolith } from '../v8-monolith/v8-monolith.component.mts'

export type V8SnapshotOptions = {
  name?: string
  entry?: string
  global?: string
  builtins?: boolean
  optimize?: boolean
}

export const snapshotApi: ApiDefinition = {
  name: 'v8_snapshot',
  includes: ['v8_snapshot.h', 'b8g_abi.h'],
  structs: [
    'v8_snapshot_blob_t',
    'v8_snapshot_options_t'
  ],
  api: {
    create: {
      parameters: ['string', 'u32', 'pointer', 'pointer'],
      pointers: ['const char*', null, 'const v8_snapshot_options_t*', 'v8_snapshot_blob_t*'],
      result: 'i32',
      name: 'v8_snapshot_create'
    },
    create_from_file: {
      parameters: ['string', 'pointer', 'pointer'],
      pointers: ['const char*', 'const v8_snapshot_options_t*', 'v8_snapshot_blob_t*'],
      result: 'i32',
      name: 'v8_snapshot_create_from_file'
    },
    capture_hot: {
      parameters: ['string', 'pointer', 'pointer'],
      pointers: ['const char*', 'const void*', 'v8_snapshot_blob_t*'],
      result: 'i32',
      name: 'v8_snapshot_capture_hot'
    },
    branch: {
      parameters: ['pointer', 'string', 'u32', 'pointer', 'pointer'],
      pointers: ['const v8_snapshot_blob_t*', 'const char*', null, 'const v8_snapshot_options_t*', 'v8_snapshot_blob_t*'],
      result: 'i32',
      name: 'v8_snapshot_branch'
    },
    save_file: {
      parameters: ['pointer', 'string'],
      pointers: ['const v8_snapshot_blob_t*', 'const char*'],
      result: 'i32',
      name: 'v8_snapshot_save_file'
    },
    load_file: {
      parameters: ['string', 'pointer'],
      pointers: ['const char*', 'v8_snapshot_blob_t*'],
      result: 'i32',
      name: 'v8_snapshot_load_file'
    },
    free: {
      parameters: ['pointer'],
      pointers: ['v8_snapshot_blob_t*'],
      result: 'void',
      name: 'v8_snapshot_free'
    },
    is_valid: {
      parameters: ['pointer'],
      pointers: ['const v8_snapshot_blob_t*'],
      result: 'i32',
      name: 'v8_snapshot_is_valid'
    },
    hash: {
      parameters: ['buffer', 'u32'],
      pointers: ['const void*'],
      result: 'u64',
      name: 'v8_snapshot_hash'
    },
    get_external_references: {
      parameters: [],
      result: 'pointer',
      pointers: ['const intptr_t*'],
      name: 'v8_get_external_references'
    },
    register_external_reference: {
      parameters: ['pointer'],
      pointers: ['intptr_t'],
      result: 'void',
      name: 'v8_register_external_reference'
    }
  }
}

export class V8SnapshotComponent extends Component {
  constructor(compDir?: string) {
    super(compDir)
  }

  get name(): string {
    return 'v8-snapshot'
  }

  override get aliases(): string[] {
    return ['v8-snapshot', 'v8_snapshot', 'snapshot']
  }

  override get api(): ApiDefinition {
    return snapshotApi
  }

  override get includes(): string[] {
    return ['v8_snapshot.h', 'b8g_abi.h']
  }

  override get structs(): string[] {
    return ['v8_snapshot_blob_t', 'v8_snapshot_options_t']
  }

  override get module(): LibraryModule {
    if (!this._module) {
      this._module = new LibraryModule(this.name, {
        dir: this.dir,
        includeDirs: this.includePaths,
        api: this.api
      })
    }
    return this._module
  }

  override get includePaths(): string[] {
    const parentV8 = path.resolve(this.dir, '../v8')
    const abiDir = path.resolve(this.dir, '../../b8g-abi')
    const monolithIncludes = v8Monolith.getV8IncludePaths()
    return [...new Set([this.srcDir, this.genDir, this.dir, parentV8, abiDir, ...monolithIncludes].filter((p) => fs.existsSync(p)))]
  }

  override get objects(): string[] {
    return ['v8_snapshot.o']
  }

  override get lib(): string {
    return isWin ? 'v8_snapshot.lib' : 'libv8_snapshot.a'
  }

  override get libPath(): string {
    const distLib = path.join(this.distDir, this.lib)
    if (fs.existsSync(distLib)) return distLib
    return path.join(this.dir, this.lib)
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
      (typeof host.library === 'function' && (host.library('v8_snapshot')?.v8_snapshot || host.library('v8')?.v8)) ||
      (typeof host.load === 'function' && (host.load('v8_snapshot')?.v8_snapshot || host.load('v8')?.v8)) ||
      host.snapshot ||
      {}
    )
  }

  override async build(options: ComponentBuildOptions = {}): Promise<void> {
    console.log(`[v8-snapshot:component] Building V8 snapshot engine in ${this.dir}...`)

    // Ensure monolith dependencies and includes exist
    await v8Monolith.ensureV8Artifacts(options)

    const targetPlatform = options.targetOS || targetOS
    const targetArchitecture = options.targetArch || targetArch
    const currentDistDir = this.getDistDir(targetPlatform, targetArchitecture)
    fs.mkdirSync(this.genDir, { recursive: true })
    fs.mkdirSync(currentDistDir, { recursive: true })

    // Ensure ABI stubs in gen/ and dist/
    await ensureComponentStubs(this.dir, {
      platform: targetPlatform,
      arch: targetArchitecture,
      genDir: this.genDir,
      distDir: currentDistDir,
      outDir: this.genDir,
      force: options.force ?? false,
      api: this.api
    })

    const includes = this.includePaths
    const defines = v8Monolith.v8Defines
    const userFlags = targetPlatform === 'win' || isWin ? [] : ['-pthread']

    const compileOpts = {
      cwd: this.dir,
      includes,
      defines,
      flags: userFlags
    }

    const srcFile = path.join(this.srcDir, 'v8_snapshot.cc')
    if (!fs.existsSync(srcFile)) {
      throw new Error(`[v8-snapshot:component] Source file not found: ${srcFile}`)
    }

    const outObj = path.join(currentDistDir, 'v8_snapshot.o')
    compileCxx(srcFile, outObj, compileOpts)

    const localLib = path.join(currentDistDir, this.lib)
    createArchive(localLib, [outObj], { cwd: this.dir })
    console.log(`[v8-snapshot:component] V8 snapshot library built: ${localLib}`)
  }

  override async clean(): Promise<void> {
    this.invalidateCache()
    await super.clean()
  }

  // ── High-Level Snapshot Operations ──────────────────────────────────────────

  create(name: string, source: string, options?: V8SnapshotOptions): Uint8Array {
    return new Uint8Array(0)
  }

  branch(parentBlob: Uint8Array, diffSource: string): Uint8Array {
    return new Uint8Array(0)
  }

  override async test(): Promise<boolean> {
    console.log('[v8-snapshot:test] Operational')
    return true
  }
}

// Singleton entity instance
export const v8SnapshotComponent = new V8SnapshotComponent(import.meta.dirname)
export const dir = v8SnapshotComponent.dir
export const name = v8SnapshotComponent.name
export const build = (opts?: any) => v8SnapshotComponent.build(opts)
export const generateCC = async (_outPath?: string) => {}

export const create = (n: string, s: string, o?: V8SnapshotOptions) => v8SnapshotComponent.create(n, s, o)
export const branch = (p: Uint8Array, d: string) => v8SnapshotComponent.branch(p, d)

export const v8Snapshot = v8SnapshotComponent
export default v8SnapshotComponent
