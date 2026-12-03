/**
 * @file packages/@awesome-os/b8g/lib/win.mts
 * @description Backward compatibility facade mapping win to platform-windows and platform.
 */

import platform_windows from './platform-windows.mts'
import platform from './platform.mts'

export * from './platform-windows.mts'
export const win = platform_windows
export default platform

