/**
 * @file module.js
 * @description Node.js-compatible module implementation for lo and awesome-os runtimes.
 */

function loadNativeNodeAddon(filename) {
  // 1. Try B8G host load-node-addon component
  try {
    const host = globalThis.host || globalThis.b8g || globalThis.lo
    const mod = host?.load?.('load_node_addon') || host?.library?.('load_node_addon')
    if (typeof mod?.loadNodeAddon === 'function') {
      return mod.loadNodeAddon(filename)
    }
    if (typeof mod?.load === 'function') {
      return mod.load(filename)
    }
  } catch {}

  // 2. Try process.dlopen fallback (e.g. running in Node host)
  if (typeof process !== 'undefined' && typeof process.dlopen === 'function') {
    const mod = { exports: {} }
    process.dlopen(mod, filename)
    return mod.exports
  }

  throw new Error(`[Module._extensions['.node']] No native addon loader available to load ${filename}`)
}

export class Module {
  constructor(id = '', parent = null) {
    this.id = id
    this.parent = parent
    this.exports = {}
    this.filename = id
    this.loaded = false
    this.children = []
  }
}

Module._extensions = {
  '.js': (module, filename) => {
    // default handler
  },
  '.json': (module, filename) => {
    // default handler
  },
  '.node': (module, filename) => {
    module.exports = loadNativeNodeAddon(filename)
    module.loaded = true
  }
}

export function createRequire(filename) {
  if (typeof globalThis.require === 'function') {
    const origRequire = globalThis.require
    const req = function require(id) {
      if (id.endsWith('.node')) {
        const resolved = Module._resolveFilename ? Module._resolveFilename(id, filename) : id
        const m = new Module(resolved)
        Module._extensions['.node'](m, resolved)
        return m.exports
      }
      return origRequire(id)
    }
    req.resolve = (id) => id
    req.extensions = Module._extensions
    req.cache = Module._cache
    return req
  }

  const req = function require(id) {
    if (id.endsWith('.node')) {
      const resolved = Module._resolveFilename ? Module._resolveFilename(id, filename) : id
      const m = new Module(resolved)
      Module._extensions['.node'](m, resolved)
      return m.exports
    }
    throw new Error(`require is not supported for ${id}`)
  }
  req.resolve = (id) => id
  req.extensions = Module._extensions
  req.cache = Module._cache
  return req
}

Module.createRequire = createRequire
Module._resolveFilename = (request) => request
Module._cache = {}

export default Module

