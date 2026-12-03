#!/usr/bin/env node
/**
 * patch.js - V8 Source Patching Engine & Verification Tool
 *
 * Provides programmatic and CLI capabilities to inspect, verify, apply,
 * and reverse patches against upstream Google V8 source trees.
 */

import { readdir, readFile, mkdir, writeFile } from 'node:fs/promises'
import { existsSync } from 'node:fs'
import { join, resolve, dirname } from 'node:path'
import { execFileSync, spawnSync } from 'node:child_process'

const CURRENT_DIR = new URL('.', import.meta.url).pathname.replace(/^\/([a-zA-Z]:)/, '$1')
const DEFAULT_PATCHES_DIR = resolve(CURRENT_DIR, '../../../v8/patches')

/**
 * Parses target file paths touched by a unified diff patch.
 */
function getTargetPathsFromPatch(patchContent) {
  const targets = []
  for (const line of patchContent.split('\n')) {
    const match = line.match(/^\+\+\+ b\/(.+)$/)
    if (match) targets.push(match[1].trim())
  }
  return targets
}

/**
 * Lists all active patches in the patches directory.
 */
async function listPatches(patchesDir = DEFAULT_PATCHES_DIR) {
  if (!existsSync(patchesDir)) return []
  const files = await readdir(patchesDir)
  return files.filter(f => f.endsWith('.patch')).sort()
}

/**
 * Checks whether patches can apply cleanly without modifying files.
 */
async function checkPatches(targetDir, options = {}) {
  const patchesDir = options.patchesDir || DEFAULT_PATCHES_DIR
  const patchFiles = await listPatches(patchesDir)
  const results = []

  if (!existsSync(targetDir)) {
    throw new Error(`Target directory does not exist: ${targetDir}`)
  }

  for (const patchFile of patchFiles) {
    const patchPath = join(patchesDir, patchFile)
    const content = await readFile(patchPath, 'utf8')
    const targets = getTargetPathsFromPatch(content)

    try {
      execFileSync('git', ['apply', '--check', patchPath], {
        cwd: targetDir,
        stdio: ['ignore', 'pipe', 'pipe']
      })
      results.push({ file: patchFile, status: 'pass', targets })
    } catch (err) {
      const errorMsg = (err.stderr ? err.stderr.toString() : err.message).trim()
      results.push({ file: patchFile, status: 'fail', error: errorMsg, targets })
    }
  }

  return results
}

/**
 * Applies all active patches to a target V8 source tree.
 */
async function applyPatches(targetDir, options = {}) {
  const patchesDir = options.patchesDir || DEFAULT_PATCHES_DIR
  const patchFiles = await listPatches(patchesDir)
  const results = []

  if (!existsSync(targetDir)) {
    throw new Error(`Target directory does not exist: ${targetDir}`)
  }

  for (const patchFile of patchFiles) {
    const patchPath = join(patchesDir, patchFile)
    const content = await readFile(patchPath, 'utf8')
    const targets = getTargetPathsFromPatch(content)

    try {
      execFileSync('git', ['apply', '--verbose', patchPath], {
        cwd: targetDir,
        stdio: ['ignore', 'pipe', 'pipe']
      })
      results.push({ file: patchFile, status: 'applied', targets })
    } catch (err) {
      const errorMsg = (err.stderr ? err.stderr.toString() : err.message).trim()
      results.push({ file: patchFile, status: 'failed', error: errorMsg, targets })
    }
  }

  return results
}

/**
 * Reverses all applied patches on a target V8 source tree.
 */
async function reversePatches(targetDir, options = {}) {
  const patchesDir = options.patchesDir || DEFAULT_PATCHES_DIR
  const patchFiles = await listPatches(patchesDir)
  const results = []

  for (const patchFile of patchFiles.reverse()) {
    const patchPath = join(patchesDir, patchFile)
    try {
      execFileSync('git', ['apply', '-R', '--verbose', patchPath], {
        cwd: targetDir,
        stdio: ['ignore', 'pipe', 'pipe']
      })
      results.push({ file: patchFile, status: 'reversed' })
    } catch (err) {
      const errorMsg = (err.stderr ? err.stderr.toString() : err.message).trim()
      results.push({ file: patchFile, status: 'failed', error: errorMsg })
    }
  }

  return results
}

// CLI Execution Entry Point
async function main() {
  const args = process.argv.slice(2)
  const cmd = args[0] || '--list'
  const targetDir = args[1] || process.cwd()

  if (cmd === '--help' || cmd === '-h') {
    console.log(`
Usage: lo/lib/v8/patch.js [command] [targetDir]

Commands:
  --list               List available V8 patches
  --check [dir]        Dry-run check if patches apply cleanly to targetDir
  --apply [dir]        Apply patches to targetDir
  --reverse [dir]      Reverse/unapply patches from targetDir
`);
    return
  }

  if (cmd === '--list') {
    console.log(`[V8:Patch] Scanning patches directory: ${DEFAULT_PATCHES_DIR}`);
    const patches = await listPatches(DEFAULT_PATCHES_DIR)
    console.log(`Found ${patches.length} patch file(s):`)
    patches.forEach((p, idx) => console.log(`  ${idx + 1}. ${p}`))
    return
  }

  if (cmd === '--check') {
    console.log(`[V8:Patch] Dry-run checking patches against: ${targetDir}`);
    const results = await checkPatches(targetDir)
    results.forEach(r => {
      const icon = r.status === 'pass' ? '✓' : '✗'
      console.log(`  ${icon} ${r.file}: ${r.status} ${r.error ? `(${r.error})` : ''}`)
    })
    return
  }

  if (cmd === '--apply') {
    console.log(`[V8:Patch] Applying patches to: ${targetDir}`);
    const results = await applyPatches(targetDir)
    results.forEach(r => {
      const icon = r.status === 'applied' ? '✓' : '✗'
      console.log(`  ${icon} ${r.file}: ${r.status}`)
    })
    return
  }

  if (cmd === '--reverse') {
    console.log(`[V8:Patch] Reversing patches on: ${targetDir}`);
    const results = await reversePatches(targetDir)
    results.forEach(r => console.log(`  ${r.status}: ${r.file}`))
    return
  }

  console.error(`Unknown command: ${cmd}. Use --help for usage.`);
  process.exit(1)
}

if (process.argv[1] && (process.argv[1].endsWith('patch.js') || process.argv[1].endsWith('patch'))) {
  main().catch(err => {
    console.error('[V8:Patch] Fatal error:', err)
    process.exit(1)
  })
}

export {
  listPatches,
  checkPatches,
  applyPatches,
  reversePatches,
  getTargetPathsFromPatch,
  DEFAULT_PATCHES_DIR
}

export default {
  listPatches,
  checkPatches,
  applyPatches,
  reversePatches,
  getTargetPathsFromPatch,
  DEFAULT_PATCHES_DIR
}
