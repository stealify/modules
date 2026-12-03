/* SPDX-License-Identifier: BSD-3-Clause */
/**
 * stealify/modules/native/compiler/build.mts — Builds `stealify-cc.dll`.
 */

import { defineBuild, runMain } from '../../../lang/src/build-api.mts';

const loFs = (globalThis as { lo: { fs: { readText(p: string): string; join(...p: string[]): string; resolve(...p: string[]): string } } }).lo.fs;
const HERE = loFs.resolve(decodeURIComponent(new URL('.', import.meta.url).pathname).replace(/^\/([A-Za-z]:)/, '$1'));

export const stealifyCcBuild = defineBuild({
  name: 'stealify-cc',
  lang: 'cpp20',
  emitSource: () => loFs.readText(loFs.join(HERE, 'compiler.cc')),
});

runMain(stealifyCcBuild);
