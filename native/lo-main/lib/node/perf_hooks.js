/**
 * @file perf_hooks.js
 * @description Node.js perf_hooks compatibility module for lo runtime
 */

export const performance = globalThis.performance || {
  now() {
    if (typeof globalThis.lo !== 'undefined' && globalThis.lo.hrtime) {
      return Number(globalThis.lo.hrtime()) / 1e6
    }
    return Date.now()
  }
}

export default {
  performance
}
