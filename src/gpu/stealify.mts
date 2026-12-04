/* SPDX-License-Identifier: BSD-3-Clause */
/**
 * stealify/modules/src/gpu/stealify.mts — Reusable Module Entrypoint for `stealify-gpu.dll` (D3D11/DXGI).
 */
import { compileNative } from '../compiler/cc.mts';

export function buildGpuModule(outPath = 'out/stealify-gpu.dll', abiInc = '../stealify/abi'): { outPath: string; rc: number } {
  return compileNative({
    outPath,
    mode: 0,
    lang: 1,
    flags: '-I' + abiInc + ' -I. -luser32',
    src: '#include "src/gpu/gpu.cc"\n',
  });
}
