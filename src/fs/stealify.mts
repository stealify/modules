/* SPDX-License-Identifier: BSD-3-Clause */
/**
 * stealify/modules/src/fs/stealify.mts — Reusable Module Entrypoint for `stealify-fs.dll`.
 */
import { compileNative } from '../compiler/cc.mts';

export function buildFsModule(outPath = 'out/stealify-fs.dll', abiInc = '../stealify/abi'): { outPath: string; rc: number } {
  return compileNative({
    outPath,
    mode: 0,
    lang: 1,
    flags: '-I' + abiInc + ' -I.',
    src: '#include "src/fs/fs.cc"\n',
  });
}
