import { createRequire, register as nodeRegister } from 'node:module'
import { fileURLToPath } from 'node:url'
import path from 'node:path'

const require = createRequire(import.meta.url)

// CommonJS require('lo:...') hook
let Module
try {
  Module = require('node:module')
} catch { }

if (Module && Module._resolveFilename) {
  const origResolve = Module._resolveFilename
  Module._resolveFilename = function (request, parent, isMain, options) {
    if (typeof request === 'string' && request.startsWith('lo:')) {
      const name = request.slice(3)
      const loHome = process.env.B8G_HOME || process.cwd()
      const osExt = process.platform === 'win32' ? '.dll' : (process.platform === 'darwin' ? '.dylib' : '.so')
      const candidates = [
        path.join(process.cwd(), `lib/${name}/${name}${osExt}`),
        path.join(process.cwd(), `lib/${name}/${name}.node`),
        path.join(loHome, `lib/${name}/${name}${osExt}`),
        path.join(loHome, `lib/${name}/${name}.node`),
        path.join(process.cwd(), `${name}.node`),
        path.join(process.cwd(), `lib/${name}/${name}.js`)
      ]
      for (const cand of candidates) {
        try {
          if (require('node:fs').existsSync(cand)) return cand
        } catch { }
      }
    }
    return origResolve.call(this, request, parent, isMain, options)
  }
}

// ESM loader hook registration (Node 18.6+ / 20+)
try {
  if (typeof nodeRegister === 'function') {
    nodeRegister('./hooks.js', import.meta.url)
  }
} catch { }

export function resolve(specifier, context, nextResolve) {
  if (typeof specifier === 'string' && specifier.startsWith('lo:')) {
    return {
      shortCircuit: true,
      url: specifier
    }
  }
  return nextResolve(specifier, context)
}

export function load(url, context, nextLoad) {
  if (typeof url === 'string' && url.startsWith('lo:')) {
    const name = url.slice(3)
    return {
      format: 'module',
      source: `
        import { createRequire } from 'node:module';
        const require = createRequire(import.meta.url);
        let mod;
        try {
          mod = require('./lib/${name}/${name}.node');
        } catch {
          mod = globalThis.lo ? globalThis.lo.library('${name}') : {};
        }
        export default (mod && mod.${name}) || mod;
      `,
      shortCircuit: true
    }
  }
  return nextLoad(url, context)
}
