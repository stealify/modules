/**
 * @file packages/@awesome-os/b8g/lib/scheduler/scheduler.mts
 * @description Standalone Thread & Context Scheduler with CPU affinity, priority, and fiber dispatching.
 *              Strictly erasable TypeScript types (no parameter properties, type instead of interface).
 */

import os from 'node:os'

export type SchedPriority = 'lowest' | 'low' | 'normal' | 'high' | 'highest'

export type CoreTopology = {
  totalCores: number
  activeCore: number
}

const PRIORITY_MAP: Record<SchedPriority, number> = {
  lowest: -2,
  low: -1,
  normal: 0,
  high: 1,
  highest: 2
}

export class Scheduler {
  public totalCores: number
  private native: any

  constructor() {
    const host = (globalThis as any).b8g || (globalThis as any).lo || (globalThis as any).component
    this.native = host?.load?.('scheduler')?.scheduler || host?.library?.('scheduler')?.scheduler || null
    this.totalCores = this.getCpuCount()
  }

  getCpuCount(): number {
    if (this.native && typeof this.native.b8g_sched_get_cpu_count === 'function') {
      return this.native.b8g_sched_get_cpu_count()
    }
    if (this.native && typeof this.native.cpu_count === 'function') {
      return this.native.cpu_count()
    }
    return os.cpus().length || 1
  }

  getCurrentCore(): number {
    if (this.native && typeof this.native.b8g_sched_get_current_core === 'function') {
      return this.native.b8g_sched_get_current_core()
    }
    return 0
  }

  setAffinity(coreId: number): boolean {
    if (coreId < 0 || coreId >= this.totalCores) return false
    if (this.native && typeof this.native.b8g_sched_set_thread_affinity === 'function') {
      return this.native.b8g_sched_set_thread_affinity(coreId) === 0
    }
    return true
  }

  setPriority(level: SchedPriority): boolean {
    const numericPriority = PRIORITY_MAP[level] ?? 0
    if (this.native && typeof this.native.b8g_sched_set_thread_priority === 'function') {
      return this.native.b8g_sched_set_thread_priority(numericPriority) === 0
    }
    return true
  }

  yield(): void {
    if (this.native && typeof this.native.b8g_sched_yield === 'function') {
      this.native.b8g_sched_yield()
    } else {
      Atomics.wait(new Int32Array(new SharedArrayBuffer(4)), 0, 0, 0)
    }
  }

  getTopology(): CoreTopology {
    return {
      totalCores: this.totalCores,
      activeCore: this.getCurrentCore()
    }
  }
}

export default Scheduler

