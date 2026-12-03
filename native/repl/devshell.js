import fs from 'node:fs';
import path from 'node:path';
import { spawnSync } from 'node:child_process';

let devEnvInitialized = false;

/**
 * Finds the Visual Studio Developer PowerShell launcher on Windows.
 */
export function findVsDevShell() {
  if (process.platform !== 'win32') return null;

  const programFilesX86 = process.env['ProgramFiles(x86)'] || 'C:\\Program Files (x86)';
  const vswhere = path.join(programFilesX86, 'Microsoft Visual Studio', 'Installer', 'vswhere.exe');

  if (fs.existsSync(vswhere)) {
    try {
      const res = spawnSync(vswhere, [
        '-latest',
        '-products', '*',
        '-requires', 'Microsoft.VisualStudio.Component.VC.Tools.x86.x64',
        '-property', 'installationPath'
      ], { encoding: 'utf-8' });

      const installPath = (res.stdout || '').trim();
      if (installPath) {
        const devShell = path.join(installPath, 'Common7', 'Tools', 'Launch-VsDevShell.ps1');
        if (fs.existsSync(devShell)) {
          return devShell;
        }
      }
    } catch {}
  }

  // Common fallbacks
  const candidates = [
    'D:\\Program Files\\Microsoft Visual Studio\\18\\Community\\Common7\\Tools\\Launch-VsDevShell.ps1',
    'C:\\Program Files\\Microsoft Visual Studio\\2022\\Community\\Common7\\Tools\\Launch-VsDevShell.ps1',
    'C:\\Program Files\\Microsoft Visual Studio\\2022\\Professional\\Common7\\Tools\\Launch-VsDevShell.ps1',
    'C:\\Program Files\\Microsoft Visual Studio\\2022\\Enterprise\\Common7\\Tools\\Launch-VsDevShell.ps1'
  ];

  for (const candidate of candidates) {
    if (fs.existsSync(candidate)) return candidate;
  }

  return null;
}

/**
 * Initializes the Visual Studio / LLVM environment on Windows by loading
 * environment variables (PATH, INCLUDE, LIB, etc.) from Launch-VsDevShell.ps1 into process.env.
 */
export function ensureDevEnvironment(arch = 'amd64') {
  if (process.platform !== 'win32') return true;
  if (devEnvInitialized) return true;

  // Check if compiler is already present in PATH
  const check = spawnSync('where.exe', ['clang++'], { stdio: 'ignore' });
  if (check.status === 0) {
    devEnvInitialized = true;
    return true;
  }

  const devShell = findVsDevShell();
  if (!devShell) {
    console.warn('[DevShell] Warning: Could not locate Launch-VsDevShell.ps1 or vswhere.exe');
    return false;
  }

  try {
    const script = `& '${devShell.replace(/'/g, "''")}' -Arch ${arch} | Out-Null; Get-ChildItem env: | ForEach-Object { "$($_.Key)=$($_.Value)" }`;
    const res = spawnSync('pwsh', ['-NoProfile', '-Command', script], {
      encoding: 'utf-8',
      maxBuffer: 10 * 1024 * 1024
    });

    if (res.status === 0 && res.stdout) {
      const lines = res.stdout.split(/\r?\n/);
      for (const line of lines) {
        const eqIdx = line.indexOf('=');
        if (eqIdx > 0) {
          const key = line.slice(0, eqIdx);
          const val = line.slice(eqIdx + 1);
          process.env[key] = val;
        }
      }
      devEnvInitialized = true;
      return true;
    }
  } catch (err) {
    console.warn('[DevShell] Failed to initialize DevShell:', err.message);
  }

  return false;
}

/**
 * Spawns a command, automatically using the Developer PowerShell environment on Windows if needed.
 */
export function spawnInDevShell(command, args = [], options = {}) {
  ensureDevEnvironment();
  return spawnSync(command, args, {
    stdio: 'inherit',
    env: process.env,
    ...options
  });
}

export default {
  findVsDevShell,
  ensureDevEnvironment,
  spawnInDevShell
};
