/* SPDX-License-Identifier: BSD-3-Clause */
/**
 * stealify/modules/src/display/stealify.mts — Reusable Module Entrypoint for `stealify-display.dll` (libdisplay).
 */
import { compileNative } from '../compiler/cc.mts';

export function buildDisplayModule(outPath = 'out/stealify-display.dll', abiInc = '../stealify/abi'): { outPath: string; rc: number } {
  return compileNative({
    outPath,
    mode: 0,
    lang: 1,
    flags: '-I' + abiInc + ' -I. -luser32 -lgdi32',
    src: '#include "src/display/display.cc"\n',
  });
}
