import {
  fs,
  path,
  fileURLToPath,
  compileC,
  download,
  extractTar,
  is_file,
  is_dir,
  isWin
} from '@component-manager/b8g-component'

export async function build(options = {}) {
  const compDir = (typeof options === 'object' && options?.compDir)
    ? options.compDir
    : (import.meta.dirname || path.dirname(fileURLToPath(import.meta.url)))

  const depsDir = path.join(compDir, 'deps')
  const wgDir = path.join(depsDir, 'wireguard')

  if (!is_dir(wgDir)) {
    fs.mkdirSync(depsDir, { recursive: true })
    const tarGz = path.join(depsDir, 'wireguard.tar.gz')
    if (!is_file(tarGz)) {
      console.log('[wireguard] Fetching release...')
      download('https://git.zx2c4.com/wireguard-tools/snapshot/wireguard-tools-1.0.20210914.tar.gz', tarGz, { cwd: depsDir })
    }
    extractTar(tarGz, depsDir, { cwd: depsDir })
    try { fs.rmSync(tarGz, { force: true }) } catch { }
    const entries = fs.readdirSync(depsDir)
    const extracted = entries.find(e => e.startsWith('wireguard-') && is_dir(path.join(depsDir, e)))
    if (extracted) {
      fs.renameSync(path.join(depsDir, extracted), wgDir)
    }
  }

  const wgSrc = path.join(wgDir, 'contrib/embeddable-wg-library/wireguard.c')
  const wgHeader = path.join(wgDir, 'contrib/embeddable-wg-library/wireguard.h')
  if (is_file(wgHeader)) {
    fs.copyFileSync(wgHeader, path.join(compDir, 'wireguard.h'))
  }

  if (is_file(wgSrc)) {
    compileC(wgSrc, path.join(compDir, 'wg.o'), {
      cwd: compDir,
      includes: [compDir, path.join(wgDir, 'contrib/embeddable-wg-library')],
      defines: isWin ? ['-D_WIN32'] : []
    })
  }
}

// Support direct invocation: node build.js
const isDirectCli = typeof process !== 'undefined' && process.argv[1] &&
  path.resolve(process.argv[1]) === path.resolve(fileURLToPath(import.meta.url))

if (isDirectCli) {
  build().catch(err => {
    console.error(err)
    process.exit(1)
  })
}

export default build
