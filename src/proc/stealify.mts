/* SPDX-License-Identifier: BSD-3-Clause */
/**
 * stealify/modules/src/proc/stealify.mts — Reusable Module Entrypoint for `stealify-proc.dll`.
 */
import { compileNative } from '../compiler/cc.mts';

export function buildProcModule(outPath = 'out/stealify-proc.dll', abiInc = '../stealify/abi'): { outPath: string; rc: number } {
  return compileNative({
    outPath,
    mode: 0,
    lang: 1,
    flags: '-I' + abiInc + ' -I.',
    src: '#include "src/proc/proc.cc"\n',
  });
}
