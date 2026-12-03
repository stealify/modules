/**
 * @file packages/@awesome-os/b8g/lib/isWin.mts
 * @description Windows platform detector with static typing.
 */

export const isWin: boolean = typeof (globalThis as any).lo !== 'undefined'
  ? ((globalThis as any).lo.os === 'win' || (globalThis as any).lo.platform === 'win')
  : (globalThis.process?.platform === 'win32')

export default isWin

