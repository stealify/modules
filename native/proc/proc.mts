/**
 * @file packages/@awesome-os/b8g/lib/proc/proc.mts
 * @description Process management & execution engine with explicit capability injection.
 */

export type ProcCapabilities = {
  os?: string
  platform?: any
  win?: any
  fs?: any
  cp?: any
  ptr?: (b: any) => any
  cstr?: (s: string) => any
  assert?: (cond: any, msg?: string) => void
  getErrno?: () => number
}

export type ProcStatus = Int32Array

export function createProc(caps: ProcCapabilities = {}) {
  const host: any = (typeof globalThis !== 'undefined' && ((globalThis as any).host || (globalThis as any).component || (globalThis as any).b8g || (globalThis as any).lo)) || {}
  
  const os = caps.os || (typeof host.os === 'function' ? host.os() : host.os) || (typeof process !== 'undefined' && process.platform === 'win32' ? 'win' : 'linux')
  const platform = caps.platform || host.platform || host.core || {}
  const win = caps.win || host.win || (typeof host.library === 'function' && host.library('win')?.win) || (typeof host.load === 'function' && host.load('win')?.win) || null
  const ptr = caps.ptr || host.ptr || ((b: any) => b)
  const cstr = caps.cstr || host.cstr || ((s: string) => s)
  const assert = caps.assert || host.assert || ((c: any, m?: string) => { if (!c) throw new Error(m) })
  const getErrno = caps.getErrno || (() => host.errno || 0)
  const cp = caps.cp || host.child_process || (typeof globalThis !== 'undefined' && (globalThis as any).process ? null : null)
  const fs = caps.fs || host.fs || null

  const noop = () => {}

  let mem: () => number = () => 0
  let exec: (name: string, vargs: string[], status?: ProcStatus) => ProcStatus | number = noop as any
  let exec_nowait: (name: string, vargs: string[]) => number = noop as any
  let waitfor: (pid: number, nohang?: boolean) => ProcStatus = noop as any
  let exec_env: (name: string, vargs: string[], env: [string, string][], status?: ProcStatus) => ProcStatus = noop as any
  let exec_path_env: (name: string, vargs: string[], env: string[], status?: ProcStatus) => ProcStatus = noop as any
  let make_args: (args: string[]) => any = noop as any
  let cputime: () => Int32Array = () => new Int32Array(6)

  function decodeStatus(pid: number, status: ProcStatus): void {
    const raw = status[0]
    const term_sig = raw & 0x7f
    if (term_sig === 0) {
      status[0] = (raw >> 8) & 0xff
      status[2] = 0
    } else if (term_sig !== 0x7f) {
      status[0] = 128 + term_sig
      status[2] = term_sig
    } else {
      status[0] = -1
      status[2] = 0
    }
    status[1] = pid
  }

  function makeArgs(args: string[]): { args: any; cstrings?: any[] } {
    const argb = new Array(args.length)
    if (!args.length) return { args: { ptr: 0 } }
    const b64 = new BigUint64Array(args.length + 1)
    for (let i = 0; i < args.length; i++) {
      const str: any = argb[i] = cstr(args[i])
      b64[i] = BigInt(str.ptr || 0)
    }
    return {
      args: ptr(new Uint8Array(b64.buffer)),
      cstrings: argb
    }
  }

  make_args = makeArgs

  if (os === 'win') {
    // Windows execution strategy
    exec = (name: string, vargs: string[], status = new Int32Array(2)) => {
      if (cp && cp.spawnSync) {
        const res = cp.spawnSync(name, vargs, { stdio: 'inherit' })
        status[0] = res.status ?? (res.error ? -1 : 0)
        return status
      }
      if (win && win.createProcess) {
        const fullCmd = [name, ...vargs].map(a => (a.includes(' ') ? `"${a}"` : a)).join(' ')
        status[0] = win.createProcess(fullCmd)
        return status
      }
      status[0] = -1
      return status
    }

    if (win && win.getProcessMemoryInfo) {
      const process_info = ptr(new Uint32Array(11))
      mem = () => {
        assert(win.getProcessMemoryInfo(process_info.ptr, process_info.byteLength))
        return Number(process_info[2])
      }
    }
  } else if (os === 'linux' || os === 'mac') {
    const { fork, execvp, waitpid, times, _SC_CLK_TCK = 100, sysconf, WNOHANG = 1, setenv, open, O_RDONLY = 0 } = platform

    if (os === 'linux' && open) {
      function findmem(str: string): number {
        const space = ' '
        let spaces = 0
        let last = 0
        while (spaces < 24) {
          const i = str.indexOf(space, last)
          if (i > 0) {
            if (spaces++ === 23) return Number(str.slice(last, i)) * 4096
            last = i + 1
          } else {
            break
          }
        }
        return 0
      }

      const buf = ptr(new Uint8Array(1024))
      const decoder = new TextDecoder()
      let fd = 0
      mem = () => {
        if (fd === 0) fd = open(`/proc/self/stat`, O_RDONLY)
        const bytes = platform.pread(fd, buf.ptr, 1024, 0)
        return findmem(decoder.decode(buf.subarray(0, bytes)))
      }
    }

    if (fork && execvp && waitpid) {
      exec = (name: string, vargs: string[], status = new Int32Array(3)) => {
        ptr(status)
        const { args } = makeArgs([name, ...vargs])
        const pid = fork()
        if (pid === 0) {
          if (execvp(name, args.ptr) !== 0) {
            const err = new Error(`could not execvp ${getErrno()}`)
            console.error(err.message)
          }
        } else if (pid > 0) {
          const rc = waitpid(pid, status.ptr, 0)
          assert(rc === pid)
          decodeStatus(pid, status)
        } else {
          status[0] = getErrno()
          status[1] = pid
          status[2] = 0
        }
        return status
      }

      exec_nowait = (name: string, vargs: string[]) => {
        const { args } = makeArgs([name, ...vargs])
        const pid = fork()
        if (pid === 0) {
          if (execvp(name, args.ptr) !== 0) {
            throw new Error(`could not execvp ${getErrno()}`)
          }
        } else if (pid < 0) {
          throw new Error(`could not fork ${getErrno()}`)
        }
        return pid
      }

      waitfor = (pid: number, nohang = false) => {
        const status = ptr(new Int32Array(2))
        status[1] = waitpid(pid, status.ptr, nohang ? WNOHANG : 0)
        return status
      }

      exec_env = (name: string, vargs: string[], env: [string, string][], status = new Int32Array(3)) => {
        ptr(status)
        const { args } = makeArgs([name, ...vargs])
        const pid = fork()
        if (pid === 0) {
          if (setenv) {
            for (let i = 0; i < env.length; i++) {
              setenv(env[i][0], env[i][1], 1)
            }
          }
          if (execvp(name, args.ptr) !== 0) {
            console.error(`could not execvp ${getErrno()}`)
          }
        } else if (pid > 0) {
          const rc = waitpid(pid, status.ptr, 0)
          assert(rc === pid)
          decodeStatus(pid, status)
        } else {
          status[0] = getErrno()
          status[1] = pid
          status[2] = 0
        }
        return status
      }

      exec_path_env = (name: string, vargs: string[], env: string[], status = new Int32Array(3)) => {
        ptr(status)
        const { args } = makeArgs([name, ...vargs])
        const env_args = makeArgs(env).args
        const pid = fork()
        if (pid === 0) {
          if (platform.execvpe) {
            platform.execvpe(name, args.ptr, env_args.ptr)
          }
        } else if (pid > 0) {
          const rc = waitpid(pid, status.ptr, 0)
          assert(rc === pid)
          decodeStatus(pid, status)
        }
        return status
      }
    }

    if (times && sysconf) {
      const clock_ticks_per_second = sysconf(_SC_CLK_TCK)
      const last = new Int32Array(6)
      const current = new Int32Array(6)
      current[5] = clock_ticks_per_second
      const time32 = ptr(new Uint32Array(7))

      cputime = () => {
        time32[4] = times(time32.ptr)
        for (let i = 0; i < 5; i++) {
          current[i] = time32[i] - last[i]
          last[i] = time32[i]
        }
        return current
      }
    }
  }

  return {
    mem,
    exec,
    exec_nowait,
    waitfor,
    exec_env,
    exec_path_env,
    make_args,
    cputime,
    decodeStatus
  }
}

// Bound default instance
export const defaultProc = createProc()
export const {
  mem,
  exec,
  exec_nowait,
  waitfor,
  exec_env,
  exec_path_env,
  make_args,
  cputime,
  decodeStatus
} = defaultProc

export default defaultProc
