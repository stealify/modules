/**
 * @file packages/@awesome-os/b8g/lib/fs/fs.mts
 * @description Native POSIX/Win32 filesystem abstractions with capability injection.
 */

export type FsCapabilities = {
  platform?: any
  readMemory?: (ptr: any, len: number) => Uint8Array
  utf8Decode?: (ptr: any, len: number) => string
  ptr?: (b: any) => any
  assert?: (cond: any, msg?: string) => void
}

export function createFs(caps: FsCapabilities = {}) {
  const host: any = (typeof globalThis !== 'undefined' && ((globalThis as any).host || (globalThis as any).component || (globalThis as any).b8g || (globalThis as any).lo)) || {}
  const assert = caps.assert || host.assert || console.assert
  const readMemory = caps.readMemory || host.readMemory || host.read_memory
  const utf8Decode = caps.utf8Decode || host.utf8Decode || host.utf8_decode
  const ptr = caps.ptr || host.ptr || ((x: any) => x)
  const platformModule = caps.platform || (typeof (globalThis as any).platform !== 'undefined' ? (globalThis as any).platform : (host.platform || host.core || {}))
  const {
    closedir, unlink, rmdir, open, fstat, close, access, mkdir, strnlen, os,
    F_OK = 0, O_RDONLY = 0, S_IFMT = 0o170000, S_IFDIR = 0o040000, S_IFREG = 0o100000,
    S_IRWXU = 0o0700, S_IRWXG = 0o0070, NAME_MAX = 255,
    O_WRONLY = 1, O_CREAT = 64, O_TRUNC = 512, S_IRUSR = 0o0400, S_IWUSR = 0o0200, S_IRGRP = 0o0040, S_IROTH = 0o0004,
    DT_DIR = 4, DT_CHR = 2, DT_REG = 8, DT_FIFO = 1, DT_LNK = 10, DT_BLK = 6, opendir, readdir
  } = platformModule
  const core = platformModule

  const u8 = ptr(new Uint8Array(21))
  const dir_view = new DataView(u8.buffer)
  const stat = ptr(new Uint8Array(160))
  const stat32 = new Uint32Array(stat.buffer)
  const st = new BigUint64Array(stat.buffer)

  let MODE_WORD = 6
  if (core.os === 'linux' && core.arch === 'arm64') {
    MODE_WORD = 4
  } else if (core.os === 'mac') {
    MODE_WORD = 1
  }

  const write_flags = O_WRONLY | O_CREAT | O_TRUNC
  const write_mode = S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH
  const read_flags = O_RDONLY
  const dir_flags = S_IRWXU | S_IRWXG | S_IROTH

  const default_options = { recursive: true }

  function checkMode(val: number, mode: number): boolean {
    return (val & S_IFMT) === mode
  }

  function file_size_fd(fd: number): number {
    if (!fstat) return 0
    assert(fstat(fd, stat.ptr) === 0)
    let size = 0
    if (core.os === 'mac') {
      size = Number(st[12])
    } else {
      size = Number(st[6])
    }
    return size
  }

  function file_mode_fd(fd: number): number {
    if (!fstat) return 0
    assert(fstat(fd, stat.ptr) === 0)
    return stat32[MODE_WORD]
  }

  function file_size(path: string): number {
    if (!open || !close) return 0
    const fd = open(path, O_RDONLY)
    if (fd < 0) return fd
    const size = file_size_fd(fd)
    close(fd)
    return size
  }

  function file_stat(path: string): BigUint64Array | null {
    if (!open || !close || !fstat) return null
    const fd = open(path, O_RDONLY)
    if (fd < 0) return null
    assert(fstat(fd, stat.ptr) === 0)
    close(fd)
    return st
  }

  function is_file(path: string): boolean {
    if (!open || !close || !fstat) return false
    const fd = open(path, O_RDONLY)
    if (fd < 0) return false
    assert(fstat(fd, stat.ptr) === 0)
    close(fd)
    return checkMode(stat32[MODE_WORD], S_IFREG)
  }

  function is_dir(path: string): boolean {
    if (!open || !close || !fstat) return false
    const fd = open(path, O_RDONLY)
    if (fd < 0) return false
    assert(fstat(fd, stat.ptr) === 0)
    close(fd)
    return checkMode(stat32[MODE_WORD], S_IFDIR)
  }

  function mkdir_all_safe(path: string, mode = dir_flags): number {
    return mkdir_all(path, mode)
  }

  function mkdir_all(path: string, mode = dir_flags): number {
    if (!mkdir || !access) return 0
    if (access(path, F_OK) === 0) return 0
    const parts = path.split('/').filter(Boolean)
    let sub = ''
    if (path[0] === '/') sub = '/'
    for (const part of parts) {
      sub = `${sub}${part}/`
      if (access(sub, F_OK) === 0) continue
      const rc = mkdir(sub, mode)
      if (rc !== 0) return rc
    }
    return 0
  }

  const entries: any[] = []

  function readdir_sync(path: string): any[] {
    if (!opendir || !readdir || !closedir) return []
    const dir = opendir(path)
    if (!dir) return []
    entries.length = 0
    let next = readdir(dir)
    while (next) {
      const entry = read_entry(next)
      if (!(entry.name === '..' || entry.name === '.')) {
        entries.push(entry)
      }
      next = readdir(dir)
    }
    assert(closedir(dir) === 0)
    return entries
  }

  function read_entry(dir: any): { name: string; d_type: number; ino?: number } {
    if (!readMemory) return { name: '', d_type: 0 }
    if (core.os === 'mac') {
      const u8 = readMemory(dir, 21)
      const name = utf8Decode(dir + 21, strnlen(dir + 21, 256))
      return {
        ino: dir_view.getUint32(0, true),
        name,
        d_type: u8[20]
      }
    }
    const u8 = readMemory(dir, 19)
    const name = utf8Decode(dir + 19, strnlen(dir + 19, NAME_MAX))
    return {
      ino: Number(dir_view.getBigUint64(0, true)),
      d_type: u8[18],
      name
    }
  }

  function rm_dir(path: string): string[] {
    if (!opendir || !readdir || !closedir) return []
    const dir = opendir(path)
    if (!dir) return []
    let next = readdir(dir)
    let directories: string[] = []
    while (next) {
      const entry = read_entry(next)
      if (!(entry.name === '..' || entry.name === '.')) {
        const entry_path = `${path}/${entry.name}`
        if (entry.d_type === 4) {
          directories.push(entry_path)
          directories = directories.concat(rm_dir(entry_path))
        } else if (entry.d_type === 8) {
          assert(unlink(entry_path) === 0)
        }
      }
      next = readdir(dir)
    }
    assert(closedir(dir) === 0)
    return directories
  }

  function str_compare(a: string, b: string): number {
    return a < b ? 1 : (a === b ? 0 : -1)
  }

  function rmdir_all(path: string): void {
    if (!is_dir(path)) return
    const dirs = rm_dir(path).sort(str_compare)
    for (const dir_path of dirs) {
      assert(rmdir(dir_path) === 0)
    }
    assert(rmdir(path) === 0)
  }

  const isDir = is_dir
  const isFile = is_file
  const mkDirAll = mkdir_all
  const rmDirAll = rmdir_all
  const mkDirAllSafe = mkdir_all_safe
  const readEntry = read_entry

  return {
    write_flags,
    read_flags,
    write_mode,
    dir_flags,
    is_dir,
    is_file,
    mkdir_all,
    rmdir_all,
    mkdir_all_safe,
    file_size,
    readdir_sync,
    read_entry,
    file_size_fd,
    file_mode_fd,
    file_stat,
    mkDirAll,
    rmDirAll,
    isFile,
    isDir,
    readEntry,
    mkDirAllSafe
  }
}

export const defaultFs = createFs()
export const {
  write_flags,
  read_flags,
  write_mode,
  dir_flags,
  is_dir,
  is_file,
  mkdir_all,
  rmdir_all,
  mkdir_all_safe,
  file_size,
  readdir_sync,
  read_entry,
  file_size_fd,
  file_mode_fd,
  file_stat,
  mkDirAll,
  rmDirAll,
  isFile,
  isDir,
  readEntry,
  mkDirAllSafe
} = defaultFs

export default defaultFs
