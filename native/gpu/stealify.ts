/* SPDX-License-Identifier: BSD-3-Clause */
/**
 * stealify/modules/native/gpu/stealify.ts — Pure Zero-Node Builder & Hardware GPU Verifier.
 * Run: `cd stealify/modules/native/gpu && stealify`
 */

const CC_DLL = 'stealify-cc.dll';
const OUT_DLL = 'stealify-gpu.dll';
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
dv.setUint32(8, 0, true);
dv.setUint32(12, 1, true);
writeStr(32, 256, OUT_DLL);
writeStr(544, 512, '-I' + ABI_INC + ' -I. -luser32');
dv.setUint32(16, writeStr(1056, 262144, '#include "gpu.cc"\n'), true);
const rc = cc.step(1, 0n);
const logLen = dv.getUint32(20, true);
let log = '';
for (let i = 0; i < logLen; i++) log += String.fromCharCode(bytes[263200 + i]);
cc.close();
if (rc !== 0n) throw new Error('stealify-gpu.dll build failed:\n' + log);

/* Hardware GPU verification (DXGI adapter probe + real D3D11 hardware offscreen shader render!) */
const gpu = ffi.b8g(OUT_DLL);
const info = gpu.info();
const gab = new ArrayBuffer(info.arenaMinBytes);
const gdv = new DataView(gab);
const gbytes = new Uint8Array(gab);
gpu.init(gab);
gdv.setUint32(4, 640, true);
gdv.setUint32(8, 360, true);
gdv.setUint32(20, 2, true); // HEADLESS_GPU (real D3D11 hardware ID3D11Texture2D render target!)

/* Queue 2 GPU commands: CLEAR + RECT */
gdv.setUint32(16, 2, true);
gdv.setUint32(512 + 0, 1, true);          // GPU_CLEAR
gdv.setUint32(512 + 20, 0xFF0A1018, true);
gdv.setUint32(544 + 0, 2, true);          // GPU_RECT
gdv.setInt32(544 + 4, 160, true);
gdv.setInt32(544 + 8, 96, true);
gdv.setUint32(544 + 12, 320, true);
gdv.setUint32(544 + 16, 168, true);
gdv.setUint32(544 + 20, 0xFF10B981, true);

const gpuRc = Number(gpu.step(1, 0n));
let adapter = '';
for (let i = 0; i < 128 && gbytes[72 + i] !== 0; i++) adapter += String.fromCharCode(gbytes[72 + i]);
const result = {
  status: 'STEALIFY_NATIVE_GPU_VERIFIED',
  outDll: OUT_DLL,
  gpuRc,
  frameSeq: gdv.getUint32(12, true),
  adapter,
  vendorId: '0x' + gdv.getUint32(56, true).toString(16),
  deviceId: '0x' + gdv.getUint32(60, true).toString(16),
  vramMb: gdv.getUint32(64, true),
  featureLevel: '0x' + gdv.getUint32(68, true).toString(16),
};
gpu.close();

if (gpuRc !== 0 || result.frameSeq !== 1) throw new Error('GPU verification failed: ' + JSON.stringify(result));

JSON.stringify(result);
