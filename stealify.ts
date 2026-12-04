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
import { hostKernelAsm } from '../stealify/src/boot/host-dll.mts';
import { uefiBootAsm } from '../stealify/src/boot/uefi-x64.mts';
import { mbrBootAsm } from '../stealify/src/boot/mbr-16-to-64.mts';
import { stage2Lm64Asm } from '../stealify/src/boot/stage2-64.mts';
import { buildWhpRunner } from '../stealify/src/boot/whp-runner.mts';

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

/* 3b. Build & live-verify clean 4-symbol OS modules (fs, proc, io, net) */
const fsDll = compileNative({
  outPath: 'out/stealify-fs.dll',
  mode: 0,
  lang: 1,
  flags: '-I' + ABI_INC + ' -I.',
  src: '#include "native/fs/fs.cc"\n',
});
const procDll = compileNative({
  outPath: 'out/stealify-proc.dll',
  mode: 0,
  lang: 1,
  flags: '-I' + ABI_INC + ' -I.',
  src: '#include "native/proc/proc.cc"\n',
});
const ioDll = compileNative({
  outPath: 'out/stealify-io.dll',
  mode: 0,
  lang: 1,
  flags: '-I' + ABI_INC + ' -I.',
  src: '#include "native/io/io.cc"\n',
});
const netDll = compileNative({
  outPath: 'out/stealify-net.dll',
  mode: 0,
  lang: 1,
  flags: '-I' + ABI_INC + ' -I. -lws2_32',
  src: '#include "native/net/net.cc"\n',
});

/* Live selftests for fs, proc, io, net */
const fsMod = ffi.b8g('out/stealify-fs.dll');
const fsAb = new ArrayBuffer(fsMod.info().arenaMinBytes);
const fsDv = new DataView(fsAb);
const fsB = new Uint8Array(fsAb);
fsMod.init(fsAb);
const fsPath = 'out/fs-selftest.txt';
for (let i = 0; i < fsPath.length; i++) fsB[32 + i] = fsPath.charCodeAt(i);
fsB[32 + fsPath.length] = 0;
const fsPayload = 'B8G_FS_OK';
for (let i = 0; i < fsPayload.length; i++) fsB[1056 + i] = fsPayload.charCodeAt(i);
fsDv.setUint32(20, fsPayload.length, true);
const fsWr = Number(fsMod.step(3, 0n));
const fsRd = Number(fsMod.step(2, 0n));
fsMod.step(5, 0n);
fsMod.close();

const procMod = ffi.b8g('out/stealify-proc.dll');
const procAb = new ArrayBuffer(procMod.info().arenaMinBytes);
const procDv = new DataView(procAb);
procMod.init(procAb);
procMod.step(1, 0n);
const hostCpus = procDv.getUint32(12, true);
procMod.close();

const ioMod = ffi.b8g('out/stealify-io.dll');
const ioAb = new ArrayBuffer(ioMod.info().arenaMinBytes);
const ioDv = new DataView(ioAb);
ioMod.init(ioAb);
ioMod.step(1, 0n);
ioMod.step(2, 0x42n);
ioDv.setUint32(12, 50, true);
const ioReady = Number(ioMod.step(3, 0n));
const ioKey = Number(ioDv.getBigUint64(32, true));
ioMod.close();

const netMod = ffi.b8g('out/stealify-net.dll');
const netAb = new ArrayBuffer(netMod.info().arenaMinBytes);
const netDv = new DataView(netAb);
const netB = new Uint8Array(netAb);
netMod.init(netAb);
const udpMsg = 'B8G_UDP_OK';
for (let i = 0; i < udpMsg.length; i++) netB[288 + i] = udpMsg.charCodeAt(i);
netDv.setUint32(16, udpMsg.length, true);
const udpEchoBytes = Number(netMod.step(6, 0n));
netMod.close();

if (fsWr !== fsPayload.length || fsRd !== fsPayload.length || hostCpus < 1 || ioReady !== 1 || ioKey !== 0x42 || udpEchoBytes !== udpMsg.length) {
  throw new Error('OS modules selftest failed: ' + JSON.stringify({ fsWr, fsRd, hostCpus, ioReady, ioKey, udpEchoBytes }));
}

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
    fsDll.outPath,
    procDll.outPath,
    ioDll.outPath,
    netDll.outPath,
    hostDll.outPath,
    uefiEfi.outPath,
    mbrBin.outPath,
    stage2Bin.outPath,
    'out/b8g-whp-boot.dll',
  ],
  verified: {
    monitors: monitorCount,
    osModules: { fsBytes: fsRd, hostCpus, iocpKey: '0x' + ioKey.toString(16), udpEchoBytes },
    hypervIdtLoaded: idtLoaded,
    guestRing0Result: guestRing0Res,
    guestGpuCmds,
    hardwareGpu: adapter,
    vramMb,
    frameSeq,
  },
});
