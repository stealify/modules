/* SPDX-License-Identifier: BSD-3-Clause */
/**
 * stealify/modules/native/compiler/cc.mts — Zero-Node FFI Helper for `stealify-cc.dll`.
 */

export interface NativeCompileSpec {
  readonly outPath: string;
  readonly mode: number; // 0=shared (.dll/.so), 1=exe, 2=freestanding/uefi/mbr
  readonly lang: number; // 0=c11, 1=cpp20, 2=asm
  readonly flags: string;
  readonly src: string;
  readonly ccDll?: string;
}

export function compileNative(spec: NativeCompileSpec): { outPath: string; rc: number } {
  const cc = ffi.b8g(spec.ccDll ?? 'stealify-cc.dll');
  const ab = new ArrayBuffer(cc.info().arenaMinBytes);
  const dv = new DataView(ab);
  const bytes = new Uint8Array(ab);
  const writeStr = (off: number, max: number, s: string): number => {
    const n = Math.min(s.length, max - 1);
    for (let i = 0; i < n; i++) bytes[off + i] = s.charCodeAt(i);
    bytes[off + n] = 0;
    return n;
  };
  cc.init(ab);
  dv.setUint32(8, spec.mode, true);
  dv.setUint32(12, spec.lang, true);
  writeStr(32, 256, spec.outPath);
  writeStr(544, 512, spec.flags);
  dv.setUint32(16, writeStr(1056, 262144, spec.src), true);
  const rc = cc.step(1, 0n);
  const logLen = dv.getUint32(20, true);
  let log = '';
  for (let i = 0; i < logLen; i++) log += String.fromCharCode(bytes[263200 + i]);
  cc.close();
  if (rc !== 0n) throw new Error('compileNative failed (' + spec.outPath + ', rc=' + rc + '):\n' + log);
  return { outPath: spec.outPath, rc: Number(rc) };
}
