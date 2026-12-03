/**
 * @file packages/@awesome-os/b8g/lib/core.mts
 * @description Backward compatibility facade mapping core to unified platform.
 */

import platform, * as platformConstants from '../platform/platform.mts'

export * from '../platform/platform.mts'
export const core = platform
export default platform

