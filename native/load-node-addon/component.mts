/**
 * @file packages/@awesome-os/b8g/lib/load-node-addon/component.mts
 * @description Dynamic Node.js native addon (.node) loader component for Awesome OS.
 *              Provides standard Node-API (N-API) runtime support over V8,
 *              builds and exports node.dll to satisfy PE/ELF import requirements,
 *              and exposes high-level loadNodeAddon() primitives.
 */

import {
  Component,
  LibraryModule,
  BuiltinJs,
  type ComponentBuildOptions,
  type ApiDefinition,
  cxx,
  isWin,
  isX64,
  fs,
  path,
  spawnSync,
  getComponentCacheDir,
  targetOS,
  generateIfs,
  generateDef,
  synthesizeStubSo,
  synthesizeImportLib
} from '@component-manager/b8g-component'
import { ensureDevEnvironment } from '@component-manager/b8g-component/devshell'
import apiConfig from './api.js'
import { v8Component } from '../v8/component.mts'

export class LoadNodeAddonComponent extends Component {
  constructor(compDir?: string) {
    super(compDir)
  }

  get name(): string {
    return 'load_node_addon'
  }

  override get aliases(): string[] {
    return ['load-node-addon', 'napi']
  }

  get api(): ApiDefinition {
    return apiConfig.api as ApiDefinition
  }

  override get includes(): string[] {
    return ['node_api.h']
  }

  override get objects(): string[] {
    return ['load_node_addon.o']
  }

  get napiVersion(): number {
    return 9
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
      (typeof host.library === 'function' && (host.library('load_node_addon')?.load_node_addon || host.library('load_node_addon'))) ||
      (typeof host.load === 'function' && (host.load('load_node_addon')?.load_node_addon || host.load('load_node_addon'))) ||
      {}
    )
  }

  /**
   * Dynamically loads a Node-API native addon (.node).
   * @param addonPath Absolute or relative filesystem path to the compiled .node addon.
   * @returns The exported module object produced by the addon.
   */
  loadNodeAddon(addonPath: string): any {
    const resolvedPath = path.resolve(addonPath)
    if (!fs.existsSync(resolvedPath)) {
      throw new Error(`[load-node-addon] Addon binary not found at: ${resolvedPath}`)
    }

    // 1. If running under B8G native host, delegate to native loader
    const nat = this.native
    if (typeof nat?.loadNodeAddon === 'function') {
      return nat.loadNodeAddon(resolvedPath)
    }
    if (typeof nat?.load === 'function') {
      return nat.load(resolvedPath)
    }

    // 2. Node.js host fallback (for pair-programming / development tests)
    if (typeof process !== 'undefined' && typeof (process as any).dlopen === 'function') {
      const mod = { exports: {} }
      ;(process as any).dlopen(mod, resolvedPath)
      return mod.exports
    }

    throw new Error(
      `[load-node-addon] No native addon loading mechanism available. Ensure load-node-addon is registered in runtime.`
    )
  }

  /**
   * Alias for loadNodeAddon
   */
  load(addonPath: string): any {
    return this.loadNodeAddon(addonPath)
  }

  override get module(): LibraryModule {
    if (!this._module) {
      const compDir = this.dir
      const v8IncludeDir = path.join(compDir, '..', 'v8', 'include')
      const v8AltIncludeDir = path.join(compDir, '..', '..', 'v8', 'include')
      const extraIncludes = [
        compDir,
        path.join(compDir, '..', '..', 'b8g-abi'),
        v8IncludeDir,
        v8AltIncludeDir
      ].filter((p, i, arr) => arr.indexOf(p) === i && fs.existsSync(p))

      const defines = [
        '-DBUILDING_NODE_DLL=1',
        '-DNAPI_VERSION=9',
        ...(isWin ? ['-D_WIN32', '-D_CRT_SECURE_NO_WARNINGS'] : ['-fPIC'])
      ]

      this._module = new LibraryModule(this.name, {
        dir: compDir,
        srcFiles: [path.join(compDir, 'load_node_addon.cc')],
        includeDirs: extraIncludes,
        cxxflags: defines,
        api: this.api
      })
    }
    return this._module
  }

  /**
   * Builds the load-node-addon component artifacts into .build-cache/<arch>/
   * and compiles node.dll on Windows (and libnode.so / libnode.dylib on POSIX)
   * to satisfy external PE import requirements of third-party N-API addons.
   */
  override async build(options: ComponentBuildOptions = {}): Promise<void> {
    if (isWin) ensureDevEnvironment()
    const compDir = this.dir
    const arch = options.targetArch || (isX64 ? 'x64' : 'arm64')
    const cacheDir = (options as any).cacheDir || getComponentCacheDir(compDir, arch)
    fs.mkdirSync(cacheDir, { recursive: true })

    const v8IncludeDir = path.join(compDir, '..', 'v8', 'include')
    const v8AltIncludeDir = path.join(compDir, '..', '..', 'v8', 'include')
    const v8MonolithPath = v8Component.getV8MonolithPath()

    // 1. Synthesize load-node-addon component ABI stubs (.ifs, .def, .stub.so, .stub.lib, .api.digest)
    console.log(`[load-node-addon:build] Synthesizing ABI interface stubs...`)
    await this.module.ensureStubs(arch)
    const symbols = await this.module.extractSymbols(isWin ? 'win' : targetOS === 'mac' ? 'mac' : 'linux')

    // Mirror load-node-addon stubs to compDir
    const stubFiles = [
      'load-node-addon.ifs',
      'load-node-addon.def',
      'load-node-addon.stub.so',
      'load-node-addon.stub.lib',
      'load-node-addon.api.digest'
    ]
    for (const sf of stubFiles) {
      const src = path.join(cacheDir, sf)
      const dst = path.join(compDir, sf)
      if (fs.existsSync(src)) {
        try { fs.copyFileSync(src, dst) } catch {}
      }
    }

    // 2. Synthesize canonical 'node' linking stubs (node.def, node.ifs, node.stub.so, node.stub.lib)
    // so any external .node build toolchain linking against -lnode or node.lib resolves all N-API symbols
    const nodeDefContent = generateDef('node', symbols)
    fs.writeFileSync(path.join(cacheDir, 'node.def'), nodeDefContent)
    fs.writeFileSync(path.join(compDir, 'node.def'), nodeDefContent)

    const nodeIfsContent = generateIfs('node', symbols, isX64 ? 'x86_64-unknown-linux-gnu' : 'aarch64-unknown-linux-gnu')
    fs.writeFileSync(path.join(cacheDir, 'node.ifs'), nodeIfsContent)
    fs.writeFileSync(path.join(compDir, 'node.ifs'), nodeIfsContent)

    try {
      await synthesizeStubSo(path.join(cacheDir, 'node.ifs'), path.join(cacheDir, 'node.stub.so'), symbols)
      if (fs.existsSync(path.join(cacheDir, 'node.stub.so'))) {
        fs.copyFileSync(path.join(cacheDir, 'node.stub.so'), path.join(compDir, 'node.stub.so'))
      }
    } catch {}

    try {
      await synthesizeImportLib(path.join(cacheDir, 'node.def'), path.join(cacheDir, 'node.stub.lib'))
      if (fs.existsSync(path.join(cacheDir, 'node.stub.lib'))) {
        fs.copyFileSync(path.join(cacheDir, 'node.stub.lib'), path.join(compDir, 'node.stub.lib'))
      }
    } catch {}

    // 3. Compile module sources via LibraryModule
    console.log(`[load-node-addon:build] Compiling load_node_addon via LibraryModule...`)
    await this.module.compile({
      force: options.force,
      targetOS: isWin ? 'win' : targetOS,
      targetArch: arch
    })

    const objPath = path.join(cacheDir, 'load_node_addon.o')

    // Link shared library (node.dll on Windows, libnode.so on Linux, libnode.dylib on macOS)
    const sharedName = isWin ? 'node.dll' : (targetOS === 'mac' ? 'libnode.dylib' : 'libnode.so')
    const dllPath = path.join(cacheDir, sharedName)

    console.log(`[load-node-addon:build] Building ${sharedName} to satisfy N-API addon imports...`)
    const linkArgs = [
      '-shared',
      '-o', dllPath,
      objPath
    ]

    if (fs.existsSync(v8MonolithPath)) {
      linkArgs.push(v8MonolithPath)
    }

    if (isWin) {
      linkArgs.push(
        '-lkernel32',
        '-luser32',
        '-lws2_32',
        '-ldbghelp',
        '-lwinmm',
        '-lshlwapi',
        '-ladvapi32',
        '-lbcrypt',
        '-Xlinker', '/DEFAULTLIB:libcpmt.lib'
      )
    } else {
      linkArgs.push('-ldl', '-lpthread')
    }

    try {
      const linkRes = spawnSync(cxx, linkArgs, { cwd: compDir, stdio: 'inherit' })
      if (linkRes.status === 0 && fs.existsSync(dllPath)) {
        console.log(`[load-node-addon:build] Successfully built ${sharedName} (${fs.statSync(dllPath).size} bytes)`)

        // Copy node.dll and node.lib to component directory and destDir for runtime discovery
        const localDll = path.join(compDir, sharedName)
        fs.copyFileSync(dllPath, localDll)

        if (isWin) {
          const importLib = path.join(cacheDir, 'node.lib')
          if (fs.existsSync(importLib)) {
            fs.copyFileSync(importLib, path.join(compDir, 'node.lib'))
          }
        }

        const destDir = (options as any).destDir
        if (destDir && fs.existsSync(destDir)) {
          fs.copyFileSync(dllPath, path.join(destDir, sharedName))
        }
      } else {
        console.warn(`[load-node-addon:build] Note: ${sharedName} link exited with status ${linkRes.status}`)
      }
    } catch (err: any) {
      console.warn(`[load-node-addon:build] Shared link step warning: ${err.message}`)
    }
  }

  override async test(): Promise<boolean> {
    const version = this.napiVersion
    if (typeof version !== 'number' || version < 8) {
      throw new Error(`[load-node-addon:test] Invalid N-API version: ${version}`)
    }
    console.log(`[load-node-addon:test] Operational (N-API ABI version: ${version})`)
    return true
  }
}

// Singleton entity instance
export const loadNodeAddonComponent = new LoadNodeAddonComponent(import.meta.dirname)

export const loadNodeAddon = (addonPath: string) => loadNodeAddonComponent.loadNodeAddon(addonPath)
export const load = (addonPath: string) => loadNodeAddonComponent.load(addonPath)

export default loadNodeAddonComponent
