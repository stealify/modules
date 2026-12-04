/* SPDX-License-Identifier: BSD-3-Clause */
/**
 * stealify/modules/native/compiler/stealify.ts — Pure Zero-Node Self-Host Builder for `stealify-cc.dll`.
 * Run: `cd stealify/modules/native/compiler && stealify`
 */
import { compileNative } from './cc.mts';

const res = compileNative({
  outPath: 'stealify-cc-next.dll',
  mode: 0,
  lang: 1,
  flags: '-I../../../stealify/abi -I.',
  src: '#include "compiler.cc"\n',
});

JSON.stringify({ status: 'STEALIFY_CC_SELFHOST_BUILT', ...res });
