/**
 * @file packages/@awesome-os/b8g/lib/platform-windows-iocp/index.mts
 * @description Windows Native Kernel Completion Queue (IOCP) component.
 */

const runtime = (typeof globalThis !== 'undefined' && ((globalThis as any).b8g || (globalThis as any).lo || (globalThis as any).component)) || null

const winIocp = runtime
  ? (runtime.library?.('platform_windows_iocp')?.platform_windows_iocp 
     || runtime.library?.('iocp')?.iocp 
     || runtime.library?.('platform_windows')?.platform_windows 
     || runtime.load?.('platform_windows_iocp') 
     || runtime.load?.('iocp') 
     || runtime.load?.('platform_windows') 
     || {})
  : {}

export type CompletionPacket = {
  bytes: number
  key: bigint
  data: bigint
}

export class KernelQueue {
  public handle: any
  private _outTuple: BigUint64Array

  constructor(concurrency = 0) {
    if (typeof winIocp.iocpCreate === 'function') {
      this.handle = winIocp.iocpCreate(concurrency)
    } else {
      this.handle = null
    }
    this._outTuple = new BigUint64Array(3)
  }

  associate(fileHandle: any, key: bigint = 0n): boolean {
    if (!this.handle || typeof winIocp.iocpAssociate !== 'function') return false
    return winIocp.iocpAssociate(this.handle, fileHandle, BigInt(key))
  }

  post(key: bigint = 0n, bytes = 0, dataPtr: bigint = 0n): boolean {
    if (!this.handle || typeof winIocp.iocpPost !== 'function') return false
    return winIocp.iocpPost(this.handle, bytes, BigInt(key), Number(dataPtr))
  }

  get(timeoutMs = 0xFFFFFFFF): CompletionPacket | null {
    if (!this.handle || typeof winIocp.iocpGet !== 'function') return null
    const res = winIocp.iocpGet(this.handle, timeoutMs, this._outTuple)
    if (res <= 0) return null
    return {
      bytes: Number(this._outTuple[0]),
      key: this._outTuple[1],
      data: this._outTuple[2]
    }
  }

  close(): void {
    if (this.handle && typeof winIocp.closeHandle === 'function') {
      winIocp.closeHandle(this.handle)
    }
    this.handle = null
  }
}

export default KernelQueue

