/**
 * @file packages/@awesome-os/b8g/lib/isMac.mts
 * @description macOS platform detector with static typing.
 */

export const isMac: boolean = typeof (globalThis as any).lo !== 'undefined'
  ? ((globalThis as any).lo.os === 'mac' || (globalThis as any).lo.platform === 'mac' || (globalThis as any).lo.platform === 'darwin')
  : (globalThis.process?.platform === 'darwin')

export default isMac

