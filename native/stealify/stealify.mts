/**
 * @file packages/@awesome-os/b8g/lib/stealify/stealify.mts
 * @description StealifyLang: High-Speed Pre-Computed Project Entity Index, Zero-AST
 * Module Scanner, Specifier Resolver, and Loader Pipeline for Awesome OS B8G.
 *
 * Implements:
 * 1. O(1) Memory-Mapped Module Indexing & Dependency Graph Discovery
 * 2. Universal ABI Semantic Early Cut-off (Interface Hashing)
 * 3. Fast Specifier Resolution for COMPONENT::, node:, and ESM relative paths
 * 4. V8 Embedder Module Callback Bridge (host.setModuleCallbacks)
 * 5. Import Attributes & Custom Loader Pipelines (with { loader: "..." })
 */

export type ModuleImportExport = {
  type: "import" | "export" | "dynamic-import"
  specifier: string
  raw: string
  line: number
  attributes?: Record<string, string>
}

export type ExportSymbol = {
  name: string
  localName?: string
  isTypeOnly?: boolean
  isDefault?: boolean
  isStar?: boolean
  sourceModule?: string
  attributes?: Record<string, string>
  line: number
}

export type ImportSymbol = {
  name: string
  localName: string
  isTypeOnly?: boolean
  sourceModule: string
  attributes?: Record<string, string>
  line: number
}

export type ModuleSymbolTree = {
  exports: Map<string, ExportSymbol>
  imports: ImportSymbol[]
  starReexports: ExportSymbol[]
  dynamicImports: Array<{ specifier: string; attributes?: Record<string, string>; line: number }>
  interfaceHash?: string
}

export type ProjectModuleEntity = {
  filePath: string
  canonicalPath: string
  extension: string
  specifiers: ModuleImportExport[]
  symbolTree: ModuleSymbolTree
  resolvedMap: Map<string, string>
  contentHash?: string
  interfaceHash?: string
}

export type StealifyProjectIndex = {
  rootDir: string
  modules: Map<string, ProjectModuleEntity>
  knownFiles: Set<string>
  knownDirectories: Set<string>
  resolveSpecifier(containingFile: string, specifier: string): string | undefined
  getSymbolTree(filePath: string): ModuleSymbolTree | undefined
  fileExists(path: string): boolean
  directoryExists(path: string): boolean
  computeInterfaceHash(sourceCode: string): string
  hasInterfaceChanged(filePath: string, newSourceCode: string): boolean
  updateModule(filePath: string, newSourceCode: string): { interfaceChanged: boolean; contentChanged: boolean }
}

export interface StealifyIoCapability {
  readFile(path: string): Uint8Array | null
  readTextFile?(path: string): string | null
  writeFile?(path: string, data: Uint8Array | string): void
  fileExists?(path: string): boolean
  stat?(path: string): { isFile: boolean; isDirectory: boolean; size?: number } | null
}

export type StealifyCapabilities = {
  io?: StealifyIoCapability
  host?: any
  readFile?: (path: string) => Uint8Array | null
  readTextFile?: (path: string) => string | null
  stripTypes?: (source: string) => string
  loadModule?: (source: string, path: string) => any
  evaluateModule?: (identity: number) => any
  builtin?: (name: string) => string | null
  token?: unknown
}

// -----------------------------------------------------------------------------
// Fast String Hashing & Normalization
// -----------------------------------------------------------------------------

export function fastHash(str: string): string {
  let h = 0x811c9dc5
  for (let i = 0; i < str.length; i++) {
    h ^= str.charCodeAt(i)
    h = Math.imul(h, 0x01000193)
  }
  return (h >>> 0).toString(36)
}

export function normalizeCanonicalPath(p: string): string {
  return p.replace(/\\/g, "/").toLowerCase()
}

function computeLineNumber(text: string, index: number): number {
  let line = 1
  for (let i = 0; i < index; i++) {
    if (text.charCodeAt(i) === 10) line++
  }
  return line
}

// -----------------------------------------------------------------------------
// Zero-AST Specifier & Symbol Extraction
// -----------------------------------------------------------------------------

function parseAttributes(raw: string): Record<string, string> | undefined {
  const match = raw.match(/\b(?:with|assert)\s*:\s*\{([^}]*)\}/) || raw.match(/\b(?:with|assert)\s*\{([^}]*)\}/)
  if (!match) return undefined
  const entries: Record<string, string> = {}
  const pairs = match[1].split(",")
  for (const pair of pairs) {
    const p = pair.trim()
    if (!p) continue
    const kv = p.split(":")
    if (kv.length === 2) {
      const k = kv[0].trim().replace(/^['"]|['"]$/g, "")
      const v = kv[1].trim().replace(/^['"]|['"]$/g, "")
      if (k) entries[k] = v
    }
  }
  return Object.keys(entries).length > 0 ? entries : undefined
}

const ES_IMPORT_EXPORT_REGEX = /\b(?:import|export)\s+(?:[^"'\n]*?\s+from\s+)?["']([^"']+)["'](?:\s*(?:with|assert)\s*\{[^}]*\})?|\bimport\s*\(\s*["']([^"']+)["'](?:\s*,\s*\{[^}]*\})?\s*\)|@import\s+(?:url\s*\(\s*["']?([^"')]+)["']?\s*\)|["']([^"']+)["'])/g

export function extractModuleSpecifiers(sourceCode: string): ModuleImportExport[] {
  const records: ModuleImportExport[] = []
  let match: RegExpExecArray | null

  ES_IMPORT_EXPORT_REGEX.lastIndex = 0

  while ((match = ES_IMPORT_EXPORT_REGEX.exec(sourceCode)) !== null) {
    const specifier = match[1] || match[2] || match[3] || match[4]
    if (!specifier) continue

    const rawMatch = match[0]
    let type: ModuleImportExport["type"] = "import"

    if (rawMatch.startsWith("export")) {
      type = "export"
    } else if (rawMatch.startsWith("import(") || rawMatch.includes("import(")) {
      type = "dynamic-import"
    } else if (rawMatch.startsWith("@import")) {
      type = "import"
    }

    records.push({
      type,
      specifier,
      raw: rawMatch,
      line: computeLineNumber(sourceCode, match.index),
      attributes: parseAttributes(rawMatch),
    })
  }

  return records
}

export function extractModuleSymbols(sourceCode: string): ModuleSymbolTree {
  const symbolTree: ModuleSymbolTree = {
    exports: new Map(),
    imports: [],
    starReexports: [],
    dynamicImports: [],
  }

  const lines = sourceCode.split(/\r?\n/)

  for (let lineIdx = 0; lineIdx < lines.length; lineIdx++) {
    const line = lines[lineIdx].trim()
    const lineNum = lineIdx + 1
    if (!line || line.startsWith("//") || line.startsWith("/*") || line.startsWith("*")) continue

    // 1. Dynamic import: import("./specifier", { with: { ... } })
    const dynMatch = line.match(/\bimport\s*\(\s*["']([^"']+)["']/)
    if (dynMatch) {
      symbolTree.dynamicImports.push({
        specifier: dynMatch[1],
        attributes: parseAttributes(line),
        line: lineNum,
      })
    }

    // 2. Export statements
    if (line.startsWith("export ") || line === "export default") {
      const attrs = parseAttributes(line)

      // 2.a Export Default
      if (/^export\s+default\b/.test(line)) {
        symbolTree.exports.set("default", {
          name: "default",
          isDefault: true,
          attributes: attrs,
          line: lineNum,
        })
        continue
      }

      // 2.b Star Re-export: export * as ns from '...' or export * from '...'
      const starMatch = line.match(/^export\s+\*\s*(?:as\s+([a-zA-Z0-9_$]+)\s+)?from\s*["']([^"']+)["']/)
      if (starMatch) {
        const asNs = starMatch[1]
        const sourceModule = starMatch[2]
        const exp: ExportSymbol = {
          name: asNs || "*",
          isStar: true,
          sourceModule,
          attributes: attrs,
          line: lineNum,
        }
        if (asNs) {
          symbolTree.exports.set(asNs, exp)
        } else {
          symbolTree.starReexports.push(exp)
        }
        continue
      }

      // 2.c Named declarations: export [async] function name, export class Name, export const/let/var/type/interface name
      const declMatch = line.match(/^export\s+(?:declare\s+)?(?:async\s+)?(function\*?|class|const|let|var|type|interface)\s+([a-zA-Z0-9_$]+)/)
      if (declMatch) {
        const kind = declMatch[1]
        const name = declMatch[2]
        const isTypeOnly = kind === "type" || kind === "interface"
        symbolTree.exports.set(name, {
          name,
          isTypeOnly,
          attributes: attrs,
          line: lineNum,
        })
        continue
      }

      // 2.d Re-export block: export { a, b as c } from '...'
      const reexportMatch = line.match(/^export\s+(type\s+)?\{([^}]+)\}\s*from\s*["']([^"']+)["']/)
      if (reexportMatch) {
        const isTypeBlock = !!reexportMatch[1]
        const rawNames = reexportMatch[2].split(",")
        const sourceModule = reexportMatch[3]

        for (const item of rawNames) {
          const trimmed = item.trim()
          if (!trimmed) continue
          const isItemType = trimmed.startsWith("type ")
          const cleanItem = isItemType ? trimmed.slice(5).trim() : trimmed
          const aliasParts = cleanItem.split(/\s+as\s+/)
          const localName = aliasParts[0].trim()
          const exportName = (aliasParts[1] || localName).trim()

          symbolTree.exports.set(exportName, {
            name: exportName,
            localName,
            sourceModule,
            isTypeOnly: isTypeBlock || isItemType,
            attributes: attrs,
            line: lineNum,
          })
        }
        continue
      }

      // 2.e Export list without from: export { a, b as c };
      const localExportMatch = line.match(/^export\s+(type\s+)?\{([^}]+)\}\s*;?$/)
      if (localExportMatch) {
        const isTypeBlock = !!localExportMatch[1]
        const rawNames = localExportMatch[2].split(",")

        for (const item of rawNames) {
          const trimmed = item.trim()
          if (!trimmed) continue
          const isItemType = trimmed.startsWith("type ")
          const cleanItem = isItemType ? trimmed.slice(5).trim() : trimmed
          const aliasParts = cleanItem.split(/\s+as\s+/)
          const localName = aliasParts[0].trim()
          const exportName = (aliasParts[1] || localName).trim()

          symbolTree.exports.set(exportName, {
            name: exportName,
            localName,
            isTypeOnly: isTypeBlock || isItemType,
            attributes: attrs,
            line: lineNum,
          })
        }
        continue
      }
    }

    // 3. Import statements
    if (line.startsWith("import ") || line.startsWith("import{")) {
      const attrs = parseAttributes(line)

      // 3.a Namespace import: import * as ns from '...'
      const nsMatch = line.match(/^import\s+(type\s+)?\*\s+as\s+([a-zA-Z0-9_$]+)\s+from\s*["']([^"']+)["']/)
      if (nsMatch) {
        symbolTree.imports.push({
          name: "*",
          localName: nsMatch[2],
          sourceModule: nsMatch[3],
          isTypeOnly: !!nsMatch[1],
          attributes: attrs,
          line: lineNum,
        })
        continue
      }

      // 3.b Default import: import Foo from '...'
      const defMatch = line.match(/^import\s+(type\s+)?([a-zA-Z0-9_$]+)\s+from\s*["']([^"']+)["']/)
      if (defMatch) {
        symbolTree.imports.push({
          name: "default",
          localName: defMatch[2],
          sourceModule: defMatch[3],
          isTypeOnly: !!defMatch[1],
          attributes: attrs,
          line: lineNum,
        })
        continue
      }

      // 3.c Named imports: import { a, b as c } from '...'
      const namedMatch = line.match(/^import\s+(type\s+)?(?:([a-zA-Z0-9_$]+)\s*,\s*)?\{([^}]+)\}\s*from\s*["']([^"']+)["']/)
      if (namedMatch) {
        const isTypeBlock = !!namedMatch[1]
        const defImport = namedMatch[2]
        const rawNames = namedMatch[3].split(",")
        const sourceModule = namedMatch[4]

        if (defImport) {
          symbolTree.imports.push({
            name: "default",
            localName: defImport,
            sourceModule,
            isTypeOnly: isTypeBlock,
            attributes: attrs,
            line: lineNum,
          })
        }

        for (const item of rawNames) {
          const trimmed = item.trim()
          if (!trimmed) continue
          const isItemType = trimmed.startsWith("type ")
          const cleanItem = isItemType ? trimmed.slice(5).trim() : trimmed
          const aliasParts = cleanItem.split(/\s+as\s+/)
          const importedName = aliasParts[0].trim()
          const localName = (aliasParts[1] || importedName).trim()

          symbolTree.imports.push({
            name: importedName,
            localName,
            sourceModule,
            isTypeOnly: isTypeBlock || isItemType,
            attributes: attrs,
            line: lineNum,
          })
        }
        continue
      }

      // 3.d Bare / side-effect imports: import './style.css';
      const bareImportMatch = line.match(/^import\s*["']([^"']+)["']/)
      if (bareImportMatch) {
        const sourceModule = bareImportMatch[1]
        symbolTree.imports.push({
          name: "*",
          localName: "",
          sourceModule,
          attributes: attrs,
          line: lineNum,
        })
        continue
      }
    }
  }

  return symbolTree
}

export function computeInterfaceHash(sourceCode: string): string {
  const tree = extractModuleSymbols(sourceCode)
  const elements: string[] = []

  const sortedExportNames = Array.from(tree.exports.keys()).sort()
  for (const name of sortedExportNames) {
    const exp: any = tree.exports.get(name)
    if (!exp) continue
    elements.push(
      `exp:${exp.name}|${exp.isDefault ? 1 : 0}|${exp.isTypeOnly ? 1 : 0}|${exp.localName || ''}|${exp.sourceModule || ''}`
    )
  }

  for (const star of tree.starReexports) {
    elements.push(`star:${star.sourceModule || ''}`)
  }

  return fastHash(elements.join(";"))
}

// -----------------------------------------------------------------------------
// Pre-Computed Project Index
// -----------------------------------------------------------------------------

export function createStealifyProjectIndex(
  rootDir: string,
  files: Array<{ path: string; content?: string }>
): StealifyProjectIndex {
  const canonicalRoot = normalizeCanonicalPath(rootDir)
  const modules: Map<string, ProjectModuleEntity> = new Map()
  const knownFiles: Set<string> = new Set()
  const knownDirectories: Set<string> = new Set()

  function registerDirectories(filePath: string) {
    let current = filePath
    while (true) {
      const slashIdx = current.lastIndexOf("/")
      if (slashIdx === -1) break
      current = current.substring(0, slashIdx)
      if (!current || knownDirectories.has(current)) break
      knownDirectories.add(current)
    }
  }

  for (const file of files) {
    const canonical = normalizeCanonicalPath(file.path)
    knownFiles.add(canonical)
    registerDirectories(canonical)

    const extMatch = canonical.match(/\.[^./\\]+$/)
    const extension = extMatch ? extMatch[0] : ""
    const specifiers = file.content ? extractModuleSpecifiers(file.content) : []
    const symbolTree: ModuleSymbolTree = file.content ? extractModuleSymbols(file.content) : {
      exports: new Map(),
      imports: [],
      starReexports: [],
      dynamicImports: [],
    }
    const contentHash = file.content ? fastHash(file.content) : undefined
    const ifaceHash = file.content ? computeInterfaceHash(file.content) : undefined
    symbolTree.interfaceHash = ifaceHash

    modules.set(canonical, {
      filePath: file.path,
      canonicalPath: canonical,
      extension,
      specifiers,
      symbolTree,
      resolvedMap: new Map(),
      contentHash,
      interfaceHash: ifaceHash,
    })
  }

  function resolveSpecifier(containingFile: string, specifier: string): string | undefined {
    const containingCanonical = normalizeCanonicalPath(containingFile)
    const mod = modules.get(containingCanonical)
    if (mod && mod.resolvedMap.has(specifier)) {
      return mod.resolvedMap.get(specifier)
    }

    if (specifier.startsWith("./") || specifier.startsWith("../")) {
      const dir = containingCanonical.substring(0, containingCanonical.lastIndexOf("/"))
      const segments = (dir + "/" + specifier).split("/")
      const resolvedSegments: string[] = []
      for (const seg of segments) {
        if (!seg || seg === ".") continue
        if (seg === "..") {
          resolvedSegments.pop()
        } else {
          resolvedSegments.push(seg)
        }
      }
      const basePath = (containingCanonical.startsWith("/") ? "/" : "") + resolvedSegments.join("/")

      if (knownFiles.has(basePath)) {
        mod?.resolvedMap.set(specifier, basePath)
        return basePath
      }

      const candidates = [
        basePath + ".mts",
        basePath + ".ts",
        basePath + ".tsx",
        basePath + ".d.mts",
        basePath + ".d.ts",
        basePath + ".js",
        basePath + ".mjs",
        basePath + "/index.mts",
        basePath + "/index.ts",
        basePath + "/index.js",
      ]

      for (const cand of candidates) {
        if (knownFiles.has(cand)) {
          mod?.resolvedMap.set(specifier, cand)
          return cand
        }
      }

      if (basePath.endsWith(".js")) {
        const tsCand = basePath.slice(0, -3) + ".ts"
        if (knownFiles.has(tsCand)) {
          mod?.resolvedMap.set(specifier, tsCand)
          return tsCand
        }
      }
      if (basePath.endsWith(".mjs")) {
        const mtsCand = basePath.slice(0, -4) + ".mts"
        if (knownFiles.has(mtsCand)) {
          mod?.resolvedMap.set(specifier, mtsCand)
          return mtsCand
        }
      }
    }

    return undefined
  }

  for (const [canonicalPath, m] of modules.entries()) {
    for (const record of m.specifiers) {
      resolveSpecifier(canonicalPath, record.specifier)
    }
  }

  return {
    rootDir: canonicalRoot,
    modules,
    knownFiles,
    knownDirectories,
    resolveSpecifier,
    getSymbolTree(filePath: string): ModuleSymbolTree | undefined {
      const m = modules.get(normalizeCanonicalPath(filePath))
      return m ? m.symbolTree : undefined
    },
    fileExists(path: string): boolean {
      return knownFiles.has(normalizeCanonicalPath(path))
    },
    directoryExists(path: string): boolean {
      const canonical = normalizeCanonicalPath(path)
      return knownDirectories.has(canonical) || knownFiles.has(canonical)
    },
    computeInterfaceHash,
    hasInterfaceChanged(filePath: string, newSourceCode: string): boolean {
      const m = modules.get(normalizeCanonicalPath(filePath))
      if (!m || !m.interfaceHash) return true
      const newHash = computeInterfaceHash(newSourceCode)
      return m.interfaceHash !== newHash
    },
    updateModule(filePath: string, newSourceCode: string) {
      const canonical = normalizeCanonicalPath(filePath)
      const m = modules.get(canonical)
      const newContentHash = fastHash(newSourceCode)
      const newIfaceHash = computeInterfaceHash(newSourceCode)

      if (!m) {
        return { interfaceChanged: true, contentChanged: true }
      }

      const contentChanged = m.contentHash !== newContentHash
      const interfaceChanged = m.interfaceHash !== newIfaceHash

      if (contentChanged) {
        m.contentHash = newContentHash
        m.interfaceHash = newIfaceHash
        m.specifiers = extractModuleSpecifiers(newSourceCode)
        m.symbolTree = extractModuleSymbols(newSourceCode)
        m.symbolTree.interfaceHash = newIfaceHash
        m.resolvedMap.clear()
        for (const spec of m.specifiers) {
          resolveSpecifier(canonical, spec.specifier)
        }
      }

      return { interfaceChanged, contentChanged }
    },
  }
}

// -----------------------------------------------------------------------------
// V8 Stealify Module Resolver & Callback Integrator
// -----------------------------------------------------------------------------

export type StealifyResolverOptions = {
  roots?: string[]
  projectIndex?: StealifyProjectIndex
  capabilities?: StealifyCapabilities
}

export function createStealifyResolver(options: StealifyResolverOptions = {}) {
  const ioCap = options.capabilities?.io
  const host: any = options.capabilities?.host ||
    (!ioCap && typeof globalThis !== 'undefined' &&
      ((globalThis as any).host ||
       (globalThis as any).component ||
       (globalThis as any).b8g ||
       (globalThis as any).lo)) || {}

  const readFileFn = ioCap ? (p: string) => ioCap.readFile(p) : (options.capabilities?.readFile || host.read_file || host.readFile)
  const readTextFileDirect = ioCap?.readTextFile || options.capabilities?.readTextFile
  const loadModuleFn = options.capabilities?.loadModule || host.loadModule
  const evaluateModuleFn = options.capabilities?.evaluateModule || host.evaluateModule
  const builtinFn = options.capabilities?.builtin || host.builtin

  const textDecoder = typeof TextDecoder !== 'undefined' ? new TextDecoder() : null
  const loadedModules: Map<string, any> = new Map() // key -> { identity, status, specifier, src }
  const moduleIdentities: Map<number, string> = new Map() // identity -> resolvedPath

  const defaultRoots = options.roots || [
    "",
    "lib/",
    "packages/@awesome-os/b8g/lib/",
    "packages/@awesome-os/b8g/",
    "../lib/",
    "../../packages/@awesome-os/b8g/lib/"
  ]

  function readTextFile(p: string): string | null {
    if (typeof readTextFileDirect === 'function') {
      try {
        const direct = readTextFileDirect(p)
        if (direct !== null && direct !== undefined) return direct
      } catch {
        return null
      }
    }
    if (typeof readFileFn !== 'function') return null
    try {
      const u8 = readFileFn(p)
      if (!u8 || u8.byteLength === 0) return null
      if (textDecoder) {
        return textDecoder.decode(u8)
      }
      if (typeof host.utf8Decode === 'function') {
        return host.utf8Decode(u8.ptr || u8, u8.byteLength)
      }
      return String.fromCharCode.apply(null, u8 as any)
    } catch {
      return null
    }
  }

  function resolvePathToDisk(specifier: string, referrer: string | null): { path: string; source: string } | null {
    let key = specifier
    let compName = ""
    let nodeName = ""

    if (key.startsWith("COMPONENT::")) {
      compName = key.slice(11)
    } else if (key.startsWith("component:")) {
      compName = key.slice(10)
    } else if (key.startsWith("node:")) {
      nodeName = key.slice(5)
    }

    const isRel = key.startsWith("./") || key.startsWith("../") || key.startsWith(".\\") || key.startsWith("..\\")

    let refDir = ""
    if (referrer) {
      const lastSlash = Math.max(referrer.lastIndexOf("/"), referrer.lastIndexOf("\\"))
      if (lastSlash !== -1) {
        refDir = referrer.slice(0, lastSlash + 1)
      }
    }

    const candidates: string[] = []

    if (isRel && refDir) {
      const relClean = key.startsWith('./') ? key.slice(2) : (key.startsWith('.\\') ? key.slice(2) : key)
      const direct = refDir + relClean
      candidates.push(direct)
      candidates.push(refDir + key)
      candidates.push(direct + ".mts")
      candidates.push(direct + ".ts")
      candidates.push(direct + ".js")
      candidates.push(direct + "/index.mts")
      candidates.push(direct + "/index.ts")
      candidates.push(direct + "/index.js")
    }

    if (compName) {
      const hasSlash = compName.includes("/")
      for (const r of defaultRoots) {
        if (hasSlash) {
          candidates.push(r + compName)
          candidates.push(r + compName + ".mts")
          candidates.push(r + compName + ".ts")
          candidates.push(r + compName + ".js")
        } else {
          candidates.push(r + compName + "/" + compName + ".mts")
          candidates.push(r + compName + "/" + compName + ".ts")
          candidates.push(r + compName + "/index.ts")
          candidates.push(r + compName + "/index.mts")
          candidates.push(r + compName + "/" + compName + ".component.mts")
          candidates.push(r + compName + "/" + compName + ".js")
          candidates.push(r + compName + "/index.js")
        }
      }
    }

    if (nodeName) {
      for (const r of defaultRoots) {
        candidates.push(r + "node/" + nodeName + ".mts")
        candidates.push(r + "node/" + nodeName + ".ts")
        candidates.push(r + "node/" + nodeName + ".js")
        candidates.push(r + "lo-main/lib/node/" + nodeName + ".js")
      }
    }

    if (!isRel && !compName && !nodeName) {
      candidates.push(key)
      candidates.push(key + ".mts")
      candidates.push(key + ".ts")
      candidates.push(key + ".js")
      for (const r of defaultRoots) {
        candidates.push(r + key)
        candidates.push(r + key + ".mts")
        candidates.push(r + key + ".ts")
        candidates.push(r + key + ".js")
        candidates.push(r + key + "/index.ts")
        candidates.push(r + key + "/index.mts")
      }
    }

    // Check disk candidates
    for (const cand of candidates) {
      const content = readTextFile(cand)
      if (content !== null) {
        return { path: cand, source: content }
      }
    }

    // Builtin fallback
    if (typeof builtinFn === 'function') {
      const builtinKeys = [specifier, key, compName, nodeName].filter(Boolean)
      for (const bk of builtinKeys) {
        const bSrc = builtinFn(bk)
        if (bSrc) {
          return { path: bk, source: bSrc }
        }
      }
    }

    return null
  }

  function syncResolver(specifier: string, referrer: string | null): number {
    if (loadedModules.has(specifier)) {
      return loadedModules.get(specifier).identity
    }

    const resolved = resolvePathToDisk(specifier, referrer)
    if (!resolved) {
      return 0
    }

    if (loadedModules.has(resolved.path)) {
      const existing = loadedModules.get(resolved.path)
      loadedModules.set(specifier, existing)
      return existing.identity
    }

    if (typeof loadModuleFn !== 'function') {
      return 0
    }

    try {
      const mod = loadModuleFn(resolved.source, resolved.path)
      if (mod && typeof mod.identity === 'number') {
        loadedModules.set(specifier, mod)
        loadedModules.set(resolved.path, mod)
        moduleIdentities.set(mod.identity, resolved.path)
        return mod.identity
      }
    } catch (err: any) {
      if (typeof console !== 'undefined' && console.error) {
        console.error(`[stealify:resolver] Compilation error for ${specifier} (${resolved.path}):`, err.message || err)
      }
    }

    return 0
  }

  async function asyncResolver(specifier: string, referrer: string | null): Promise<any> {
    const identity = syncResolver(specifier, referrer)
    if (identity === 0) {
      throw new Error(`[stealify] Cannot find or resolve module '${specifier}' from '${referrer || 'root'}'`)
    }

    if (typeof evaluateModuleFn === 'function') {
      return evaluateModuleFn(identity)
    }

    throw new Error(`[stealify] evaluateModule is not available on host`)
  }

  function install(): void {
    if (typeof host.setModuleCallbacks === 'function') {
      host.setModuleCallbacks(asyncResolver, syncResolver)
    }
  }

  return {
    syncResolver,
    asyncResolver,
    resolvePathToDisk,
    loadedModules,
    install,
  }
}

// -----------------------------------------------------------------------------
// Component Builder: Parsing, Transforms & Generations
// -----------------------------------------------------------------------------

export function stripTypes(source: string): string {
  let result = source;
  result = result.replace(/:\s*readonly\s+[\w<>[\]|&, .]+?(?=\s*[{=;,)])/g, '');
  result = result.replace(/:\s*[\w<>[\]|&, .]+?(?=\s*[{=;,)])/g, '');
  result = result.replace(/\bas\s+[\w<>[\]|&, .]+(?=[=;,)\]}])/g, '');
  result = result.replace(/<[A-Za-z0-9_$,\s]+>(?=\()/g, '');
  return result;
}

export function parseComponent(sourceCode: string) {
  const specifiers = extractModuleSpecifiers(sourceCode);
  const symbols = extractModuleSymbols(sourceCode);
  const interfaceHash = computeInterfaceHash(sourceCode);
  return { specifiers, symbols, interfaceHash };
}

export function transformComponent(
  sourceCode: string,
  _options: { targetExtension?: string } = {}
): string {
  let result = stripTypes(sourceCode);
  // Normalize non-relative component imports to "<comp>/<comp>.mts" (No-Index Rule)
  result = result.replace(
    /(import\s+[^'"]+from\s+["'])([^"'.]+)(["'])/g,
    (_match, p1, spec, p3) => {
      if (spec.startsWith('node:') || spec.startsWith('@')) return `${p1}${spec}${p3}`;
      const parts = spec.split('/');
      if (parts.length === 1) {
        return `${p1}${parts[0]}/${parts[0]}.mts${p3}`;
      }
      return `${p1}${spec}${p3}`;
    }
  );
  return result;
}

export function generateComponentGlue(
  componentName: string,
  exportsList: readonly string[]
): { header: string; wrapper: string } {
  const cleanName = componentName.replace(/[^a-zA-Z0-9_]/g, '_');
  const header = `#pragma once\n// Auto-generated by StealifyLang Component Builder\n#include <stdint.h>\n\n#ifdef __cplusplus\nextern "C" {\n#endif\n\nstruct ${cleanName}_abi_t {\n${exportsList.map(exp => `    int32_t (*${exp})(void* ctx, const uint8_t* in, uint32_t in_len, uint8_t* out, uint32_t* out_len);`).join('\n')}\n};\n\n#ifdef __cplusplus\n}\n#endif\n`;

  const wrapper = `// Auto-generated by StealifyLang Component Builder\nexport const ${cleanName}Exports = [\n${exportsList.map(e => `  "${e}",`).join('\n')}\n];\n`;

  return { header, wrapper };
}

export async function buildComponent(
  componentPath: string,
  options: { name?: string; entrypoint?: string; nativeSources?: readonly string[] } = {},
  capabilities: any
) {
  const normPath = componentPath.replace(/\\/g, '/');
  const compName = options.name || normPath.split('/').pop() || 'component';
  const entrypoint = options.entrypoint || `${normPath}/${compName}.mts`;

  let sourceText = capabilities.io.readTextFile?.(entrypoint);
  if (!sourceText) {
    const u8 = capabilities.io.readFile(entrypoint);
    if (u8) {
      sourceText = new TextDecoder().decode(u8);
    }
  }

  if (!sourceText) {
    throw new Error(`[StealifyBuilder] Component entrypoint '${entrypoint}' not found in supplied IO capability.`);
  }

  const parsed = parseComponent(sourceText);
  const transformed = transformComponent(sourceText);
  const glue = generateComponentGlue(compName, Array.from(parsed.symbols.exports.keys()));

  const outDir = `${normPath}/out`;
  if (capabilities.io.writeFile) {
    capabilities.io.mkdir?.(outDir, true);
    capabilities.io.writeFile(`${outDir}/${compName}.js`, transformed);
    capabilities.io.writeFile(`${outDir}/${compName}_abi.h`, glue.header);
  }

  let libPath: string | undefined;
  if (options.nativeSources && options.nativeSources.length > 0 && capabilities.compiler?.compileCxx) {
    const isWin = capabilities.platform?.isWin ?? false;
    const ext = isWin ? 'lib' : 'a';
    libPath = `${outDir}/lib${compName}.${ext}`;
    const objectFiles: string[] = [];

    for (const src of options.nativeSources) {
      const obj = `${outDir}/${src.split('/').pop()}.o`;
      capabilities.compiler.compileCxx(src, obj);
      objectFiles.push(obj);
    }

    if (capabilities.compiler.createArchive) {
      capabilities.compiler.createArchive(libPath, objectFiles);
    }
  }

  return {
    name: compName,
    specifier: `${compName}/${compName}.mts`,
    entrypoint,
    interfaceHash: parsed.interfaceHash,
    libPath,
    transformedSource: transformed
  };
}

// -----------------------------------------------------------------------------
// Component Factory & Default Singleton Instance
// -----------------------------------------------------------------------------

export function createStealify(caps: StealifyCapabilities = {}) {
  const defaultResolver = createStealifyResolver({ capabilities: caps })

  return {
    createStealifyProjectIndex,
    extractModuleSpecifiers,
    extractModuleSymbols,
    computeInterfaceHash,
    normalizeCanonicalPath,
    fastHash,
    createStealifyResolver,
    defaultResolver,
    installResolver: () => defaultResolver.install(),
    stripTypes,
    parseComponent,
    transformComponent,
    generateComponentGlue,
    buildComponent: (path: string, opts?: any, buildCaps?: any) =>
      buildComponent(path, opts, buildCaps || { io: caps.io, platform: { isWin: false, isLinux: true, isMac: false } })
  }
}

export const defaultStealify = createStealify()
export const defaultResolver = defaultStealify.defaultResolver
export const installResolver = defaultStealify.installResolver
export default defaultStealify
