import isWin from '../../../isWin.js';
import isMac from '../../../isMac.js';

const env_overrides = new Map()

const getOs = () => (typeof lo !== 'undefined' && lo.os ? (typeof lo.os === 'function' ? lo.os() : lo.os) : (isWin ? 'win' : (isMac ? 'mac' : 'linux')));
const getArch = () => (typeof lo !== 'undefined' && lo.arch ? (typeof lo.arch === 'function' ? lo.arch() : lo.arch) : 'x64');

export const platform = isWin ? 'win32' : (isMac ? 'darwin' : 'linux');
export const arch = getArch();
export const pid = (typeof lo !== 'undefined' && lo.core && lo.core.getpid) ? lo.core.getpid() : ((typeof lo !== 'undefined' && lo.core && lo.core.GetCurrentProcessId) ? lo.core.GetCurrentProcessId() : 0);
export const env = new Proxy({}, {
  get: (target, k) => {
    if (k === 'toString' || k === 'valueOf') return () => '[object Object]'
    if (k === Symbol.toPrimitive) return () => '[object Object]'
    if (k === Symbol.toStringTag) return 'Object'
    if (k === 'constructor') return Object
    if (typeof k !== 'string') return undefined
    if (env_overrides.has(k)) return env_overrides.get(k)
    if (platform === 'win32') {
      const lower = k.toLowerCase()
      for (const [key, val] of env_overrides.entries()) {
        if (key.toLowerCase() === lower) return val
      }
    }
    const v = typeof lo !== 'undefined' && lo.getenv ? lo.getenv(k) : undefined
    return v === '' ? undefined : v
  },
  set: (_, k, v) => {
    const s = String(v)
    if (platform === 'win32') {
      const lower = k.toLowerCase()
      for (const key of env_overrides.keys()) {
        if (key.toLowerCase() === lower) {
          env_overrides.delete(key)
        }
      }
    }
    env_overrides.set(k, s)
    if (typeof lo !== 'undefined' && lo.setenv) lo.setenv(k, s)
    return true
  },
  has: (_, k) => {
    if (typeof k !== 'string') return false
    if (env_overrides.has(k)) return true
    if (platform === 'win32') {
      const lower = k.toLowerCase()
      for (const key of env_overrides.keys()) {
        if (key.toLowerCase() === lower) return true
      }
    }
    const v = typeof lo !== 'undefined' && lo.getenv ? lo.getenv(k) : undefined
    return typeof v === 'string' && v.length > 0
  },
  deleteProperty: (_, k) => {
    if (platform === 'win32') {
      const lower = k.toLowerCase()
      for (const key of env_overrides.keys()) {
        if (key.toLowerCase() === lower) {
          env_overrides.delete(key)
        }
      }
    }
    env_overrides.delete(k)
    return true
  }
})

export const argv = (typeof lo !== 'undefined' && lo.args) ? lo.args : (globalThis.process?.argv || ['lo'])
export const cwd = () => (typeof lo !== 'undefined' && lo.getcwd ? lo.getcwd() : (globalThis.process?.cwd?.() || '.'))
export const exit = (code = 0) => {
  if (typeof lo !== 'undefined' && lo.exit) lo.exit(code)
  else if (globalThis.process?.exit) globalThis.process.exit(code)
}
export const hrtime = Object.assign(
  (time) => {
    if (typeof lo !== 'undefined' && lo.hrtime) {
      const cur = lo.hrtime()
      if (time) {
        const diff = cur - (time[0] * 1e9 + time[1])
        return [Math.floor(diff / 1e9), diff % 1e9]
      }
      return [Math.floor(cur / 1e9), cur % 1e9]
    }
    return [0, 0]
  },
  {
    bigint: () => (typeof lo !== 'undefined' && lo.hrtime ? BigInt(lo.hrtime()) : 0n)
  }
)
export const nextTick = (fn, ...args) => queueMicrotask(() => fn(...args))
export const version = (typeof lo !== 'undefined' && lo.version && lo.version.v8) ? `v${lo.version.v8}` : 'v20.0.0'
export const versions = {
  node: '20.0.0',
  v8: (typeof lo !== 'undefined' && lo.version && lo.version.v8) || '12.0.0',
  lo: (typeof lo !== 'undefined' && lo.version && lo.version.lo) || '0.1.0'
}

const process = {
  platform,
  arch,
  pid,
  env,
  argv,
  cwd,
  exit,
  hrtime,
  nextTick,
  version,
  versions
}

export default process
