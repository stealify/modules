// lib/platform-mac-kqueue/api.js - Native macOS kqueue binding specification
import api from '../kevents/api.js'
export * from '../kevents/api.js'

const name = 'platform_mac_kqueue'

export { name }
export default { ...api, name }

