/* SPDX-License-Identifier: BSD-3-Clause */
/**
 * stealify/modules/native/display/stealify.ts — Pure Zero-Node Builder for `stealify-display.dll`.
 * Run: `cd stealify/modules/native/display && stealify`
 */

const CC_DLL = 'stealify-cc.dll';
const OUT_DLL = 'stealify-display.dll';
const ABI_INC = '../../../stealify/abi';

const cc = ffi.b8g(CC_DLL);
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
dv.setUint32(8, 0, true); // shared DLL
dv.setUint32(12, 1, true); // C++20
writeStr(32, 256, OUT_DLL);
writeStr(544, 512, '-I' + ABI_INC + ' -I. -luser32 -lgdi32');
dv.setUint32(16, writeStr(1056, 262144, '#include "display.cc"\n'), true);
const rc = cc.step(1, 0n);
const logLen = dv.getUint32(20, true);
let log = '';
for (let i = 0; i < logLen; i++) log += String.fromCharCode(bytes[263200 + i]);
cc.close();

if (rc !== 0n) throw new Error('stealify-display.dll build failed:\n' + log);

/* Headless selftest + live physical monitor enumeration via globalThis.ffi */
const disp = ffi.b8g(OUT_DLL);
const info = disp.info();
const w = 64, h = 64;
const fab = new ArrayBuffer(320 + Math.max(w * h * 4, 16 * 64));
const fdv = new DataView(fab);
const fbytes = new Uint8Array(fab);
disp.init(fab);

/* 1. Enumerate live Windows monitors (op = 4) */
const monCount = Number(disp.step(4, 0n));
const monitors = [];
for (let i = 0; i < monCount; i++) {
  const off = 320 + i * 64;
  let dev = '';
  for (let k = 0; k < 32 && fbytes[off + 32 + k] !== 0; k++) {
    dev += String.fromCharCode(fbytes[off + 32 + k]);
  }
  monitors.push({
    index: i,
    device: dev,
    x: fdv.getInt32(off + 0, true),
    y: fdv.getInt32(off + 4, true),
    width: fdv.getUint32(off + 8, true),
    height: fdv.getUint32(off + 12, true),
    refreshHz: fdv.getUint32(off + 16, true),
    bpp: fdv.getUint32(off + 20, true),
    primary: fdv.getUint32(off + 24, true) === 1,
    virtual: fdv.getUint32(off + 28, true) === 1,
  });
}

/* 2. Headless frame present selftest (op = 1) */
fdv.setUint32(4, w, true);
fdv.setUint32(8, h, true);
fdv.setUint32(36, 2, true); // HEADLESS_NOOP
const stepRc = Number(disp.step(1, 0n));
const seq = fdv.getUint32(12, true);
disp.close();

if (stepRc !== 0 || seq !== 1 || monCount < 1) throw new Error('stealify-display selftest failed');

JSON.stringify({
  status: 'STEALIFY_DISPLAY_BUILT_AND_VERIFIED',
  outDll: OUT_DLL,
  info,
  monitors,
  selftest: { stepRc, frameSeq: seq },
});
