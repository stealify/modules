/**
 * @file packages/@awesome-os/b8g/lib/platform-linux.mts
 * @description Linux native kernel bindings interface.
 */

const host = (typeof globalThis !== 'undefined' && ((globalThis as any).host || (globalThis as any).component || (globalThis as any).b8g || (globalThis as any).lo))
  || (typeof (globalThis as any).b8g !== 'undefined' ? (globalThis as any).b8g : null)
  || (typeof (globalThis as any).lo !== 'undefined' ? (globalThis as any).lo : null)

export const platform_linux = host
  ? ((host.library && host.library('platform_linux')?.platform_linux) || (host.load && host.load('platform_linux')?.platform_linux) || (host.library && host.library('core')?.core) || (host.load && host.load('core')?.core) || {})
  : {}

export default platform_linux

