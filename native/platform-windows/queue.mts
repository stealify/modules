/**
 * @file lib/platform-windows/queue.js
 * @description Windows Native Kernel Completion Queue (IOCP) & Zero-Copy Mapped Snapshot
 *
 * Implements:
 * 1. KernelQueue: High-throughput, lock-free Windows I/O Completion Port work queue.
 *    Supports posting tasks, single-item dequeues, and batch dequeues (GetQueuedCompletionStatusEx).
 * 2. MappedSnapshot: Memory-mapped V8 snapshot files sharing read-only physical memory
 *    across concurrent worker isolates via MapViewOfFile.
 */
const runtime = (typeof globalThis.b8g !== 'undefined' && globalThis.b8g.library)
  ? globalThis.b8g
  : ((typeof globalThis.lo !== 'undefined' && globalThis.lo.library)
    ? globalThis.lo
    : (typeof globalThis.component !== 'undefined' ? globalThis.component : null));

const win = runtime
  ? (runtime.library?.('platform_windows')?.platform_windows || runtime.library?.('win')?.win || runtime.load?.('platform_windows') || {})
  : {};

/**
 * Windows I/O Completion Port (IOCP) Work Queue
 */
export class KernelQueue {
  /**
   * @param {number} [concurrency=0] Maximum concurrent threads (0 = default to logical CPUs)
   */
  constructor(concurrency = 0) {
    this.handle = win.iocpCreate(concurrency)
    if (!this.handle) {
      throw new Error(`Failed to create Windows IOCP kernel queue (error: ${win.GetLastError?.() || 'unknown'})`)
    }
    // Pre-allocated 64-bit tuple buffer: [0] = bytes, [1] = key, [2] = overlapped/data
    this._outTuple = new BigUint64Array(3)
  }

  /**
   * Associates an OS handle (socket, pipe, or file) with this kernel completion queue.
   * @param {number|bigint} handle File or socket handle
   * @param {number|bigint} [key=0n] Associated completion key
   * @returns {boolean}
   */
  associate(handle, key = 0n) {
    if (!this.handle) throw new Error('Queue is closed')
    return win.iocpAssociate(this.handle, handle, BigInt(key))
  }

  /**
   * Enqueues an execution packet directly into the kernel queue.
   * Wakes up any waiting worker thread instantly with zero lock contention.
   *
   * @param {number|bigint} [key=0n] User completion key (e.g. task type, isolate ID, tenant ID)
   * @param {number} [bytes=0] Payload length, status, or task flags
   * @param {number|bigint} [dataPtr=0n] Pointer to custom task structure or memory buffer
   * @returns {boolean}
   */
  post(key = 0n, bytes = 0, dataPtr = 0n) {
    if (!this.handle) throw new Error('Queue is closed')
    return win.iocpPost(this.handle, bytes, BigInt(key), Number(dataPtr))
  }

  /**
   * Dequeues a task packet from the kernel queue.
   * Blocks in kernel space until a packet arrives or timeout expires.
   *
   * @param {number} [timeoutMs=0xFFFFFFFF] Wait timeout in milliseconds (0xFFFFFFFF = INFINITE)
   * @returns {{ bytes: number, key: bigint, data: bigint } | null} Returns packet or null on timeout
   */
  get(timeoutMs = 0xFFFFFFFF) {
    if (!this.handle) throw new Error('Queue is closed')
    const rc = win.iocpGet(this.handle, timeoutMs, this._outTuple.buffer)
    if (rc === 1) {
      return {
        bytes: Number(this._outTuple[0]),
        key: this._outTuple[1],
        data: this._outTuple[2]
      }
    }
    if (rc === 0) {
      return null // WAIT_TIMEOUT
    }
    throw new Error(`IOCP GetQueuedCompletionStatus failed (code: ${-rc})`)
  }

  /**
   * Batch dequeues up to maxEntries tasks from the kernel queue in a single syscall.
   *
   * @param {number} [maxEntries=64] Maximum packets to dequeue
   * @param {number} [timeoutMs=0xFFFFFFFF] Timeout in milliseconds
   * @returns {Array<{ bytes: number, key: bigint, data: bigint }>}
   */
  getBatch(maxEntries = 64, timeoutMs = 0xFFFFFFFF) {
    if (!this.handle) throw new Error('Queue is closed')
    // sizeof(OVERLAPPED_ENTRY): ULONG_PTR(8) + LPOVERLAPPED(8) + ULONG_PTR(8) + DWORD(4) + pad(4) = 32 bytes
    const entrySize = win.struct_OVERLAPPED_ENTRY_size || 32
    const entriesBuf = new Uint8Array(maxEntries * entrySize)
    const countBuf = new Uint32Array(1)

    const rc = win.iocpGetEx(this.handle, entriesBuf.buffer, maxEntries, countBuf.buffer, timeoutMs, false)
    if (rc <= 0) {
      if (rc === 0) return [] // timeout
      throw new Error(`IOCP GetQueuedCompletionStatusEx failed (code: ${-rc})`)
    }

    const count = countBuf[0]
    const results = []
    const view = new DataView(entriesBuf.buffer)

    for (let i = 0; i < count; i++) {
      const offset = i * entrySize
      const key = view.getBigUint64(offset, true)
      const ov = view.getBigUint64(offset + 8, true)
      const bytes = view.getUint32(offset + 24, true)
      results.push({ bytes, key, data: ov })
    }

    return results
  }

  /**
   * Closes the kernel completion port handle.
   */
  close() {
    if (this.handle) {
      win.closeHandle(this.handle)
      this.handle = null
    }
  }
}

/**
 * Memory-Mapped Snapshot File (Zero-Copy Read-Only Physical Memory Sharing)
 */
export class MappedSnapshot {
  /**
   * @param {string} filePath Path to snapshot file (.snap)
   */
  constructor(filePath) {
    this.path = filePath
    this._sizeBuf = new BigUint64Array(1)
    this._handlesBuf = new BigUint64Array(2) // [0] = hFile, [1] = hMap

    this.addr = win.mmapFile(filePath, this._sizeBuf.buffer, this._handlesBuf.buffer)
    if (!this.addr) {
      throw new Error(`Failed to memory-map snapshot file: ${filePath}`)
    }

    this.size = Number(this._sizeBuf[0])
    this.hFile = this._handlesBuf[0]
    this.hMap = this._handlesBuf[1]
  }

  /**
   * Unmaps and closes the underlying OS file and mapping handles.
   */
  close() {
    if (this.addr) {
      win.munmapFile(this.addr, Number(this.hMap), Number(this.hFile))
      this.addr = null
      this.hMap = 0n
      this.hFile = 0n
    }
  }
}

export default {
  KernelQueue,
  MappedSnapshot
}
