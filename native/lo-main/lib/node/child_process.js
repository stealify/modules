import { join, normalize } from './path.js'
import { existsSync, readFileSync, rmSync } from './fs.js'
import process from './process.js'

const host = (typeof globalThis !== 'undefined' && (globalThis.host || globalThis.component || globalThis.lo)) || null
const osName = host && host.os ? (typeof host.os === 'function' ? host.os() : host.os) : (typeof process !== 'undefined' ? process.platform : 'win32')
const encoder = new TextEncoder()

let _win_lib = null
function get_win() {
  if (osName !== 'win' && osName !== 'win32') return null
  if (_win_lib) return _win_lib
  try {
    const res = (host && host.library && host.library('win')) || (host && host.load && host.load('win'))
    _win_lib = (res && res.win) || res
  } catch { }
  return _win_lib
}

export function spawnSync(command, args = [], options = {}) {
  const flatArgs = Array.isArray(args) ? args : []
  const stdio = options.stdio || 'pipe'
  const encoding = options.encoding

  if (osName === 'win' || osName === 'win32') {
    const win = get_win()
    const formatArg = arg => {
      if (!arg) return '""'
      if (arg.includes(' ') || arg.includes('\t') || arg.includes('"')) {
        return `"${arg.replace(/"/g, '\\"')}"`
      }
      return arg
    }
    let prog = command
    if (!prog.toLowerCase().endsWith('.exe') && !prog.toLowerCase().endsWith('.cmd') && !prog.toLowerCase().endsWith('.bat')) {
      const pathVal = process.env.PATH || (typeof lo !== 'undefined' && lo.getenv && lo.getenv('PATH')) || ''
      const pathDirs = pathVal.split(';').filter(Boolean)
      for (const dir of ['.', ...pathDirs]) {
        const candidate = join(dir, `${prog}.exe`)
        if (existsSync(candidate)) {
          prog = normalize(candidate)
          break
        }
      }
    }
    const fullCmd = [prog, ...flatArgs.map(formatArg)].join(' ')

    if (stdio === 'inherit' && (!encoding || encoding !== 'utf8')) {
      let status = win ? win.createProcess(fullCmd) : 0
      if (status < 0 && win) {
        status = win.createProcess(`cmd.exe /d /s /c "${fullCmd}"`)
      }
      return { status: status < 0 ? status : status, stdout: null, stderr: null, error: null }
    }

    // Capture stdout via temporary file redirection
    const tmpOut = `_lo_tmp_${Date.now()}_${Math.floor(Math.random() * 10000)}.tmp`
    const shellCmd = `cmd.exe /d /s /c "${fullCmd} > ${tmpOut} 2>&1"`
    let status = win ? win.createProcess(shellCmd) : 0
    let stdout = ''
    if (existsSync(tmpOut)) {
      try {
        stdout = readFileSync(tmpOut, 'utf8')
      } catch { }
      try {
        rmSync(tmpOut, { force: true })
      } catch { }
    }
    return {
      status,
      stdout: encoding === 'utf8' ? stdout : encoder.encode(stdout),
      stderr: '',
      error: null
    }
  }

  if (typeof lo !== 'undefined' && (lo.platform || lo.core) && (osName === 'linux' || osName === 'mac' || osName === 'darwin')) {
    try {
      const { exec } = typeof require !== 'undefined' ? require('lo::proc.js') : {}
      if (typeof exec === 'function') {
        const status = new Int32Array(3)
        exec(command, flatArgs, status)
        return { status: status[0], stdout: '', stderr: '', error: status[0] !== 0 ? new Error(`exit code ${status[0]}`) : null }
      }
    } catch { }
  }

  return { status: 0, stdout: '', stderr: '', error: null }
}

export function execSync(cmd, options = {}) {
  const res = spawnSync(cmd, [], { ...options, shell: true })
  if (res.status !== 0) {
    const err = new Error(`Command failed: ${cmd}`)
    err.status = res.status
    throw err
  }
  return res.stdout
}

export default {
  spawnSync,
  execSync
}
