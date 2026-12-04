/* SPDX-License-Identifier: BSD-3-Clause */
/**
 * stealify/modules/src/net/stealify.mts — Reusable Module Entrypoint for `stealify-net.dll` (WinSock2/POSIX).
 */
import { compileNative } from '../compiler/cc.mts';

export function buildNetModule(outPath = 'out/stealify-net.dll', abiInc = '../stealify/abi'): { outPath: string; rc: number } {
  return compileNative({
    outPath,
    mode: 0,
    lang: 1,
    flags: '-I' + abiInc + ' -I. -lws2_32',
    src: '#include "src/net/net.cc"\n',
  });
}
