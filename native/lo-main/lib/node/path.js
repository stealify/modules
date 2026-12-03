import platform from '../../../platform.js';

const _p_sep = platform.isWin ? '\\' : '/'
const _p_delim = platform.isWin ? ';' : ':'

export const sep = _p_sep
export const delimiter = _p_delim

export function normalize(path) {
  if (!path) return ''
  path = path.replace(/\\/g, '/')
  const isAbs = path.startsWith('/') || /^[a-zA-Z]:\//.test(path)
  const prefix = /^[a-zA-Z]:\//.test(path) ? path.slice(0, 3) : (path.startsWith('/') ? '/' : '')
  const rest = prefix ? path.slice(prefix.length) : path
  const parts = rest.split('/')
  const resolved = []
  for (const part of parts) {
    if (!part || part === '.') continue
    if (part === '..') {
      if (resolved.length && resolved[resolved.length - 1] !== '..') {
        resolved.pop()
      } else if (!isAbs) {
        resolved.push('..')
      }
    } else {
      resolved.push(part)
    }
  }
  return prefix + resolved.join('/')
}

export function dirname(path) {
  if (!path) return '.'
  const p = path.replace(/\\/g, '/')
  const idx = p.lastIndexOf('/')
  if (idx < 0) return '.'
  if (idx === 0) return '/'
  if (/^[a-zA-Z]:\/$/.test(p.slice(0, 3)) && idx === 2) return p.slice(0, 3)
  return p.slice(0, idx)
}

export function basename(path, ext) {
  if (!path) return ''
  const p = path.replace(/\\/g, '/')
  let f = p.slice(p.lastIndexOf('/') + 1)
  if (ext && f.endsWith(ext)) f = f.slice(0, -ext.length)
  return f
}

export function extname(path) {
  if (!path) return ''
  const f = basename(path)
  const idx = f.lastIndexOf('.')
  if (idx <= 0) return ''
  return f.slice(idx)
}

export function isAbsolute(path) {
  if (!path) return false
  const osName = platform.os
  return path.charCodeAt(0) === 47 || ((osName === 'win' || osName === 'win32') && /^[a-zA-Z]:[\\/]/.test(path))
}

export function join(...segments) {
  const parts = []
  for (const seg of segments) {
    if (typeof seg === 'string' && seg.length > 0) {
      parts.push(seg)
    }
  }
  return normalize(parts.join('/'))
}

export function resolve(...segments) {
  let resolvedPath = ''
  let resolvedAbsolute = false

  for (let i = segments.length - 1; i >= -1 && !resolvedAbsolute; i--) {
    const path = i >= 0 ? segments[i] : (typeof lo !== 'undefined' && lo.getcwd ? lo.getcwd() : (globalThis.process?.cwd?.() || '.'))
    if (!path || typeof path !== 'string') continue
    resolvedPath = `${path}/${resolvedPath}`
    resolvedAbsolute = isAbsolute(path)
  }

  return normalize(resolvedPath)
}

export function relative(from, to) {
  from = resolve(from)
  to = resolve(to)
  if (from === to) return ''

  const fromParts = from.split('/').filter(Boolean)
  const toParts = to.split('/').filter(Boolean)

  let common = 0
  while (common < fromParts.length && common < toParts.length && fromParts[common] === toParts[common]) {
    common++
  }

  const ups = fromParts.length - common
  const rel = []
  for (let i = 0; i < ups; i++) rel.push('..')
  for (let i = common; i < toParts.length; i++) rel.push(toParts[i])

  return rel.join('/')
}

export function parse(path) {
  const p = normalize(path)
  const dir = dirname(p)
  const base = basename(p)
  const ext = extname(p)
  const name = base.slice(0, base.length - ext.length)
  let root = ''
  if (/^[a-zA-Z]:\//.test(p)) {
    root = p.slice(0, 3)
  } else if (p.startsWith('/')) {
    root = '/'
  }
  return { root, dir, base, ext, name }
}

export function format(pathObj) {
  const { dir, root, base, name, ext } = pathObj
  const b = base || `${name || ''}${ext || ''}`
  if (!dir) return b
  if (dir === root) return `${dir}${b}`
  return `${dir}/${b}`
}

const posix = {
  sep: '/',
  delimiter: ':',
  normalize,
  join,
  resolve,
  isAbsolute(p) { return Boolean(p && p.startsWith('/')) },
  basename,
  dirname,
  extname,
  parse,
  format
}

const win32 = {
  sep: '\\',
  delimiter: ';',
  normalize(p) { return normalize(p).replace(/\//g, '\\') },
  join(...args) { return join(...args).replace(/\//g, '\\') },
  resolve(...args) { return resolve(...args).replace(/\//g, '\\') },
  isAbsolute,
  basename,
  dirname(p) { return dirname(p).replace(/\//g, '\\') },
  extname,
  parse,
  format
}

export { posix, win32 }

const path = {
  sep,
  delimiter,
  normalize,
  join,
  resolve,
  isAbsolute,
  basename,
  dirname,
  extname,
  relative,
  parse,
  format,
  posix,
  win32
}

export default path
