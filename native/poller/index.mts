/**
 * @file packages/@awesome-os/b8g/lib/poller/index.mts
 * @description Standalone Event Multiplexer abstraction with IOCP, epoll, and kqueue backends.
 */

export type PollEventFlags = {
  readable?: boolean
  writable?: boolean
  edgeTriggered?: boolean
  oneShot?: boolean
}

export type PollEvent = {
  udata: bigint
  fd: number
  events: number
  status: number
  flags: number
}

export const POLL_NONE = 0
export const POLL_READ = 1
export const POLL_WRITE = 2
export const POLL_ERROR = 4
export const POLL_HANGUP = 8
export const POLL_EDGE = 16
export const POLL_ONESHOT = 32

const RECORD_SIZE = 24 // 8 bytes udata, 4 bytes fd, 4 bytes events, 4 bytes status, 4 bytes flags

export class Poller {
  public handle: any = null
  public maxEvents: number
  public recordBuffer: Uint8Array
  public dataView: DataView
  private native: any

  constructor(maxEvents = 1024) {
    this.maxEvents = maxEvents
    this.recordBuffer = new Uint8Array(maxEvents * RECORD_SIZE)
    this.dataView = new DataView(this.recordBuffer.buffer, this.recordBuffer.byteOffset, this.recordBuffer.byteLength)

    const host = (globalThis as any).b8g || (globalThis as any).lo || (globalThis as any).component
    this.native = host?.load?.('poller')?.poller || host?.library?.('poller')?.poller || null

    if (this.native && typeof this.native.create === 'function') {
      this.handle = this.native.create(maxEvents)
    }
  }

  add(fd: number, flags: number = POLL_READ, udata: bigint = 0n): number {
    if (this.native && this.handle) {
      return this.native.add(this.handle, fd, flags, udata)
    }
    return 0
  }

  modify(fd: number, flags: number = POLL_READ, udata: bigint = 0n): number {
    if (this.native && this.handle) {
      return this.native.modify(this.handle, fd, flags, udata)
    }
    return 0
  }

  remove(fd: number): number {
    if (this.native && this.handle) {
      return this.native.remove(this.handle, fd)
    }
    return 0
  }

  wait(timeoutMs: number = -1): PollEvent[] {
    if (!this.native || !this.handle) return []

    const count = this.native.wait(this.handle, this.recordBuffer, this.maxEvents, timeoutMs)
    if (count <= 0) return []

    const results: PollEvent[] = []
    for (let i = 0; i < count; i++) {
      const offset = i * RECORD_SIZE
      const udata = this.dataView.getBigUint64(offset, true)
      const fd = this.dataView.getUint32(offset + 8, true)
      const events = this.dataView.getUint32(offset + 12, true)
      const status = this.dataView.getInt32(offset + 16, true)
      const flags = this.dataView.getUint32(offset + 20, true)
      results.push({ udata, fd, events, status, flags })
    }
    return results
  }

  post(udata: bigint = 0n, bytes: number = 0): number {
    if (this.native && this.handle) {
      return this.native.post(this.handle, udata, bytes)
    }
    return 0
  }

  destroy(): void {
    if (this.native && this.handle) {
      this.native.destroy(this.handle)
      this.handle = null
    }
  }
}

export default Poller

