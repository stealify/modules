/* SPDX-License-Identifier: BSD-3-Clause */
/**
 * stealify/modules/src/compiler/stealify.mts — Reusable Module Entrypoint for `stealify-cc.dll`.
 */
import { compileNative } from './cc.mts';

export function buildCompilerModule(outPath = 'out/stealify-cc.dll', abiInc = '../stealify/abi'): { outPath: string; rc: number } {
  return compileNative({
    outPath,
    mode: 0,
    lang: 1,
    flags: '-I' + abiInc + ' -I.',
    src: '#include "src/compiler/compiler.cc"\n',
  });
}
