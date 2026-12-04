/* SPDX-License-Identifier: BSD-3-Clause */
/**
 * stealify/modules/src/cli/stealify.ts — Executable Entrypoint Builder for `stealify.exe`.
 */
import { compileNative } from '../compiler/cc.mts';

const res = compileNative({
  outPath: 'stealify-next.exe',
  mode: 1,
  lang: 1,
  flags: '-I../../../stealify/abi -I.',
  src: '#include "cli.cc"\n',
});

JSON.stringify({ status: 'STEALIFY_CLI_SELFHOST_BUILT', ...res });
