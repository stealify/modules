# `stealify/modules/kernel` — Modular Pure TypeScript + `asm` B8G Ring-0 Microkernel

Zero C kernel source. Zero Node.js. Compiles and verifies all 5 native targets directly via `stealify` (`stealify.exe` + `stealify-cc.dll`):

```text
kernel/
├── stealify.ts                     # Single entrypoint: builds & verifies all targets into out/
└── modules/
    ├── core/
    │   ├── asm-unit.mts            # `asm` tagged template & AsmUnit FFI compiler class
    │   └── ring0-asm.mts           # Shared x86_64 ASM Ring-0 core (CPUID+XGETBV, RDTSC, task table, cap gate, SQ/CQ, MEMCPY)
    ├── boot/
    │   ├── mbr-16-to-64.mts        # 512 B 16-bit MBR -> Fast A20 + COM1 + 4-level PAE paging + GDT -> 64-bit Long Mode
    │   ├── stage2-64.mts           # 64-bit Stage-2: 256-entry IDT + VMX/SVM probe + Ring-0 + 640x360 BGRA32 FrameArena compositor
    │   └── uefi-x64.mts            # PE32+ BOOTX64.EFI embedding ring0-asm.mts
    ├── host/
    │   └── host-dll.mts            # 4-symbol B8G_STEALIFY_ABI host native DLL wrapper
    └── hyperv/
        ├── whp-runner.mts          # Decoupled Hyper-V WinHvPlatform.dll (VT-x) runner (op=1 headless, op=2 live frame step)
        └── desktop.ts              # Live 800x600 centered VM -> stealify-display.dll (libdisplay) launcher
```

## Quick Start

```powershell
# 1. Build & verify Host DLL, UEFI BOOTX64.EFI, 512B MBR, 64-bit Stage-2, and Hyper-V VT-x boot:
cd stealify/modules/kernel
stealify

# 2. Launch the live 800x600 Hyper-V VT-x Desktop VM through libdisplay (stealify-display.dll):
stealify modules/hyperv/desktop.ts
```

## Guest Physical Memory Map (Hyper-V VT-x, 4 MB Identity-Mapped)

| GPA Range | Region |
| :--- | :--- |
| `0x0000_7C00` (`512 B`) | `out/b8g-mbr.bin` (16-bit Real-Mode MBR → 64-bit Long Mode) |
| `0x0001_0000..0x0001_2FFF` | 4-level PAE identity page tables (`PML4`, `PDPT`, `PD` 2 MB huge pages) |
| `0x0001_8000..0x0001_8FFF` | 256-entry 64-bit `IDT` (`lidt`) |
| `0x0002_0000` | `out/b8g-stage2-64.bin` (64-bit Long Mode + shared `b8gCoreAsm`) |
| `0x0003_0000..0x0003_1FFF` | `B8G_ARENA_V1` (`8,192 B` Ring-0 kernel header, SQ/CQ, task table, scratch) |
| `0x0003_8000` | `b8g_fb_desc_t` (`"BGFB"`, `640×360`, `fb_gpa`, `frame_seq`, `ring0_res`, `idt_loaded`, `hv_caps`) |
| `0x0003_8040` | `b8g_input_t` (`mouse_x`, `mouse_y`, `max_frames`, `quit` — written zero-copy by host) |
| `0x0020_0000` (`921,600 B`) | `FrameArena` (`640×360` BGRA32 framebuffer, signaled via `out 0xB800` Present trap) |
