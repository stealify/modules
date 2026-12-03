// lib/platform-linux-epoll/api.js - Native Linux epoll binding specification
import api from '../epoll/api.js'
export * from '../epoll/api.js'

const name = 'platform_linux_epoll'

export { name }
export default { ...api, name }

