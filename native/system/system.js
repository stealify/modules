const host = (typeof globalThis !== 'undefined' && (globalThis.host || globalThis.component || globalThis.b8g || globalThis.lo))
  || (typeof b8g !== 'undefined' ? b8g : null)
  || (typeof lo !== 'undefined' ? lo : {})

const sysMod = (host.library && host.library('system')) || (host.load && host.load('system')) || {}
const system = sysMod.system || sysMod

const cstr = host.cstr || globalThis.lo?.cstr
const ptr = host.ptr || globalThis.lo?.ptr
const { sysconf, _SC_CLK_TCK } = system

function make_args (args) {
  const argb = new Array(args.length)
  if (!args.length) return { args: new Uint8Array(0) }
  const b64 = new BigUint64Array(args.length + 1)
  for (let i = 0; i < args.length; i++) {
    const str = argb[i] = cstr ? cstr(args[i]) : args[i]
    // @ts-ignore
    b64[i] = BigInt(str.ptr || 0)
  }
  return {
    args: ptr ? ptr(new Uint8Array(b64.buffer)) : new Uint8Array(b64.buffer),
    cstrings: argb
  }
}

function wrapStrError () {
  const eb = ptr ? ptr(new Uint8Array(1024)) : new Uint8Array(1024)
  const { strerror_r } = system
  if (typeof strerror_r === 'function') {
    system.strerror = (errnum = host.errno || 0) => {
      const rc = strerror_r(errnum, eb.ptr || eb, 1024)
      if (rc !== 0) return
      return `${errnum}: ${decoder.decode(eb)}`
    }
  }
}

function wrapCPUTime () {
  const cpu32 = new Uint32Array(9)
  if (typeof system.times === 'function') {
    system.cputime = () => {
      cpu32[4] = system.times(cpu32)
      return cpu32
    }
  }
}

class SystemError extends Error {
  constructor (name) {
    const errno = host.errno || 0
    super(`${name} ${system.strerror ? system.strerror(errno) : errno}`)
    this.errno = errno
    this.name = 'SystemError'
  }
}

if (typeof sysconf === 'function') {
  system.clock_ticks_per_second = sysconf(_SC_CLK_TCK)
}
const decoder = new TextDecoder()
system.SystemError = SystemError
wrapStrError()
wrapCPUTime()

export { system, make_args }
