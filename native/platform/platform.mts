/**
 * @file packages/@awesome-os/b8g/lib/platform.mts
 * @description Unified cross-platform abstraction with TypeScript overloads,
 *              dynamic import for platform-windows / platform-linux / platform-mac,
 *              POSIX CRT flags translation, virtual memory, and process primitives.
 */

import { fs } from '@component-manager/b8g-component'

// ── Unified Constants ──────────────────────────────────────────────────────────

export const O_RDONLY = 0x0000
export const O_WRONLY = 0x0001
export const O_RDWR   = 0x0002
export const O_CREAT  = 0x0040
export const O_EXCL   = 0x0080
export const O_TRUNC  = 0x0200
export const O_APPEND = 0x0400

export const S_IFMT   = 0xf000
export const S_IFDIR  = 0x4000
export const S_IFCHR  = 0x2000
export const S_IFBLK  = 0x6000
export const S_IFREG  = 0x8000
export const S_IFLNK  = 0xa000
export const S_IFSOCK = 0xc000
export const S_IFIFO  = 0x1000

export const S_IRWXU = 0x01c0
export const S_IRUSR = 0x0100
export const S_IWUSR = 0x0080
export const S_IXUSR = 0x0040
export const S_IRWXG = 0x0038
export const S_IRGRP = 0x0020
export const S_IWGRP = 0x0010
export const S_IXGRP = 0x0008
export const S_IRWXO = 0x0007
export const S_IROTH = 0x0004
export const S_IWOTH = 0x0002
export const S_IXOTH = 0x0001

export const PROT_NONE  = 0x00
export const PROT_READ  = 0x01
export const PROT_WRITE = 0x02
export const PROT_EXEC  = 0x04

export const MAP_SHARED    = 0x01
export const MAP_PRIVATE   = 0x02
export const MAP_ANONYMOUS = 0x20
export const MAP_JIT       = 0x0800

export const SEEK_SET = 0
export const SEEK_CUR = 1
export const SEEK_END = 2

export const STDIN_FILENO  = 0
export const STDOUT_FILENO = 1
export const STDERR_FILENO = 2

// ── Platform Detection ────────────────────────────────────────────────────────

const host: any =
  (typeof globalThis !== 'undefined' &&
    ((globalThis as any).host ||
      (globalThis as any).b8g ||
      (globalThis as any).lo)) ||
  (typeof (globalThis as any).b8g !== 'undefined' ? (globalThis as any).b8g : null) ||
  (typeof (globalThis as any).lo !== 'undefined' ? (globalThis as any).lo : null)

export const isWin =
  (typeof process !== 'undefined' && process.platform === 'win32') ||
  (typeof host?.os === 'function' && host.os() === 'win')
export const isMac =
  (typeof process !== 'undefined' && process.platform === 'darwin') ||
  (typeof host?.os === 'function' && host.os() === 'mac')
export const isLinux = !isWin && !isMac

export const targetOS: 'win' | 'mac' | 'linux' = isWin ? 'win' : isMac ? 'mac' : 'linux'
export const targetArch: string =
  typeof host?.arch === 'function'
    ? host.arch()
    : typeof process !== 'undefined'
      ? process.arch
      : 'x64'

// ── Unified Platform Interface ────────────────────────────────────────────────

export interface Platform {
  readonly os: 'win' | 'linux' | 'mac'
  readonly arch: string
  readonly isWin: boolean
  readonly isMac: boolean
  readonly isLinux: boolean

  // File Descriptor / VFS Operations
  open(path: string, flags?: number, mode?: number): number
  close(fd: number): number
  read(fd: number, buffer: Uint8Array | any, length?: number, offset?: number): number
  write(fd: number, buffer: Uint8Array | any, length?: number, offset?: number): number
  lseek(fd: number, offset: number, whence?: number): number
  unlink(path: string): number
  rename(oldPath: string, newPath: string): number
  mkdir(path: string, mode?: number): number
  rmdir(path: string): number
  chdir(path: string): number
  getcwd(buf?: any, len?: number): string

  // Virtual Memory Operations
  mmap(addr: number, length: number, prot?: number, flags?: number): number | bigint
  munmap(addr: number | bigint, length: number): number
  mprotect(addr: number | bigint, length: number, prot: number): number

  // Dynamic Linker Operations
  dlopen(path: string, flags?: number): any
  dlsym(handle: any, symbol: string): any
  dlclose(handle: any): number
  dlerror(): string | null

  // Process & Clocks
  getpid(): number
  hrtime(): bigint
  sleep(ms: number): void
  exit(code?: number): void
  getExecutablePath(): string

  // macOS / BSD extensions
  task_self?(): number

  // Underlying native binding
  readonly native?: any
}

// ── Linux / Mac Adapters ──────────────────────────────────────────────────────

export function createLinuxAdapter(native: any): Platform {
  return {
    os: 'linux',
    arch: targetArch,
    isWin: false,
    isMac: false,
    isLinux: true,
    get native() { return native },

    open(p: string, flags: number = O_RDONLY, mode: number = 0o644): number {
      if (native && typeof native.open === 'function') return native.open(p, flags, mode)
      if (typeof fs !== 'undefined' && fs.openSync) {
        let f = 'r'
        if (flags & O_WRONLY) f = flags & O_CREAT ? (flags & O_TRUNC ? 'w' : 'a') : 'r+'
        else if (flags & O_RDWR) f = flags & O_CREAT ? (flags & O_TRUNC ? 'w+' : 'a+') : 'r+'
        return fs.openSync(p, f, mode)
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

    unlink(p: string): number {
      if (native && typeof native.unlink === 'function') return native.unlink(p)
      if (typeof fs !== 'undefined' && fs.unlinkSync) {
        fs.unlinkSync(p)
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

    mkdir(p: string, mode: number = 0o755): number {
      if (native && typeof native.mkdir === 'function') return native.mkdir(p, mode)
      if (typeof fs !== 'undefined' && fs.mkdirSync) {
        fs.mkdirSync(p, { recursive: true })
        return 0
      }
      return -1
    },

    rmdir(p: string): number {
      if (native && typeof native.rmdir === 'function') return native.rmdir(p)
      if (typeof fs !== 'undefined' && fs.rmdirSync) {
        fs.rmdirSync(p)
        return 0
      }
      return -1
    },

    chdir(p: string): number {
      if (native && typeof native.chdir === 'function') return native.chdir(p)
      if (typeof process !== 'undefined' && process.chdir) {
        process.chdir(p)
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
      if (native && typeof native.mmap === 'function') {
        return native.mmap(addr || 0, length, prot, flags, -1, 0)
      }
      return 0
    },

    munmap(addr: number | bigint, length: number): number {
      if (native && typeof native.munmap === 'function') return native.munmap(addr, length)
      return 0
    },

    mprotect(addr: number | bigint, length: number, prot: number): number {
      if (native && typeof native.mprotect === 'function') return native.mprotect(addr, length, prot)
      return 0
    },

    dlopen(p: string, flags: number = 1): any {
      if (native && typeof native.dlopen === 'function') return native.dlopen(p, flags)
      return 0
    },

    dlsym(handle: any, symbol: string): any {
      if (native && typeof native.dlsym === 'function') return native.dlsym(handle, symbol)
      return 0
    },

    dlclose(handle: any): number {
      if (native && typeof native.dlclose === 'function') return native.dlclose(handle)
      return 0
    },

    dlerror(): string | null {
      if (native && typeof native.dlerror === 'function') return native.dlerror()
      return null
    },

    getpid(): number {
      if (native && typeof native.getpid === 'function') return native.getpid()
      if (typeof process !== 'undefined') return process.pid
      return 1
    },

    hrtime(): bigint {
      if (native && typeof native.clock_gettime === 'function') {
        const ts = new BigUint64Array(2)
        native.clock_gettime(1, ts) // CLOCK_MONOTONIC
        return ts[0] * 1000000000n + ts[1]
      }
      if (typeof performance !== 'undefined') {
        return BigInt(Math.floor(performance.now() * 1e6))
      }
      return BigInt(Date.now()) * 1000000n
    },

    sleep(ms: number): void {
      if (native && typeof native.usleep === 'function') {
        native.usleep(ms * 1000)
        return
      }
      const start = Date.now()
      while (Date.now() - start < ms) {}
    },

    exit(code: number = 0): void {
      if (native && typeof native.exit === 'function') native.exit(code)
      if (typeof process !== 'undefined') process.exit(code)
    },

    getExecutablePath(): string {
      if (native && typeof native.readlink === 'function') {
        const buf = new Uint8Array(4096)
        const len = native.readlink('/proc/self/exe', buf, 4096)
        if (len > 0) {
          return typeof TextDecoder !== 'undefined'
            ? new TextDecoder().decode(buf.subarray(0, len))
            : String.fromCharCode.apply(null, Array.from(buf.subarray(0, len)))
        }
      }
      if (host && host.args && host.args[0]) return host.args[0]
      if (host && host.execPath) return host.execPath
      if (typeof process !== 'undefined') {
        if (process.execPath) return process.execPath
        if (process.argv && process.argv[0]) return process.argv[0]
      }
      return ''
    }
  }
}

export function createMacAdapter(native: any): Platform {
  return {
    os: 'mac',
    arch: targetArch,
    isWin: false,
    isMac: true,
    isLinux: false,
    get native() { return native },

    open(p: string, flags: number = O_RDONLY, mode: number = 0o644): number {
      if (native && typeof native.open === 'function') return native.open(p, flags, mode)
      if (typeof fs !== 'undefined' && fs.openSync) {
        let f = 'r'
        if (flags & O_WRONLY) f = flags & O_CREAT ? (flags & O_TRUNC ? 'w' : 'a') : 'r+'
        else if (flags & O_RDWR) f = flags & O_CREAT ? (flags & O_TRUNC ? 'w+' : 'a+') : 'r+'
        return fs.openSync(p, f, mode)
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

    unlink(p: string): number {
      if (native && typeof native.unlink === 'function') return native.unlink(p)
      if (typeof fs !== 'undefined' && fs.unlinkSync) {
        fs.unlinkSync(p)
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

    mkdir(p: string, mode: number = 0o755): number {
      if (native && typeof native.mkdir === 'function') return native.mkdir(p, mode)
      if (typeof fs !== 'undefined' && fs.mkdirSync) {
        fs.mkdirSync(p, { recursive: true })
        return 0
      }
      return -1
    },

    rmdir(p: string): number {
      if (native && typeof native.rmdir === 'function') return native.rmdir(p)
      if (typeof fs !== 'undefined' && fs.rmdirSync) {
        fs.rmdirSync(p)
        return 0
      }
      return -1
    },

    chdir(p: string): number {
      if (native && typeof native.chdir === 'function') return native.chdir(p)
      if (typeof process !== 'undefined' && process.chdir) {
        process.chdir(p)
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
      if (native && typeof native.mmap === 'function') {
        return native.mmap(addr || 0, length, prot, flags, -1, 0)
      }
      return 0
    },

    munmap(addr: number | bigint, length: number): number {
      if (native && typeof native.munmap === 'function') return native.munmap(addr, length)
      return 0
    },

    mprotect(addr: number | bigint, length: number, prot: number): number {
      if (native && typeof native.mprotect === 'function') return native.mprotect(addr, length, prot)
      return 0
    },

    dlopen(p: string, flags: number = 1): any {
      if (native && typeof native.dlopen === 'function') return native.dlopen(p, flags)
      return 0
    },

    dlsym(handle: any, symbol: string): any {
      if (native && typeof native.dlsym === 'function') return native.dlsym(handle, symbol)
      return 0
    },

    dlclose(handle: any): number {
      if (native && typeof native.dlclose === 'function') return native.dlclose(handle)
      return 0
    },

    dlerror(): string | null {
      if (native && typeof native.dlerror === 'function') return native.dlerror()
      return null
    },

    getpid(): number {
      if (native && typeof native.getpid === 'function') return native.getpid()
      if (typeof process !== 'undefined') return process.pid
      return 1
    },

    hrtime(): bigint {
      if (native && typeof native.clock_gettime === 'function') {
        const ts = new BigUint64Array(2)
        native.clock_gettime(6, ts) // CLOCK_MONOTONIC on Darwin
        return ts[0] * 1000000000n + ts[1]
      }
      if (typeof performance !== 'undefined') {
        return BigInt(Math.floor(performance.now() * 1e6))
      }
      return BigInt(Date.now()) * 1000000n
    },

    sleep(ms: number): void {
      if (native && typeof native.usleep === 'function') {
        native.usleep(ms * 1000)
        return
      }
      const start = Date.now()
      while (Date.now() - start < ms) {}
    },

    exit(code: number = 0): void {
      if (native && typeof native.exit === 'function') native.exit(code)
      if (typeof process !== 'undefined') process.exit(code)
    },

    getExecutablePath(): string {
      if (host && host.args && host.args[0]) return host.args[0]
      if (host && host.execPath) return host.execPath
      if (typeof process !== 'undefined') {
        if (process.execPath) return process.execPath
        if (process.argv && process.argv[0]) return process.argv[0]
      }
      return ''
    },

    task_self(): number {
      if (native && typeof native.task_self === 'function') return native.task_self()
      return 0
    }
  }
}

// ── Dynamic Platform Adapter Loader ───────────────────────────────────────────

let _cachedAdapter: Platform | null = null
let _loadPromise: Promise<Platform> | null = null

/**
 * Dynamically imports and instantiates the active platform component adapter.
 * Uses dynamic import for `platform-windows` (and POSIX equivalents) to ensure
 * OS-specific components are loaded on-demand.
 */
export async function loadPlatformAdapter(): Promise<Platform> {
  if (_cachedAdapter) return _cachedAdapter
  if (_loadPromise) return _loadPromise

  _loadPromise = (async () => {
    if (isWin) {
      // Dynamic import of the independent platform-windows component
      const mod = await import('./platform-windows/platform-windows.mts')
      const comp = mod.platformWindowsComponent || mod.default
      if (comp && typeof comp.createAdapter === 'function') {
        _cachedAdapter = comp.createAdapter() as unknown as Platform
      } else {
        _cachedAdapter = comp as unknown as Platform
      }
    } else if (isMac) {
      const mod = await import('./platform-mac.js')
      const native = mod.platform_mac || mod.default || mod
      _cachedAdapter = createMacAdapter(native)
    } else {
      const mod = await import('./platform-linux.js')
      const native = mod.platform_linux || mod.default || mod
      _cachedAdapter = createLinuxAdapter(native)
    }
    return _cachedAdapter!
  })()

  return _loadPromise
}

/**
 * Creates an immediate synchronous fallback adapter when asynchronous loading
 * has not yet completed.
 */
function getSyncFallbackAdapter(): Platform {
  if (_cachedAdapter) return _cachedAdapter

  // 1. Direct host/lo native bindings if already present
  if (isWin) {
    const winNative =
      (typeof host?.library === 'function' && host.library('platform_windows')?.platform_windows) ||
      (typeof host?.load === 'function' && host.load('platform_windows')?.platform_windows) ||
      (typeof host?.library === 'function' && host.library('win')?.win) ||
      (typeof host?.load === 'function' && host.load('win')?.win) ||
      host?.core ||
      null

    if (winNative) {
      // Create adapter synchronously using runtime host binding
      const compDir = (import.meta as any).dirname || ''
      const mod = (globalThis as any).__b8g_win_adapter
      if (mod) return mod
    }
  }

  // 2. Default node/process/fs fallback
  if (isWin) {
    return {
      os: 'win',
      arch: targetArch,
      isWin: true,
      isMac: false,
      isLinux: false,
      open: (p, flags = O_RDONLY, mode = 0o644) => {
        let f = 'r'
        if (flags & O_WRONLY) f = flags & O_CREAT ? (flags & O_TRUNC ? 'w' : 'a') : 'r+'
        else if (flags & O_RDWR) f = flags & O_CREAT ? (flags & O_TRUNC ? 'w+' : 'a+') : 'r+'
        return fs.openSync(p, f, mode)
      },
      close: (fd) => { fs.closeSync(fd); return 0 },
      read: (fd, buf, len = buf.length, off = 0) => fs.readSync(fd, buf, off, len, null),
      write: (fd, buf, len = buf.length, off = 0) => fs.writeSync(fd, buf, off, len, null),
      lseek: () => 0,
      unlink: (p) => { fs.unlinkSync(p); return 0 },
      rename: (oldP, newP) => { fs.renameSync(oldP, newP); return 0 },
      mkdir: (p) => { fs.mkdirSync(p, { recursive: true }); return 0 },
      rmdir: (p) => { fs.rmdirSync(p); return 0 },
      chdir: (p) => { process.chdir(p); return 0 },
      getcwd: () => process.cwd(),
      mmap: () => 0,
      munmap: () => 0,
      mprotect: () => 0,
      dlopen: () => 0,
      dlsym: () => 0,
      dlclose: () => 0,
      dlerror: () => null,
      getpid: () => process.pid,
      hrtime: () => BigInt(Date.now()) * 1000000n,
      sleep: (ms) => { const s = Date.now(); while (Date.now() - s < ms) {} },
      exit: (code = 0) => process.exit(code),
      getExecutablePath: () => (host?.args?.[0] || process.execPath || process.argv?.[0] || '')
    }
  }

  return createLinuxAdapter(host?.core || null)
}

// ── Unified Platform Proxy Instance ───────────────────────────────────────────

/**
 * Transparent proxy representing the single unified platform instance.
 * Automatically delegates calls to the active platform adapter, loading it dynamically.
 */
export const platform: Platform = new Proxy({} as Platform, {
  get: (_target, prop: string | symbol) => {
    // If the adapter has been loaded, use it directly
    if (_cachedAdapter && prop in _cachedAdapter) {
      const val = (_cachedAdapter as any)[prop]
      return typeof val === 'function' ? val.bind(_cachedAdapter) : val
    }

    // Trigger asynchronous load in background if not already started
    if (!_cachedAdapter && !_loadPromise) {
      loadPlatformAdapter().catch(() => {})
    }

    // Use synchronous fallback
    const fallback = getSyncFallbackAdapter()
    const val = (fallback as any)[prop]
    return typeof val === 'function' ? val.bind(fallback) : val
  }
})

// Trigger background load
loadPlatformAdapter().catch(() => {})

export const open = (p: string, flags?: number, mode?: number) => platform.open(p, flags, mode)
export const close = (fd: number) => platform.close(fd)
export const read = (fd: number, buffer: any, length?: number, offset?: number) => platform.read(fd, buffer, length, offset)
export const write = (fd: number, buffer: any, length?: number, offset?: number) => platform.write(fd, buffer, length, offset)
export const lseek = (fd: number, offset: number, whence?: number) => platform.lseek(fd, offset, whence)
export const unlink = (p: string) => platform.unlink(p)
export const rename = (oldPath: string, newPath: string) => platform.rename(oldPath, newPath)
export const mkdir = (p: string, mode?: number) => platform.mkdir(p, mode)
export const rmdir = (p: string) => platform.rmdir(p)
export const chdir = (p: string) => platform.chdir(p)
export const getcwd = (buf?: any, len?: number) => platform.getcwd(buf, len)
export const mmap = (addr: number, length: number, prot?: number, flags?: number) => platform.mmap(addr, length, prot, flags)
export const munmap = (addr: number | bigint, length: number) => platform.munmap(addr, length)
export const mprotect = (addr: number | bigint, length: number, prot: number) => platform.mprotect(addr, length, prot)
export const dlopen = (p: string, flags?: number) => platform.dlopen(p, flags)
export const dlsym = (handle: any, symbol: string) => platform.dlsym(handle, symbol)
export const dlclose = (handle: any) => platform.dlclose(handle)
export const dlerror = () => platform.dlerror()
export const getpid = () => platform.getpid()
export const hrtime = () => platform.hrtime()
export const sleep = (ms: number) => platform.sleep(ms)
export const exit = (code?: number) => platform.exit(code)
export const getExecutablePath = () => platform.getExecutablePath()

export default platform
