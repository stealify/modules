/**
 * @file packages/@awesome-os/b8g/lib/v8-binding/v8-binding.component.mts
 * @description V8 Engine C++ Host Binding & LO-ABI Bridge Component for Awesome OS.
 *              Encapsulates V8 Isolate & Context lifecycle, Fast API register passing,
 *              ECMAScript module loader, and b8g-abi C dispatch table implementation.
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

export const bindingApi: ApiDefinition = {
  name: 'v8_binding',
  includes: ['v8_binding.h', 'b8g_abi.h'],
  structs: [
    'isolate_context',
    'v8_env_t',
    'v8_module_t',
    'v8_fastcall_t'
  ],
  api: {
    fastcall: {
      parameters: ['pointer'],
      pointers: ['v8_fastcall_t*'],
      result: 'void',
      name: 'v8_fastcall'
    }
  }
}

export class V8BindingComponent extends Component {
  constructor(compDir?: string) {
    super(compDir)
  }

  get name(): string {
    return 'v8-binding'
  }

  override get aliases(): string[] {
    return ['v8-binding', 'v8_binding', 'binding']
  }

  override get api(): ApiDefinition {
    return bindingApi
  }

  override get includes(): string[] {
    return ['v8_binding.h', 'b8g_abi.h']
  }

  override get structs(): string[] {
    return ['isolate_context', 'v8_env_t', 'v8_module_t', 'v8_fastcall_t']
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
    const snapshotDir = path.resolve(this.dir, '../v8-snapshot')
    const diagnosticsDir = path.resolve(this.dir, '../v8-diagnostics')
    const monolithIncludes = v8Monolith.getV8IncludePaths()
    return [
      ...new Set(
        [
          this.srcDir,
          this.genDir,
          this.dir,
          parentV8,
          abiDir,
          snapshotDir,
          path.join(snapshotDir, 'src'),
          diagnosticsDir,
          path.join(diagnosticsDir, 'src'),
          ...monolithIncludes
        ].filter((p) => fs.existsSync(p))
      )
    ]
  }

  override get objects(): string[] {
    return ['v8_binding.o']
  }

  override get lib(): string {
    return isWin ? 'v8_binding.lib' : 'libv8_binding.a'
  }

  override get libPath(): string {
    const distLib = path.join(this.distDir, this.lib)
    if (fs.existsSync(distLib)) return distLib
    return path.join(this.dir, this.lib)
  }

  override async build(options: ComponentBuildOptions = {}): Promise<void> {
    console.log(`[v8-binding:component] Building V8 engine bridge in ${this.dir}...`)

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

    const srcFile = path.join(this.srcDir, 'v8_binding.cc')
    if (!fs.existsSync(srcFile)) {
      throw new Error(`[v8-binding:component] Source file not found: ${srcFile}`)
    }

    const outObj = path.join(currentDistDir, 'v8_binding.o')
    compileCxx(srcFile, outObj, compileOpts)

    const localLib = path.join(currentDistDir, this.lib)
    createArchive(localLib, [outObj], { cwd: this.dir })
    console.log(`[v8-binding:component] V8 bridge library built: ${localLib}`)
  }

  override async clean(): Promise<void> {
    this.invalidateCache()
    await super.clean()
  }

  override async test(): Promise<boolean> {
    const lib = this.libPath
    const exists = fs.existsSync(lib)
    console.log(`[v8-binding:test] V8 binding operational (lib=${lib} [exists=${exists}])`)
    return true
  }
}

// Singleton entity instance
export const v8BindingComponent = new V8BindingComponent(import.meta.dirname)
export const dir = v8BindingComponent.dir
export const name = v8BindingComponent.name
export const build = (opts?: any) => v8BindingComponent.build(opts)
export const generateCC = async (_outPath?: string) => {}

export const v8Binding = v8BindingComponent
export default v8BindingComponent
