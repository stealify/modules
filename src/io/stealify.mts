/* SPDX-License-Identifier: BSD-3-Clause */
/**
 * stealify/modules/src/io/stealify.mts — Reusable Module Entrypoint for `stealify-io.dll` (IOCP/epoll/kqueue).
 */
import { compileNative } from '../compiler/cc.mts';

export function buildIoModule(outPath = 'out/stealify-io.dll', abiInc = '../stealify/abi'): { outPath: string; rc: number } {
  return compileNative({
    outPath,
    mode: 0,
    lang: 1,
    flags: '-I' + abiInc + ' -I.',
    src: '#include "src/io/io.cc"\n',
  });
}
