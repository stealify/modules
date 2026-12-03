import platformUtil from '../../../platform.js';

const platform = (typeof globalThis.platform !== 'undefined')
  ? globalThis.platform
  : ((typeof lo !== 'undefined' && (lo.platform || lo.core)) ? (lo.platform || lo.core) : platformUtil);
const core = platform;
const ptr = (typeof lo !== 'undefined' && lo.ptr) ? lo.ptr : (b => b);

let _win_lib = null
function get_win() {
  const host = globalThis.host || globalThis.component || globalThis.lo
  const osName = core.os || (host && host.os && (typeof host.os === 'function' ? host.os() : host.os)) || 'win'
  if (osName !== 'win' && osName !== 'win32') return null
  if (_win_lib) return _win_lib
  try {
    const res = (host && host.library && host.library('win')) || (host && host.load && host.load('win'))
    _win_lib = (res && res.win) || res
  } catch {}
  return _win_lib
}

const encoder = typeof TextEncoder !== 'undefined' ? new TextEncoder() : { encode: (s = '') => Buffer?.from ? Buffer.from(s) : new Uint8Array([...s].map(c => c.charCodeAt(0))) }
const decoder = typeof TextDecoder !== 'undefined' ? new TextDecoder() : { decode: (b = []) => Buffer?.from ? Buffer.from(b).toString() : String.fromCharCode(...b) }

const statBuf = ptr(new Uint8Array(160))
const stat32 = new Uint32Array(statBuf.buffer)
const stat16 = new Uint16Array(statBuf.buffer)
const st = new BigUint64Array(statBuf.buffer)

const MODE_WORD = (core.arch === 'arm64' || (typeof lo !== 'undefined' && lo.arch && lo.arch() === 'arm64')) ? 4 : 6
const S_IFDIR = 0x4000
const S_IFREG = 0x8000
const S_IFMT = 0xf000

const _read_file = (filePath) => {
  if (typeof core.read_file === 'function') return core.read_file(filePath)
  if (typeof lo !== 'undefined' && typeof lo.read_file === 'function') return lo.read_file(filePath)
  throw new Error(`read_file not available`)
}

const _write_file = (filePath, data) => {
  if (typeof core.write_file === 'function') return core.write_file(filePath, data)
  if (typeof lo !== 'undefined' && typeof lo.write_file === 'function') return lo.write_file(filePath, data)
  throw new Error(`write_file not available`)
}

const winStatBuf = ptr(new Uint32Array(8))

export function existsSync(filePath) {
  if (!filePath) return false
  const osName = core.os || (typeof lo !== 'undefined' && lo.os && lo.os()) || 'win'
  if (osName === 'win' || osName === 'win32') {
    const win = get_win()
    if (win && win.getFileAttributes) {
      const attr = win.getFileAttributes(filePath)
      return attr !== -1 && attr !== undefined
    }
    if (win && win.getFileAttributesEx) {
      return win.getFileAttributesEx(filePath, winStatBuf.ptr) === true
    }
  }
  try {
    if (typeof core.stat === 'function') {
      return core.stat(filePath, statBuf.ptr) === 0
    }
    if (typeof core.isFile === 'function') {
      return core.isFile(filePath)
    }
    return (core.access && core.access(filePath, 0) === 0)
  } catch {
    return false
  }
}

export function statSync(filePath) {
  const osName = core.os || (typeof lo !== 'undefined' && lo.os && lo.os()) || 'win'
  if (osName === 'win' || osName === 'win32') {
    const win = get_win()
    if (win && win.getFileAttributesEx) {
      const ok = win.getFileAttributesEx(filePath, winStatBuf.ptr)
      if (!ok) {
        const err = new Error(`ENOENT: no such file or directory, stat '${filePath}'`)
        err.code = 'ENOENT'
        throw err
      }
      const raw = new Uint32Array(winStatBuf.buffer)
      const attr = raw[0]
      const size = raw[1] + (raw[2] * 4294967296)
      const isDirectory = (attr & 16) !== 0
      const isFile = !isDirectory
      return {
        size,
        mtimeMs: Date.now(),
        mtime: new Date(),
        isDirectory: () => isDirectory,
        isFile: () => isFile
      }
    }
  }
  if (typeof core.stat === 'function') {
    const r = core.stat(filePath, statBuf.ptr)
    if (r === 0) {
      let size = 0
      if (osName === 'mac' || osName === 'darwin') {
        size = Number(st[12])
      } else if (osName === 'win' || osName === 'win32') {
        size = stat32[5]
      } else {
        size = Number(st[6])
      }
      const mode = (osName === 'win' || osName === 'win32') ? stat16[3] : stat32[MODE_WORD]
      const isDirectory = (mode & S_IFMT) === (core.S_IFDIR || S_IFDIR)
      const isFile = (mode & S_IFMT) === (core.S_IFREG || S_IFREG)
      const mtimeMs = Date.now()
      return {
        size,
        mtimeMs,
        mtime: new Date(mtimeMs),
        isDirectory: () => isDirectory,
        isFile: () => isFile
      }
    }
  }
  const fd = core.open(filePath, core.O_RDONLY || 0)
  if (fd < 0) {
    const err = new Error(`ENOENT: no such file or directory, stat '${filePath}'`)
    err.code = 'ENOENT'
    throw err
  }
  const r = core.fstat(fd, statBuf.ptr)
  core.close(fd)
  if (r !== 0) {
    const err = new Error(`ENOENT: no such file or directory, stat '${filePath}'`)
    err.code = 'ENOENT'
    throw err
  }
  let size = 0
  if (osName === 'mac' || osName === 'darwin') {
    size = Number(st[12])
  } else if (osName === 'win' || osName === 'win32') {
    size = stat32[5]
  } else {
    size = Number(st[6])
  }
  const mode = (osName === 'win' || osName === 'win32') ? stat16[3] : stat32[MODE_WORD]
  const isDirectory = (mode & S_IFMT) === (core.S_IFDIR || S_IFDIR)
  const isFile = (mode & S_IFMT) === (core.S_IFREG || S_IFREG)
  const mtimeMs = Date.now()
  return {
    size,
    mtimeMs,
    mtime: new Date(mtimeMs),
    isDirectory: () => isDirectory,
    isFile: () => isFile
  }
}

export function utimesSync(filePath, atime, mtime) {
  const atimeMs = typeof atime === 'number' ? (atime < 1e11 ? atime * 1000 : atime) : (atime instanceof Date ? atime.getTime() : Date.now())
  const mtimeMs = typeof mtime === 'number' ? (mtime < 1e11 ? mtime * 1000 : mtime) : (mtime instanceof Date ? mtime.getTime() : Date.now())
  const osName = core.os || (typeof lo !== 'undefined' && lo.os && lo.os()) || 'win'
  if (osName === 'win' || osName === 'win32') {
    const win = get_win()
    if (win && win.setFileTime) {
      win.setFileTime(filePath, atimeMs, mtimeMs)
      return
    }
  }
}

export function openSync(filePath, flags = 'r', mode = 0o666) {
  let numFlags = core.O_RDONLY || 0
  if (flags === 'w') {
    numFlags = core.defaultWriteFlags || (core.O_WRONLY | core.O_CREAT | core.O_TRUNC)
  } else if (flags === 'a') {
    numFlags = (core.O_WRONLY || 1) | (core.O_CREAT || 0x0100) | (core._O_APPEND || 0x0008)
  } else if (flags === 'r+') {
    numFlags = core.O_RDWR || 2
  } else if (flags === 'w+') {
    numFlags = (core.O_RDWR || 2) | (core.O_CREAT || 0x0100) | (core.O_TRUNC || 0x0200)
  }
  const fd = core.open(filePath, numFlags, mode)
  if (fd < 0) {
    const err = new Error(`ENOENT: failed to open '${filePath}'`)
    err.code = 'ENOENT'
    throw err
  }
  return fd
}

export function closeSync(fd) {
  core.close(fd)
}

export function mkdirSync(dirPath, options = {}) {
  if (!dirPath) return
  dirPath = dirPath.replace(/\\/g, '/')
  const isRecursive = typeof options === 'boolean' ? options : !!options?.recursive
  const osName = core.os || (typeof lo !== 'undefined' && lo.os && lo.os()) || 'win'
  if (!isRecursive) {
    if (osName === 'win' || osName === 'win32') {
      const win = get_win()
      if (win && win.createDirectory) {
        win.createDirectory(dirPath)
        return dirPath
      }
    }
    if (core.mkdir) core.mkdir(dirPath, 0o777)
    return dirPath
  }
  const parts = dirPath.split('/').filter(Boolean)
  let cur = /^[a-zA-Z]:/.test(dirPath) ? parts.shift() : (dirPath.startsWith('/') ? '' : '.')
  for (const part of parts) {
    cur = `${cur}/${part}`
    if (existsSync(cur)) continue
    if (osName === 'win' || osName === 'win32') {
      const win = get_win()
      if (win && win.createDirectory) {
        win.createDirectory(cur)
        continue
      }
    }
    if (core.mkdir) core.mkdir(cur, 0o777)
  }
  return dirPath
}

export function appendFileSync(filePath, data, options = {}) {
  const u8 = typeof data === 'string' ? encoder.encode(data) : data
  if (existsSync(filePath)) {
    const existing = core.read_file(filePath)
    const combined = new Uint8Array(existing.length + u8.length)
    combined.set(existing, 0)
    combined.set(u8, existing.length)
    core.write_file(filePath, combined)
  } else {
    core.write_file(filePath, u8)
  }
}

export function rmSync(filePath, options = {}) {
  const force = !!options?.force
  const recursive = !!options?.recursive
  if (!existsSync(filePath)) {
    if (force) return
    const err = new Error(`ENOENT: no such file or directory, rm '${filePath}'`)
    err.code = 'ENOENT'
    throw err
  }
  const stat = statSync(filePath)
  const osName = core.os || (typeof lo !== 'undefined' && lo.os && lo.os()) || 'win'
  if (stat.isDirectory()) {
    if (!recursive) {
      const err = new Error(`EISDIR: is a directory, rm '${filePath}'`)
      err.code = 'EISDIR'
      throw err
    }
    const entries = readdirSync(filePath, { withFileTypes: true })
    for (const entry of entries) {
      const child = `${filePath}/${entry.name}`
      rmSync(child, { force: true, recursive: true })
    }
    if (osName === 'win' || osName === 'win32') {
      const win = get_win()
      if (win && win.removeDirectory) {
        win.removeDirectory(filePath)
        return
      }
    }
    if (core.rmdir) core.rmdir(filePath)
  } else {
    if (osName === 'win' || osName === 'win32') {
      const win = get_win()
      if (win && win.deleteFile) {
        win.deleteFile(filePath)
        return
      }
    }
    if (core.unlink) core.unlink(filePath)
  }
}

export function readFileSync(filePath, options) {
  const u8 = core.read_file(filePath)
  const encoding = typeof options === 'string' ? options : options?.encoding
  if (encoding === 'utf8' || encoding === 'utf-8') {
    return decoder.decode(u8)
  }
  return u8
}

export function writeFileSync(filePath, data, options) {
  const u8 = typeof data === 'string' ? encoder.encode(data) : data
  core.write_file(filePath, u8)
}

export function renameSync(oldPath, newPath) {
  const osName = core.os || (typeof lo !== 'undefined' && lo.os && lo.os()) || 'win'
  if (osName === 'win' || osName === 'win32') {
    const win = get_win()
    if (win && win.moveFile) {
      win.moveFile(oldPath, newPath)
      return
    }
  }
  if (core.rename) core.rename(oldPath, newPath)
}

export function copyFileSync(src, dest) {
  const osName = core.os || (typeof lo !== 'undefined' && lo.os && lo.os()) || 'win'
  if (osName === 'win' || osName === 'win32') {
    const win = get_win()
    if (win && win.copyFile) {
      win.copyFile(src, dest, false)
      return
    }
  }
  core.write_file(dest, core.read_file(src))
}

export function readdirSync(dirPath, options = {}) {
  const withFileTypes = !!options?.withFileTypes
  const osName = core.os || (typeof lo !== 'undefined' && lo.os && lo.os()) || 'win'
  if (osName === 'win' || osName === 'win32') {
    const win = get_win()
    if (win && win.readDirectory) {
      const raw = win.readDirectory(dirPath)
      if (withFileTypes) {
        return raw.map(e => ({
          name: e.name,
          isDirectory: () => e.isDirectory,
          isFile: () => !e.isDirectory
        }))
      }
      return raw.map(e => e.name)
    }
  }
  const results = []
  if (core.opendir && core.readdir) {
    const dir = core.opendir(dirPath)
    if (dir) {
      let ent = core.readdir(dir)
      while (ent) {
        const name = ent.name || ent
        if (name !== '.' && name !== '..') {
          results.push(name)
        }
        ent = core.readdir(dir)
      }
      core.closedir(dir)
    }
  }
  if (withFileTypes) {
    return results.map(name => {
      const isDir = existsSync(`${dirPath}/${name}`) && statSync(`${dirPath}/${name}`).isDirectory()
      return {
        name,
        isDirectory: () => isDir,
        isFile: () => !isDir
      }
    })
  }
  return results
}

const fs = {
  existsSync,
  statSync,
  utimesSync,
  openSync,
  closeSync,
  mkdirSync,
  appendFileSync,
  rmSync,
  readFileSync,
  writeFileSync,
  renameSync,
  copyFileSync,
  readdirSync
}

export default fs
