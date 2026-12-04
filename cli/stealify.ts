/* SPDX-License-Identifier: BSD-3-Clause */
/**
 * stealify/modules/cli/stealify.ts — Pure Zero-Node Self-Host Builder for `stealify.exe`.
 * Run: `cd stealify/modules/cli && stealify`
 */
import { compileNative } from '../native/compiler/cc.mts';

const res = compileNative({
  outPath: 'stealify-next.exe',
  mode: 1,
  lang: 1,
  flags: '-I../../stealify/abi -I.',
  src: '#include "cli.cc"\n',
});

JSON.stringify({ status: 'STEALIFY_CLI_SELFHOST_BUILT', ...res });
