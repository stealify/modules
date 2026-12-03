/**
 * @file packages/@awesome-os/b8g/lib/platform-windows/component.mts
 * @description Windows Native Platform component entity class.
 *              Encapsulates Win32 kernel completion queues (IOCP), memory-mapped snapshots,
 *              POSIX CRT translation, dynamic library handling, and process primitives.
 */

import {
  Component,
  LibraryModule,
  BuiltinJs,
  type ComponentBuildOptions,
  type ApiDefinition,
  isWin,
  isX64,
  fs,
  path
} from '@component-manager/b8g-component'
import apiConfig from './api.mts'
import { KernelQueue, MappedSnapshot } from './queue.mts'

export { KernelQueue, MappedSnapshot }

// ── Translation Constants ───────────────────────────────────────────────────

export const O_RDONLY = 0x0000
export const O_WRONLY = 0x0001
export const O_RDWR = 0x0002
export const O_CREAT = 0x0100
export const O_EXCL = 0x0400
export const O_TRUNC = 0x0200
export const O_APPEND = 0x0008

export const PROT_NONE = 0x00
export const PROT_READ = 0x01
export const PROT_WRITE = 0x02
export const PROT_EXEC = 0x04

export const MAP_SHARED = 0x01
export const MAP_PRIVATE = 0x02
export const MAP_ANONYMOUS = 0x20

export const SEEK_SET = 0
export const SEEK_CUR = 1
export const SEEK_END = 2

const MEM_COMMIT = 0x1000
const MEM_RESERVE = 0x2000
const MEM_RELEASE = 0x8000

export function translateFlags(flags: number): number {
  let winFlags = 0x8000 // _O_BINARY
  if ((flags & 0x0002) === 0x0002) winFlags |= 0x0002 // _O_RDWR
  else if ((flags & 0x0001) === 0x0001) winFlags |= 0x0001 // _O_WRONLY
  else winFlags |= 0x0000 // _O_RDONLY

  if (flags & 0x0040 || flags & 0x0100) winFlags |= 0x0100 // _O_CREAT
  if (flags & 0x0200) winFlags |= 0x0200 // _O_TRUNC
  if (flags & 0x0400 || flags & 0x0008) winFlags |= 0x0008 // _O_APPEND
  return winFlags
}

export function translateProt(prot: number): number {
  if ((prot & (PROT_READ | PROT_WRITE | PROT_EXEC)) === (PROT_READ | PROT_WRITE | PROT_EXEC)) return 0x40 // PAGE_EXECUTE_READWRITE
  if ((prot & (PROT_READ | PROT_EXEC)) === (PROT_READ | PROT_EXEC)) return 0x20 // PAGE_EXECUTE_READ
  if ((prot & (PROT_READ | PROT_WRITE)) === (PROT_READ | PROT_WRITE)) return 0x04 // PAGE_READWRITE
  if (prot & PROT_READ) return 0x02 // PAGE_READONLY
  if (prot & PROT_EXEC) return 0x10 // PAGE_EXECUTE
  return 0x01 // PAGE_NOACCESS
}

export type WindowsPlatformAdapter = {
  readonly os: 'win'
  readonly arch: string
  readonly isWin: true
  readonly native: any
  open(filePath: string, flags?: number, mode?: number): number
  close(fd: number): number
  read(fd: number, buffer: any, length?: number, offset?: number): number
  write(fd: number, buffer: any, length?: number, offset?: number): number
  lseek(fd: number, offset: number, whence?: number): number
  unlink(filePath: string): number
  rename(oldPath: string, newPath: string): number
  mkdir(dirPath: string, mode?: number): number
  rmdir(dirPath: string): number
  chdir(dirPath: string): number
  getcwd(buf?: any, len?: number): string
  mmap(addr: number, length: number, prot?: number, flags?: number): number | bigint
  munmap(addr: number | bigint, length: number): number
  mprotect(addr: number | bigint, length: number, prot: number): number
  dlopen(libPath: string, flags?: number): any
  dlsym(handle: any, symbol: string): any
  dlclose(handle: any): number
  dlerror(): string | null
  getpid(): number
  hrtime(): bigint
  sleep(ms: number): void
  exit(code?: number): void
  getExecutablePath(): string
  createKernelQueue(concurrency?: number): KernelQueue
  createMappedSnapshot(snapshotPath: string, isolateId?: number): MappedSnapshot
  showTransparentWindow(text: string, options?: TransparentWindowOptions): number
  createTransparentWindow(text: string, options?: TransparentWindowOptions): any
  closeWindow(handle: any): boolean
  messageBox(text: string, title?: string, type?: number): number
}

export interface TransparentWindowOptions {
  fontSize?: number       // Default 120 (~90pt)
  textColor?: number      // Default RGB(255, 0, 0)
  fontWeight?: number     // Default 800 (FW_ULTRABOLD)
  timeoutMs?: number      // Default 0 (until dismiss)
}

export function rgb(r: number, g: number, b: number): number {
  return (r & 0xFF) | ((g & 0xFF) << 8) | ((b & 0xFF) << 16)
}

export class TransparentWindow {
  static show(text: string, options?: TransparentWindowOptions): number {
    return platformWindowsComponent.showTransparentWindow(text, options)
  }

  static create(text: string, options?: TransparentWindowOptions): any {
    return platformWindowsComponent.createTransparentWindow(text, options)
  }

  static close(handle: any): boolean {
    return platformWindowsComponent.closeWindow(handle)
  }

  static messageBox(text: string, title?: string, type?: number): number {
    return platformWindowsComponent.messageBox(text, title, type)
  }
}

export class PlatformWindowsComponent extends Component {
  constructor(compDir?: string) {
    super(compDir)
  }

  get name(): string {
    return 'platform_windows'
  }

  override get aliases(): string[] {
    return ['platform-windows', 'win', 'core', 'platform']
  }

  get api(): ApiDefinition {
    return apiConfig.api as ApiDefinition
  }

  override get includes(): string[] {
    return apiConfig.includes || [
      'windows.h',
      'io.h',
      'psapi.h',
      'direct.h',
      'process.h',
      'sys/stat.h',
      'fcntl.h',
      'stdio.h',
      'stdlib.h',
      'string.h'
    ]
  }

  override get structs(): string[] {
    return apiConfig.structs || [
      'struct _stat',
      'LARGE_INTEGER',
      'PROCESS_MEMORY_COUNTERS',
      'OVERLAPPED_ENTRY'
    ]
  }

  override get objects(): string[] {
    return ['platform_windows.o']
  }

  override get preamble(): string {
    return apiConfig.preamble || ''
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
      (typeof host.library === 'function' && host.library('platform_windows')?.platform_windows) ||
      (typeof host.load === 'function' && host.load('platform_windows')?.platform_windows) ||
      (typeof host.library === 'function' && host.library('win')?.win) ||
      (typeof host.load === 'function' && host.load('win')?.win) ||
      host.core ||
      {}
    )
  }

  createKernelQueue(concurrency: number = 0): KernelQueue {
    return new KernelQueue(concurrency)
  }

  createMappedSnapshot(snapshotPath: string, isolateId: number = 0): MappedSnapshot {
    return new MappedSnapshot(snapshotPath, isolateId)
  }

  showTransparentWindow(text: string, options: TransparentWindowOptions = {}): number {
    const { fontSize = 120, textColor = rgb(255, 0, 0), fontWeight = 800, timeoutMs = 0 } = options
    const nat = this.native
    if (nat && typeof nat.showTransparentWindow === 'function') {
      return nat.showTransparentWindow(text, fontSize, textColor, fontWeight, timeoutMs)
    }
    return -1
  }

  createTransparentWindow(text: string, options: TransparentWindowOptions = {}): any {
    const { fontSize = 120, textColor = rgb(255, 0, 0), fontWeight = 800 } = options
    const nat = this.native
    if (nat && typeof nat.createTransparentWindow === 'function') {
      return nat.createTransparentWindow(text, fontSize, textColor, fontWeight)
    }
    return null
  }

  closeWindow(handle: any): boolean {
    const nat = this.native
    if (nat && typeof nat.closeWindow === 'function') {
      return nat.closeWindow(handle)
    }
    return false
  }

  messageBox(text: string, title: string = 'Awesome OS', type: number = 0): number {
    const nat = this.native
    if (nat && typeof nat.messageBox === 'function') {
      return nat.messageBox(text, title, type)
    }
    return -1
  }

  createAdapter(): WindowsPlatformAdapter {
    const self = this
    const native = this.native

    return {
      os: 'win',
      arch: typeof process !== 'undefined' ? process.arch : 'x64',
      isWin: true,
      get native() {
        return self.native
      },

      open(filePath: string, flags: number = O_RDONLY, mode: number = 0o644): number {
        if (native && typeof native.open === 'function') {
          return native.open(filePath, translateFlags(flags), mode)
        }
        if (typeof fs !== 'undefined' && fs.openSync) {
          let f = 'r'
          if (flags & O_WRONLY) f = flags & O_CREAT ? (flags & O_TRUNC ? 'w' : 'a') : 'r+'
          else if (flags & O_RDWR) f = flags & O_CREAT ? (flags & O_TRUNC ? 'w+' : 'a+') : 'r+'
          return fs.openSync(filePath, f, mode)
        }
        return -1
      },

      close(fd: number): number {
        if (native && typeof native.close === 'function') return native.close(fd)
        if (typeof fs !== 'undefined' && fs.closeSync) {
          fs.closeSync(fd)
          return 0
        }
        return -1
      },

      read(fd: number, buffer: any, length: number = buffer.length, offset: number = 0): number {
        if (native && typeof native.read === 'function') {
          const ptr = buffer.ptr || (buffer.buffer ? buffer : null)
          return native.read(fd, ptr, length)
        }
        if (typeof fs !== 'undefined' && fs.readSync) {
          return fs.readSync(fd, buffer, offset, length, null)
        }
        return -1
      },

      write(fd: number, buffer: any, length: number = buffer.length, offset: number = 0): number {
        if (native && typeof native.write === 'function') {
          const ptr = buffer.ptr || (buffer.buffer ? buffer : null)
          return native.write(fd, ptr, length)
        }
        if (typeof fs !== 'undefined' && fs.writeSync) {
          return fs.writeSync(fd, buffer, offset, length, null)
        }
        return -1
      },

      lseek(fd: number, offset: number, whence: number = SEEK_SET): number {
        if (native && typeof native.lseek === 'function') return native.lseek(fd, offset, whence)
        return 0
      },

      unlink(filePath: string): number {
        if (native && typeof native.unlink === 'function') return native.unlink(filePath)
        if (typeof fs !== 'undefined' && fs.unlinkSync) {
          fs.unlinkSync(filePath)
          return 0
        }
        return -1
      },

      rename(oldPath: string, newPath: string): number {
        if (native && typeof native.rename === 'function') return native.rename(oldPath, newPath)
        if (typeof fs !== 'undefined' && fs.renameSync) {
          fs.renameSync(oldPath, newPath)
          return 0
        }
        return -1
      },

      mkdir(dirPath: string, mode: number = 0o755): number {
        if (native && typeof native.mkdir === 'function') return native.mkdir(dirPath)
        if (typeof fs !== 'undefined' && fs.mkdirSync) {
          fs.mkdirSync(dirPath, { recursive: true })
          return 0
        }
        return -1
      },

      rmdir(dirPath: string): number {
        if (native && typeof native.rmdir === 'function') return native.rmdir(dirPath)
        if (typeof fs !== 'undefined' && fs.rmdirSync) {
          fs.rmdirSync(dirPath)
          return 0
        }
        return -1
      },

      chdir(dirPath: string): number {
        if (native && typeof native.chdir === 'function') return native.chdir(dirPath)
        if (typeof process !== 'undefined' && process.chdir) {
          process.chdir(dirPath)
          return 0
        }
        return -1
      },

      getcwd(buf?: any, len: number = 1024): string {
        if (native && typeof native.getcwd === 'function') return native.getcwd(buf, len)
        if (typeof process !== 'undefined' && process.cwd) return process.cwd()
        return '.'
      },

      mmap(addr: number, length: number, prot: number = PROT_READ | PROT_WRITE, flags: number = MAP_PRIVATE | MAP_ANONYMOUS): number | bigint {
        if (native && typeof native.VirtualAlloc === 'function') {
          return native.VirtualAlloc(addr || 0, length, MEM_COMMIT | MEM_RESERVE, translateProt(prot))
        }
        return 0
      },

      munmap(addr: number | bigint, length: number): number {
        if (native && typeof native.VirtualFree === 'function') {
          return native.VirtualFree(addr, 0, MEM_RELEASE)
        }
        return 0
      },

      mprotect(addr: number | bigint, length: number, prot: number): number {
        if (native && typeof native.VirtualProtect === 'function') {
          const oldProt = new Uint32Array(1)
          return native.VirtualProtect(addr, length, translateProt(prot), oldProt)
        }
        return 0
      },

      dlopen(libPath: string, flags: number = 0): any {
        if (native && typeof native.LoadLibraryA === 'function') return native.LoadLibraryA(libPath)
        return 0
      },

      dlsym(handle: any, symbol: string): any {
        if (native && typeof native.GetProcAddress === 'function') return native.GetProcAddress(handle, symbol)
        return 0
      },

      dlclose(handle: any): number {
        if (native && typeof native.FreeLibrary === 'function') return native.FreeLibrary(handle)
        return 0
      },

      dlerror(): string | null {
        if (native && typeof native.GetLastError === 'function') {
          const err = native.GetLastError()
          return err ? `Win32 Error: ${err}` : null
        }
        return null
      },

      getpid(): number {
        if (native && typeof native.GetCurrentProcessId === 'function') return native.GetCurrentProcessId()
        if (typeof process !== 'undefined') return process.pid
        return 1
      },

      hrtime(): bigint {
        if (native && typeof native.QueryPerformanceCounter === 'function' && typeof native.QueryPerformanceFrequency === 'function') {
          const count = new BigInt64Array(1)
          const freq = new BigInt64Array(1)
          native.QueryPerformanceFrequency(freq)
          native.QueryPerformanceCounter(count)
          if (freq[0] > 0n) {
            return (count[0] * 1000000000n) / freq[0]
          }
        }
        if (typeof performance !== 'undefined') {
          return BigInt(Math.floor(performance.now() * 1e6))
        }
        return BigInt(Date.now()) * 1000000n
      },

      sleep(ms: number): void {
        if (native && typeof native.Sleep === 'function') {
          native.Sleep(ms)
          return
        }
        const start = Date.now()
        while (Date.now() - start < ms) { }
      },

      exit(code: number = 0): void {
        if (native && typeof native.ExitProcess === 'function') native.ExitProcess(code)
        if (typeof process !== 'undefined') process.exit(code)
      },

      getExecutablePath(): string {
        if (native && typeof native.getExecutablePath === 'function') {
          const buf = new Uint8Array(4096)
          const len = native.getExecutablePath(buf, 4096)
          if (len > 0) {
            return typeof TextDecoder !== 'undefined'
              ? new TextDecoder().decode(buf.subarray(0, len))
              : String.fromCharCode.apply(null, Array.from(buf.subarray(0, len)))
          }
        }
        const host: any = (globalThis as any).host || (globalThis as any).b8g || (globalThis as any).lo
        if (host && host.args && host.args[0]) return host.args[0]
        if (host && host.execPath) return host.execPath
        if (typeof process !== 'undefined') {
          if (process.execPath) return process.execPath
          if (process.argv && process.argv[0]) return process.argv[0]
        }
        return ''
      },

      createKernelQueue(concurrency: number = 0): KernelQueue {
        return self.createKernelQueue(concurrency)
      },

      createMappedSnapshot(snapshotPath: string, isolateId: number = 0): MappedSnapshot {
        return self.createMappedSnapshot(snapshotPath, isolateId)
      },

      showTransparentWindow(text: string, options?: TransparentWindowOptions): number {
        return self.showTransparentWindow(text, options)
      },

      createTransparentWindow(text: string, options?: TransparentWindowOptions): any {
        return self.createTransparentWindow(text, options)
      },

      closeWindow(handle: any): boolean {
        return self.closeWindow(handle)
      },

      messageBox(text: string, title?: string, type?: number): number {
        return self.messageBox(text, title, type)
      }
    }
  }

  override get module(): LibraryModule {
    if (!this._module) {
      this._module = new LibraryModule(this.name, {
        dir: this.dir,
        srcFiles: [path.join(this.dir, 'platform_windows.cc')],
        cxxflags: isWin ? ['-D_WIN32', '-D_CRT_SECURE_NO_WARNINGS'] : [],
        api: this.api
      })
    }
    return this._module
  }

  override async build(options: ComponentBuildOptions = {}): Promise<void> {
    await this.module.compile({
      force: options.force,
      targetOS: options.targetOS || (isWin ? 'win' : 'linux'),
      targetArch: options.targetArch || (isX64 ? 'x64' : 'arm64')
    })
  }

  override async test(): Promise<boolean> {
    const adapter = this.createAdapter()
    const pid = adapter.getpid()
    if (typeof pid !== 'number' || pid <= 0) {
      throw new Error(`[platform-windows:test] Invalid process ID: ${pid}`)
    }
    const hr = adapter.hrtime()
    if (typeof hr !== 'bigint' || hr <= 0n) {
      throw new Error(`[platform-windows:test] Invalid hrtime: ${hr}`)
    }
    console.log(`[platform-windows:test] Operational (PID: ${pid}, hrtime: ${hr})`)
    return true
  }
}

// Singleton entity instance
export const platformWindowsComponent = new PlatformWindowsComponent(import.meta.dirname)
export const dir = platformWindowsComponent.dir
export const name = platformWindowsComponent.name
export const build = (opts?: any) => platformWindowsComponent.build(opts)

export const win = new Proxy({} as any, {
  get: (_target, prop) => {
    const nat = platformWindowsComponent.native || {}
    return nat[prop]
  }
})

export const platform_windows = win
export default platformWindowsComponent
