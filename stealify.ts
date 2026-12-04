/* SPDX-License-Identifier: BSD-3-Clause */
/**
 * stealify/modules/stealify.ts — Root 100% Zero-Node Self-Hosting Builder & Verifier.
 *
 * Run: `cd stealify/modules && stealify`
 * Builds & verifies the entire native Stealify stack into `out/`:
 *   1. `out/stealify.exe`         (self-hosted CLI with TS stripper + local .mts imports)
 *   2. `out/stealify-cc.dll`      (self-hosted C11/C++20/ASM compiler)
 *   3. `out/stealify-display.dll` (libdisplay: Win32 monitors + StretchDIBits + Sectium pipe)
 *   4. `out/stealify-gpu.dll`     (native D3D11/DXGI hardware GPU command ring)
 *   5. `out/b8g-kernel-asm.dll` + `BOOTX64.EFI` + `b8g-mbr.bin` + `b8g-stage2-64.bin` + `b8g-whp-boot.dll`
 */
import { compileNative } from './native/compiler/cc.mts';
import { hostKernelAsm } from './kernel/modules/host/host-dll.mts';
import { uefiBootAsm } from './kernel/modules/boot/uefi-x64.mts';
import { mbrBootAsm } from './kernel/modules/boot/mbr-16-to-64.mts';
import { stage2Lm64Asm } from './kernel/modules/boot/stage2-64.mts';
import { buildWhpRunner } from './kernel/modules/hyperv/whp-runner.mts';

const ABI_INC = '../stealify/abi';
const CC_DLL = 'stealify-cc.dll';

/* Ensure `out/` exists via kernel32 CreateDirectoryA */
const k32 = ffi.open('kernel32.dll');
ffi.call(ffi.sym(k32, 'CreateDirectoryA'), 'out', 0);
ffi.close(k32);

/* 1. Self-host stealify.exe & stealify-cc.dll */
const cliExe = compileNative({
  outPath: 'out/stealify.exe',
  mode: 1,
  lang: 1,
  flags: '-I' + ABI_INC + ' -I.',
  src: '#include "cli/cli.cc"\n',
});

const ccDll = compileNative({
  outPath: 'out/stealify-cc.dll',
  mode: 0,
  lang: 1,
  flags: '-I' + ABI_INC + ' -I.',
  src: '#include "native/compiler/compiler.cc"\n',
});

/* 2. Build & verify stealify-display.dll (libdisplay) */
const dispDll = compileNative({
  outPath: 'out/stealify-display.dll',
  mode: 0,
  lang: 1,
  flags: '-I' + ABI_INC + ' -I. -luser32 -lgdi32',
  src: '#include "native/display/display.cc"\n',
});

const disp = ffi.b8g('out/stealify-display.dll');
const dab = new ArrayBuffer(320 + 16 * 64);
disp.init(dab);
const monitorCount = Number(disp.step(4, 0n));
disp.close();

/* 3. Build & verify stealify-gpu.dll (D3D11/DXGI hardware GPU) */
const gpuDll = compileNative({
  outPath: 'out/stealify-gpu.dll',
  mode: 0,
  lang: 1,
  flags: '-I' + ABI_INC + ' -I. -luser32',
  src: '#include "native/gpu/gpu.cc"\n',
});

/* 4. Build all 5 modular kernel targets */
const hostDll = hostKernelAsm.compile(CC_DLL, {
  mode: 0,
  outPath: 'out/b8g-kernel-asm.dll',
  flags: '-target x86_64-pc-windows-msvc -nostdlib -fuse-ld=lld -Wl,/noentry',
});
const uefiEfi = uefiBootAsm.compile(CC_DLL, {
  mode: 2,
  outPath: 'out/BOOTX64.EFI',
  flags: '-target x86_64-unknown-windows -nostdlib -fuse-ld=lld -Wl,/subsystem:efi_application,/entry:efi_main',
});
const mbrBin = mbrBootAsm.compile(CC_DLL, {
  mode: 2,
  outPath: 'out/b8g-mbr.bin',
  flags: '-target i386-unknown-linux-gnu -static -no-pie -nostdlib -fuse-ld=lld -Wl,--image-base=0x7C00,--oformat=binary,-Ttext=0x7C00',
});
const stage2Bin = stage2Lm64Asm.compile(CC_DLL, {
  mode: 2,
  outPath: 'out/b8g-stage2-64.bin',
  flags: '-target x86_64-unknown-linux-gnu -static -no-pie -nostdlib -fuse-ld=lld -Wl,--image-base=0x20000,--oformat=binary,-Ttext=0x20000',
});
buildWhpRunner(CC_DLL, 'out/b8g-whp-boot.dll');

/* 5. End-to-end Hyper-V 64-bit ASM Guest (out 0xB801) -> Hardware D3D11 GPU verification */
const vm = ffi.b8g('out/b8g-whp-boot.dll');
const vab = new ArrayBuffer(vm.info().arenaMinBytes);
const vdv = new DataView(vab);
const vb = new Uint8Array(vab);
const ws = (buf: Uint8Array, off: number, s: string): void => {
  for (let i = 0; i < s.length; i++) buf[off + i] = s.charCodeAt(i);
  buf[off + s.length] = 0;
};
vm.init(vab);
ws(vb, 64, 'out/b8g-mbr.bin');
ws(vb, 320, 'out/b8g-stage2-64.bin');
const vmRc = Number(vm.step(3, 0n));
const guestGpuCmds = vdv.getUint32(56, true);
const guestRing0Res = vdv.getUint32(28, true);
const idtLoaded = vdv.getUint32(32, true) === 1;

const gpu = ffi.b8g('out/stealify-gpu.dll');
const gab = new ArrayBuffer(gpu.info().arenaMinBytes);
const gdv = new DataView(gab);
const gb = new Uint8Array(gab);
gpu.init(gab);
gdv.setUint32(4, 640, true);
gdv.setUint32(8, 360, true);
gdv.setUint32(20, 2, true); // HEADLESS_GPU
gdv.setUint32(16, guestGpuCmds, true);
gb.set(new Uint8Array(vab, 1344, guestGpuCmds * 32), 512);
const gpuRc = Number(gpu.step(1, 0n));
let adapter = '';
for (let i = 0; i < 128 && gb[72 + i] !== 0; i++) adapter += String.fromCharCode(gb[72 + i]);
const frameSeq = gdv.getUint32(12, true);
const vramMb = gdv.getUint32(64, true);
gpu.close();
vm.close();

if (monitorCount < 1 || vmRc !== 0 || guestGpuCmds !== 8 || guestRing0Res !== 1337 || !idtLoaded || gpuRc !== 0 || frameSeq !== 1) {
  throw new Error('Root self-host verification failed');
}

JSON.stringify({
  status: 'STEALIFY_MODULES_SELFHOST_VERIFIED',
  built: [
    cliExe.outPath,
    ccDll.outPath,
    dispDll.outPath,
    gpuDll.outPath,
    hostDll.outPath,
    uefiEfi.outPath,
    mbrBin.outPath,
    stage2Bin.outPath,
    'out/b8g-whp-boot.dll',
  ],
  verified: {
    monitors: monitorCount,
    hypervIdtLoaded: idtLoaded,
    guestRing0Result: guestRing0Res,
    guestGpuCmds,
    hardwareGpu: adapter,
    vramMb,
    frameSeq,
  },
});
