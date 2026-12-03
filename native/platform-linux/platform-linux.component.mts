/**
 * @file packages/@awesome-os/b8g/lib/platform-linux/platform-linux.component.mts
 * @description Filename-agnostic component boundary for Native Linux Platform in B8G.
 *              Encapsulates POSIX/Linux syscall bindings, Merkle hash tracking, and self-compilation.
 */

import fs from 'node:fs'
import path from 'node:path'
import { spawnSync } from 'node:child_process'
import { fileURLToPath } from 'node:url'
import {
  Component,
  emitCPPbindingFromAPIBLueprint,
  type ApiDefinition,
  type ComponentBuildOptions
} from '@component-manager/b8g-component'

import apiConfig from './api.js'

export const dir = import.meta.dirname || path.dirname(fileURLToPath(import.meta.url))
export const name = 'platform-linux'

export const blueprint = {
  name: 'platform_linux',
  api: apiConfig.api,
  includes: apiConfig.includes,
  constants: apiConfig.constants,
  structs: apiConfig.structs,
  libs: apiConfig.libs,
  obj: apiConfig.obj
}

export const api = blueprint.api
export const includes = blueprint.includes

/**
 * Generates the platform_linux.cc bindings file from the blueprint.
 */
export async function generateCC(outCcPath?: string): Promise<string> {
  const target = outCcPath || path.join(dir, 'platform_linux.cc')
  const code = emitCPPbindingFromAPIBLueprint(blueprint)
  fs.writeFileSync(target, code, 'utf8')
  return target
}

/**
 * Self-building implementation for the platform-linux component.
 */
export async function build(options: any = {}): Promise<{ objectPath: string; libPath?: string }> {
  const targetOS = options.targetOS || 'linux'
  const targetArch = options.targetArch || 'x64'
  const cacheDir = options.cacheDir || path.join(dir, '.build-cache', `${targetOS}-${targetArch}`)
  fs.mkdirSync(cacheDir, { recursive: true })

  const srcPath = path.join(dir, 'platform_linux.cc')
  if (!fs.existsSync(srcPath)) {
    await generateCC(srcPath)
  }

  const outObj = path.join(cacheDir, 'platform_linux.o')
  const b8gRoot = path.resolve(dir, '../..')
  const abiDir = path.resolve(dir, '../../b8g-abi')
  const v8Inc = path.resolve(dir, '../v8/include')

  const incArgs = [
    `-I${dir}`,
    `-I${abiDir}`,
    `-I${path.resolve(dir, '..')}`,
    `-I${b8gRoot}`,
    `-I${v8Inc}`
  ]

  const cxxFlags = [
    '-std=c++20',
    '-O3',
    '-fPIC',
    '-DV8_COMPRESS_POINTERS',
    '-D_GNU_SOURCE',
    ...incArgs,
    '-c',
    srcPath,
    '-o',
    outObj
  ]

  const compiler = process.env.CXX || 'clang++'
  const res = spawnSync(compiler, cxxFlags, { cwd: dir, env: process.env, stdio: 'inherit' })
  if (res.status !== 0) {
    throw new Error(`[platform-linux] Compilation failed with code ${res.status}`)
  }

  const outLib = path.join(cacheDir, 'platform_linux.a')
  const arRes = spawnSync('ar', ['crs', outLib, outObj], { cwd: dir, env: process.env, stdio: 'inherit' })
  if (arRes.status !== 0) {
    // If ar fails, fallback to llvm-ar
    spawnSync('llvm-ar', ['crs', outLib, outObj], { cwd: dir, env: process.env, stdio: 'inherit' })
  }

  return { objectPath: outObj, libPath: outLib }
}

export class PlatformLinuxComponent extends Component {
  constructor(componentDir: string = dir) {
    super('platform-linux', componentDir)
  }

  get blueprint() {
    return blueprint
  }

  override async generateCC(outCcPath?: string): Promise<string> {
    return generateCC(outCcPath)
  }

  override async build(options: ComponentBuildOptions = {}): Promise<void> {
    await build(options)
  }
}

export const platformLinuxComponent = new PlatformLinuxComponent()
export default platformLinuxComponent
