// Unified JavaScript Main Entrypoint & Runtime Dispatcher (B8G / Component Host)

// 0. Harmonize namespaces: b8g, component, lo
const host = globalThis.b8g || globalThis.component || globalThis.lo
if (host) {
  globalThis.b8g = host
  globalThis.component = host
  globalThis.lo = host
}

// 1. Ensure fundamental polyfills and standard output
const formatArg = (a) => {
  if (typeof a === 'string') return a
  if (typeof a === 'object' && a !== null) {
    try {
      return JSON.stringify(a, null, 2)
    } catch {
      return String(a)
    }
  }
  return String(a)
}

const printLine = (msg) => {
  const h = globalThis.b8g || globalThis.component || globalThis.lo
  if (h && typeof h.print === 'function') {
    h.print(msg + '\n')
  } else if (typeof print === 'function') {
    print(msg)
  }
}

globalThis.print = printLine
globalThis.console = {
  log: (...args) => printLine(args.map(formatArg).join(' ')),
  error: (...args) => printLine(args.map(formatArg).join(' ')),
  warn: (...args) => printLine(args.map(formatArg).join(' ')),
  info: (...args) => printLine(args.map(formatArg).join(' ')),
  dir: (...args) => printLine(args.map(formatArg).join(' '))
}

globalThis.onUnhandledRejection = (err) => {
  printLine(`Unhandled Promise Rejection: ${err?.stack || err?.message || err}`)
}

if (typeof globalThis.TextEncoder === 'undefined' && typeof lo !== 'undefined' && lo.utf8Encode) {
  globalThis.TextEncoder = class TextEncoder {
    encode(str = '') {
      return lo.utf8Encode(str)
    }
  }
}

if (typeof globalThis.TextDecoder === 'undefined' && typeof lo !== 'undefined' && lo.utf8Decode) {
  globalThis.TextDecoder = class TextDecoder {
    decode(u8) {
      if (!u8) return ''
      const ptr = u8.ptr || (lo.getAddress ? lo.getAddress(u8) : 0)
      return lo.utf8Decode(ptr, u8.length)
    }
  }
}

if (typeof globalThis.platform === 'undefined') {
  if (typeof lo !== 'undefined' && lo.platform) {
    globalThis.platform = lo.platform
  } else if (typeof lo !== 'undefined' && lo.core) {
    globalThis.platform = lo.core
    lo.platform = lo.core
  }
}

// 2. Banner and Help Documentation
function showUsage() {
  const arch = (typeof lo !== 'undefined' && lo.arch) ? lo.arch() : process.arch
  const os = (typeof lo !== 'undefined' && lo.os) ? lo.os() : process.platform
  console.log(`
===================================================================
  Awesome OS Runtime & Component Host (lo-main v0.1.0)
  Platform: ${os} | Arch: ${arch}
===================================================================

Usage:
  lo-runtime-build [options] [command|file.js] [--] [arguments]

Commands:
  eval <expr>             Evaluate JavaScript expression and print result
  --eval=<expr>, -e       Alias for eval
  build [components...]   Invoke awesome-os-component composition engine
  repl                    Start interactive REPL session
  --help, -h              Display this help information
  --version, -v           Display runtime version

Examples:
  lo-runtime-build eval "1 + 1"
  lo-runtime-build --eval="console.log('Hello from Awesome OS')"
  lo-runtime-build script.js
`)
}

// 3. Execution Dispatcher
async function runMain() {
  const hostObj = globalThis.b8g || globalThis.component || globalThis.lo
  const args = hostObj?.args || (typeof process !== 'undefined' && process.argv ? process.argv.slice(1) : [])

  if (!args || args.length <= 1) {
    showUsage()
    return 0
  }

  const firstArg = args[1]

  // Version flag
  if (firstArg === '--version' || firstArg === '-v') {
    const ver = (typeof lo !== 'undefined' && lo.version && lo.version.lo) ? lo.version.lo : '0.1.0'
    console.log(ver)
    return 0
  }

  // Help flag
  if (firstArg === '--help' || firstArg === '-h') {
    showUsage()
    return 0
  }

  // Direct Eval Mode
  if (firstArg === 'eval' || firstArg === '--eval' || firstArg === '-e' || firstArg.startsWith('--eval=')) {
    let expr = ''
    if (firstArg.startsWith('--eval=')) {
      expr = firstArg.slice(7)
    } else if (firstArg === 'eval') {
      expr = args.slice(2).join(' ')
    } else {
      expr = args[2] || ''
    }

    try {
      let fn
      try {
        fn = new Function('lo', 'require', 'console', `return (${expr});`)
      } catch {
        fn = new Function('lo', 'require', 'console', `${expr}`)
      }
      const res = fn(typeof lo !== 'undefined' ? lo : {}, globalThis.require, console)
      if (res !== undefined) {
        console.log(res)
      }
      return 0
    } catch (err) {
      console.error(`Eval Error: ${err.message}\n${err.stack || ''}`)
      return 1
    }
  }

  // Component Builder Mode
  if (firstArg === 'build') {
    try {
      console.log('[lo-main] Invoking awesome-os-component builder...')
      const builderMod = (typeof require !== 'undefined')
        ? require('../awesome-os-component/index.js')
        : await import('../awesome-os-component/index.js')
      const Builder = builderMod.ComponentBuilder || builderMod.default?.ComponentBuilder
      if (Builder) {
        const b = new Builder()
        const comps = args.slice(2)
        if (comps.length > 0) {
          for (const c of comps) {
            await b.buildComponent(c)
          }
        } else {
          await b.linkRuntime()
        }
      }
      return 0
    } catch (err) {
      console.error(`Build Error: ${err.message}\n${err.stack || ''}`)
      return 1
    }
  }

  // REPL Mode
  if (firstArg === 'repl') {
    try {
      if (typeof require !== 'undefined') {
        const repl = require('lo::repl.js')
        return repl.repl()
      }
    } catch (err) {
      console.error(`Failed to launch REPL: ${err.message}`)
      return 1
    }
  }

  // Script File Execution Mode
  const scriptPath = firstArg
  const scriptArgs = args.slice(2)

  try {
    let mod = null
    if (typeof require !== 'undefined') {
      try {
        mod = require(scriptPath)
      } catch {
        // Fall back to relative path
        mod = require(`./${scriptPath}`)
      }
    } else {
      try {
        mod = await import(scriptPath)
      } catch {
        mod = await import(`./${scriptPath}`)
      }
    }

    if (mod) {
      const { main, default: def } = mod
      let exitCode = 0
      if (typeof main === 'function') {
        const result = main(...scriptArgs)
        if (result && typeof result.then === 'function') {
          exitCode = await result
        }
      } else if (typeof def === 'function') {
        const result = def(...scriptArgs)
        if (result && typeof result.then === 'function') {
          exitCode = await result
        }
      }
      return typeof exitCode === 'number' ? exitCode : 0
    }
  } catch (err) {
    console.error(`Script Execution Error (${scriptPath}): ${err.message}\n${err.stack || ''}`)
    return 1
  }

  return 0
}

// MARK: 4. Automatically boot when running under native B8G, Component, or Host
if (globalThis.b8g || globalThis.component || globalThis.lo) {
  try {
    const res = runMain()
    if (res && typeof res.then === 'function') {
      res.catch((err) => {
        console.error(err)
        const exitFn = globalThis.component?.exit || globalThis.lo?.exit
        if (typeof exitFn !== 'undefined') exitFn(1)
      })
    }
  } catch (err) {
    console.error(`Fatal Runtime Error: ${err.message}`)
    const exitFn = globalThis.component?.exit || globalThis.lo?.exit
    if (typeof exitFn !== 'undefined') exitFn(1)
  }
}

export { runMain, showUsage }
