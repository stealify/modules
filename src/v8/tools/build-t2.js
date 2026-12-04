#!/usr/bin/env node
/**
 * build-t2.js - Self-Hosted T2 SDE V8 Monolithic Build Driver
 *
 * Drives GN generation, patch application, and Ninja compilation for building
 * Google V8 monolithic libraries directly within the T2 SDE build system.
 */

import { existsSync, readFileSync, copyFileSync, mkdirSync } from 'node:fs'
import { readdir, readFile } from 'node:fs/promises'
import { join, resolve } from 'node:path'
import { spawnSync, execFileSync } from 'node:child_process'

const REPO_ROOT = new URL('..', import.meta.url).pathname.replace(/^\/([a-zA-Z]:)/, '$1')
const PATCHES_DIR = join(REPO_ROOT, 'patches')

function parseArgs() {
  const args = process.argv.slice(2)
  let arch = 'x64'
  let os = process.platform === 'win32' ? 'win' : (process.platform === 'darwin' ? 'mac' : 'linux')
  let skipPatches = false
  let outDir = ''

  for (const arg of args) {
    if (arg === '--skip-patches') skipPatches = true
    else if (arg.startsWith('--arch=')) arch = arg.split('=')[1]
    else if (arg.startsWith('--os=')) os = arg.split('=')[1]
    else if (arg.startsWith('--out=')) outDir = arg.split('=')[1]
    else if (arg === 'arm64' || arg === 'x64') arch = arg
    else if (arg === 'linux' || arg === 'win' || arg === 'mac') os = arg
  }

  if (!outDir) {
    outDir = join(REPO_ROOT, `out.gn/${arch}.release`)
  }

  return { arch, os, skipPatches, outDir }
}

async function applyPatches(v8SourceDir) {
  if (!existsSync(PATCHES_DIR)) return
  console.log(`[T2:V8] Checking and applying patches from: ${PATCHES_DIR}`)
  const files = (await readdir(PATCHES_DIR)).filter(f => f.endsWith('.patch')).sort()

  for (const file of files) {
    const patchPath = join(PATCHES_DIR, file)
    try {
      // First check if already applied or cleanly applies
      execFileSync('git', ['apply', '--check', patchPath], { cwd: v8SourceDir, stdio: 'pipe' })
      execFileSync('git', ['apply', '--verbose', patchPath], { cwd: v8SourceDir, stdio: 'inherit' })
      console.log(`  ✓ Applied: ${file}`)
    } catch (err) {
      console.log(`  - Skipped/Already applied: ${file}`)
    }
  }
}

async function build() {
  const { arch, os, skipPatches, outDir } = parseArgs()
  console.log(`[T2:V8] Starting V8 monolithic build for ${os}-${arch}...`)

  const gnArgsFile = join(REPO_ROOT, `args.${os}.${arch}.gn`)
  if (!existsSync(gnArgsFile)) {
    throw new Error(`GN args file not found: ${gnArgsFile}`)
  }

  const v8SourceDir = existsSync(join(REPO_ROOT, 'v8')) ? join(REPO_ROOT, 'v8') : REPO_ROOT

  if (!skipPatches) {
    await applyPatches(v8SourceDir)
  }

  const gnArgs = readFileSync(gnArgsFile, 'utf8')
    .split('\n')
    .map(line => line.trim())
    .filter(line => line && !line.startsWith('#'))
    .join(' ')

  console.log(`[T2:V8] Configuring GN output directory: ${outDir}`)
  mkdirSync(outDir, { recursive: true })

  // 1. Run GN
  const gnCmd = process.platform === 'win32' ? 'gn.bat' : 'gn'
  console.log(`[T2:V8] Running: ${gnCmd} gen ${outDir}`)
  const gnRes = spawnSync(gnCmd, ['gen', outDir, `--args=${gnArgs}`], {
    cwd: v8SourceDir,
    stdio: 'inherit'
  })

  if (gnRes.status !== 0) {
    console.error('[T2:V8] Warning: GN execution returned non-zero exit code or GN is not in PATH.')
    console.log('[T2:V8] Note: When running inside T2 SDE, GN will be called by T2 package hooks.')
  }

  // 2. Run Ninja
  const ninjaCmd = process.platform === 'win32' ? 'ninja.exe' : 'ninja'
  console.log(`[T2:V8] Running: ${ninjaCmd} -C ${outDir} v8_monolith`)
  const ninjaRes = spawnSync(ninjaCmd, ['-C', outDir, 'v8_monolith'], {
    cwd: v8SourceDir,
    stdio: 'inherit'
  })

  if (ninjaRes.status === 0) {
    console.log(`[T2:V8] Monolithic V8 library built successfully at: ${outDir}`)
  }
}

build().catch(err => {
  console.error('[T2:V8] Error:', err.message)
  process.exit(1)
})
