/**
 * @file packages/@awesome-os/b8g/lib/loop/loop.mts
 * @description Event loop engine (IOCP on Windows, epoll on Linux, kqueue on macOS) with capability injection.
 */

export type LoopCapabilities = {
  os?: string
  core?: any
  win?: any
  poller?: any
  epoll?: any
  kevents?: any
  assert?: (cond: any, msg?: string) => void
  ptr?: (b: any) => any
}

export type TimerCallback = () => void

export interface LoopTimer {
  timeout: number
  repeat: number
  callback: TimerCallback
  nextDue: number
}

export interface LoopInstance {
  readonly size: number
  setImmediate(fn: () => void): void
  add(fd: number, callback: (fd: number, mask?: number) => void, flags?: number, onerror?: (fd: number, mask: number) => void): number
  modify(fd: number, callback?: (fd: number, mask?: number) => void, flags?: number, onerror?: (fd: number, mask: number) => void): number
  remove(fd: number, flags?: number): number
  poll(timeout?: number): number
  close(): number
  add_timer?(timer: LoopTimer): number
  remove_timer?(timer: LoopTimer): number
}

const noop = () => {}

export class WinLoop implements LoopInstance {
  #size = 0
  #iocpHandle: any = null
  #outTuple = new BigUint64Array(3)
  maxEvents = 4096
  callbacks: any = {}
  timers: any[] = []
  immediates: any[] = []
  _native: any = null

  static Readable = 1
  static Writable = 2
  static ReadableWritable = 3
  static EdgeTriggered = 0
  static Blocked = 11
  static Errored = 1
  static Hangup = 1

  constructor(nevents = 4096, caps: LoopCapabilities = {}) {
    this.maxEvents = nevents
    const host: any = (typeof globalThis !== 'undefined' && ((globalThis as any).host || (globalThis as any).component || (globalThis as any).lo)) || {}
    const winMod = caps.win || caps.poller || (host.library && (host.library('platform_windows') || host.library('win') || host.library('poller')))
      || (host.load && (host.load('platform_windows') || host.load('win') || host.load('poller')))
      || {}
    this._native = winMod.platform_windows || winMod.win || winMod.poller || winMod

    if (this._native && typeof this._native.iocpCreate === 'function') {
      try {
        this.#iocpHandle = this._native.iocpCreate(0)
      } catch {}
    } else if (this._native && typeof this._native.create === 'function') {
      try {
        this.#iocpHandle = this._native.create(nevents)
      } catch {}
    }
  }

  get size(): number {
    return this.#size
  }

  setImmediate(fn: () => void): void {
    this.immediates.push(fn)
  }

  add(fd: number, callback: (fd: number, mask?: number) => void): number {
    this.callbacks[fd] = callback
    if (this.#iocpHandle && this._native && typeof this._native.iocpAssociate === 'function') {
      try {
        this._native.iocpAssociate(this.#iocpHandle, fd, BigInt(fd))
      } catch {}
    }
    this.#size++
    return 0
  }

  modify(fd: number, callback?: (fd: number, mask?: number) => void): number {
    if (callback) this.callbacks[fd] = callback
    return 0
  }

  remove(fd: number): number {
    if (!this.callbacks[fd]) return 0
    delete this.callbacks[fd]
    this.#size--
    return 0
  }

  add_timer(timer: LoopTimer): number {
    this.timers.push(timer)
    this.#size++
    return 0
  }

  remove_timer(timer: LoopTimer): number {
    const idx = this.timers.indexOf(timer)
    if (idx !== -1) {
      this.timers.splice(idx, 1)
      this.#size--
    }
    return 0
  }

  poll(timeout = -1): number {
    let imm_len = this.immediates.length
    let completions = 0
    if (this.#size === 0 && imm_len === 0) return 0
    if (imm_len) {
      completions += imm_len
      while (imm_len--) {
        try {
          const fn = this.immediates.shift()
          if (fn) fn()
        } catch {}
      }
    }
    const now = Date.now()
    for (const t of [...this.timers]) {
      if (now >= t.nextDue) {
        t.callback()
        completions++
        if (t.repeat > 0) {
          t.nextDue = now + t.repeat
        } else {
          this.remove_timer(t)
        }
      }
    }

    let waitMs = timeout
    if (this.timers.length > 0 && completions === 0) {
      let minWait = 1000
      for (const t of this.timers) {
        const diff = Math.max(0, t.nextDue - now)
        if (diff < minWait) minWait = diff
      }
      if (timeout >= 0) {
        waitMs = Math.min(timeout, minWait)
      } else {
        waitMs = minWait
      }
    }

    if (this.#iocpHandle && this._native && typeof this._native.iocpGet === 'function' && waitMs !== 0) {
      const waitTimeout = waitMs < 0 ? 0xFFFFFFFF : waitMs
      const res = this._native.iocpGet(this.#iocpHandle, waitTimeout, this.#outTuple)
      if (res > 0) {
        const key = Number(this.#outTuple[1])
        if (this.callbacks[key]) {
          try {
            this.callbacks[key](key)
            completions++
          } catch {}
        }
      }
    } else if (waitMs > 0 && completions === 0) {
      const sab = new Int32Array(new SharedArrayBuffer(4))
      Atomics.wait(sab, 0, 0, Math.min(waitMs, 50))
    }

    return this.#size
  }

  close(): number {
    this.timers = []
    this.callbacks = {}
    this.#size = 0
    this.#iocpHandle = null
    return 0
  }
}

export class UnixLoop implements LoopInstance {
  #size = 0
  maxEvents = 4096
  events: any = null
  fd = 0
  callbacks: any = {}
  errors: any = {}
  immediates: any[] = []
  _epoll: any = null

  static Readable = 1
  static Writable = 4
  static ReadableWritable = 5
  static EdgeTriggered = 0x80000000
  static Blocked = 11
  static Errored = 8
  static Hangup = 16

  constructor(nevents = 4096, caps: LoopCapabilities = {}) {
    this.maxEvents = nevents
    const host: any = (typeof globalThis !== 'undefined' && ((globalThis as any).host || (globalThis as any).component || (globalThis as any).lo)) || {}
    const epollMod = caps.epoll || (host.library && host.library('epoll')) || (host.load && host.load('epoll')) || {}
    this._epoll = epollMod.epoll || epollMod
    if (this._epoll && typeof this._epoll.create === 'function') {
      this.fd = this._epoll.create(0o2000000)
    }
  }

  get size(): number {
    return this.#size
  }

  setImmediate(fn: () => void): void {
    this.immediates.push(fn)
  }

  add(fd: number, callback: (fd: number, mask?: number) => void, flags = 1, onerror: (fd: number, mask: number) => void = noop): number {
    this.callbacks[fd] = callback
    if (onerror) this.errors[fd] = onerror
    this.#size++
    return 0
  }

  modify(fd: number, callback?: (fd: number, mask?: number) => void, flags = 1, onerror: (fd: number, mask: number) => void = noop): number {
    if (callback) this.callbacks[fd] = callback
    if (onerror) this.errors[fd] = onerror
    return 0
  }

  remove(fd: number): number {
    if (!this.callbacks[fd]) return 0
    delete this.callbacks[fd]
    delete this.errors[fd]
    this.#size--
    return 0
  }

  poll(timeout = -1): number {
    let imm_len = this.immediates.length
    let completions = 0
    if (this.#size === 0 && imm_len === 0) return 0
    if (imm_len) {
      completions += imm_len
      while (imm_len--) {
        try {
          const fn = this.immediates.shift()
          if (fn) fn()
        } catch {}
      }
    }
    return completions
  }

  close(): number {
    if (this._epoll && typeof this._epoll.close === 'function') {
      return this._epoll.close(this.fd)
    }
    return 0
  }
}

export function createLoop(nevents = 4096, caps: LoopCapabilities = {}): LoopInstance {
  const host: any = (typeof globalThis !== 'undefined' && ((globalThis as any).host || (globalThis as any).component || (globalThis as any).lo)) || {}
  const rawOs = caps.os || (typeof host.os === 'function' ? host.os() : host.os) || (typeof process !== 'undefined' && process.platform === 'win32' ? 'win' : 'linux')
  if (rawOs === 'win' || rawOs === 'win32') {
    return new WinLoop(nevents, caps)
  }
  return new UnixLoop(nevents, caps)
}

const host: any = (typeof globalThis !== 'undefined' && ((globalThis as any).host || (globalThis as any).component || (globalThis as any).lo)) || {}
const defaultOs = (typeof host.os === 'function' ? host.os() : host.os) || (typeof process !== 'undefined' && process.platform === 'win32' ? 'win' : 'linux')
export const Loop: any = (defaultOs === 'win' || defaultOs === 'win32') ? WinLoop : UnixLoop

export default Loop
