# `stealify-display` (`libdisplay`) — Cross-Platform Display & Virtual Monitor Device

**ABI:** 4-symbol `B8G_STEALIFY_ABI` (`b8g_mod_info`, `b8g_mod_init`, `b8g_mod_step`, `b8g_mod_close`) · **Magic:** `0x33564742` (`B8G_ARENA_V1`)
**Location:** `stealify/modules/native/display/` · **Core Stream Sink:** `stealify/lib/core/display-device.mts` (`DisplayDevice extends WritableStream`)

---

## 1. Purpose

`stealify-display` decouples **frame producers** (Hyper-V VT-x VMs, bare-metal Ring-0 ASM kernels, TypeScript desktop shells, Sectium Canvas) from **display scanout & monitor management**. Any producer writes top-down `BGRA32` pixels into a zero-copy `B8G_ARENA_V1` arena and calls `step(1, 0n)` (`PRESENT`). Pointer, button, keyboard, and window-close events flow back through the same 64-byte-aligned header.

```text
Hyper-V VT-x / Ring-0 ASM Kernel (FrameArena @ 0x00200000)
          │  zero-copy BGRA32 + b8g_input_t @ 0x00038040
          ▼
  DisplayDevice (WritableStream<Uint8Array | ArrayBuffer>)
          │  4-symbol B8G_STEALIFY_ABI
          ▼
  stealify-display.dll (libdisplay)
    ├── Win32 GDI/DXGI Scanout (EnumDisplayMonitors + StretchDIBits + 1:1 scaled mouse)
    ├── Sectium Appliance Pipe (\\.\pipe\sectium-dev NDJSON display channel, fail-closed)
    └── Headless No-Op Mode (CI / automated selftest)
```

---

## 2. `B8G_ARENA_V1` Memory Layout (`stealify_display_arena_t`, `320 B` Header)

| Offset | Size | Field | Description |
| ---: | ---: | :--- | :--- |
| `0` | `4 B` | `magic` | `0x33564742` (`B8G_STEALIFY_ABI_MAGIC`) |
| `4` | `4 B` | `width` | Framebuffer width in pixels |
| `8` | `4 B` | `height` | Framebuffer height in pixels |
| `12` | `4 B` | `frame_seq` | Monotonic present counter (incremented by device) |
| `16` | `4 B` | `mouse_x` | Live pointer X (scaled 1:1 into `0..width-1`) |
| `20` | `4 B` | `mouse_y` | Live pointer Y (scaled 1:1 into `0..height-1`) |
| `24` | `4 B` | `buttons` | `bit0 = LMB`, `bit1 = RMB`, `bit2 = MMB` |
| `28` | `4 B` | `last_key` | Last virtual keycode (`VK_*`) |
| `32` | `4 B` | `quit` | `1` when user presses `Esc` or closes the window |
| `36` | `4 B` | `flags` | `bit0 = TOPMOST`, `bit1 = HEADLESS_NOOP`, `bit2 = BORDERLESS`, `bit3 = SECTIUM_PIPE`, `bit4 = CENTERED` |
| `40` | `4 B` | `hwnd_low` | Live native `HWND` (low 32 bits) |
| `44` | `4 B` | `is_visible` | `1` if `IsWindowVisible(hwnd)` |
| `48` | `4 B` | `monitor_idx` | Target monitor index (`0` = primary/first, `1..N` = secondary) |
| `52` | `4 B` | `monitor_cnt` | Populated by `op = 4` (`LIST_MONITORS`) |
| `56` | `4 B` | `win_w` | Optional initial window width (`0` = `width`) |
| `60` | `4 B` | `win_h` | Optional initial window height (`0` = `height`) |
| `64` | `256 B` | `title` | UTF-8/ASCII window title, OR `\\.\pipe\...` override when `flags & 8` (`SECTIUM_PIPE`) |
| `320` | `w*h*4 B` | `payload` | Top-down `BGRA32` pixels (`op = 1`) **or** `stealify_monitor_info_t[16]` (`op = 4`, `64 B` each) |

### Monitor Descriptor (`stealify_monitor_info_t`, `64 B`)
`[0] x:i32`, `[4] y:i32`, `[8] width:u32`, `[12] height:u32`, `[16] refresh_hz:u32`, `[20] bpp:u32`, `[24] is_primary:u32`, `[28] is_virtual:u32`, `[32..63] device_name[32]`.

---

## 3. Opcodes (`b8g_mod_step(op, arg)`)

| `op` | Name | Behavior | Return |
| :---: | :--- | :--- | :--- |
| `1` | `PRESENT` | Opens window (or attaches Sectium pipe), pumps input, blits `BGRA32` payload, increments `frame_seq`. | `0` open, `1` quit, `-5` `DEVICE_OFFLINE` |
| `2` | `POLL_INPUT` | Pumps OS input events without blitting. | `0` open, `1` quit |
| `3` | `FOCUS` | Raises and focuses the display window. | `0` |
| `4` | `LIST_MONITORS` | Enumerates physical & virtual monitors into offset `320`. | Monitor count (`>= 0`) |
| `5` | `SECTIUM_PING` | Probes `\\.\pipe\sectium-dev` (or `title` override) without spawning any host binary. | `0` online, `-5` `DEVICE_OFFLINE` |

---

## 4. Sectium Pipe Transport (`flags & 8`)

When `flags & 8` is set, `stealify-display` never opens a local Win32 window (solving isolated desktop / sandbox / remote-host display output). It connects to `\\.\pipe\sectium-dev` (fail-closed `-5` if offline) and speaks the canonical Sectium NDJSON `display` channel:
1. `attach_channel` (`channel: "display"`, `sink: "b8g-frame-arena"`)
2. Per frame: `{"op":"present_frame","channel":"display","magic":"0x33564742","width":W,"height":H,"seq":S,"pixelBytes":N}\n` followed by `N` raw `BGRA32` bytes
3. On `b8g_mod_close()`: `detach_channel`

---

## 5. Cross-Platform `libdisplay` Roadmap (Physical + Virtual Monitors)

| Platform | Physical Monitors | Virtual Monitors | Zero-Copy Scanout |
| :--- | :--- | :--- | :--- |
| **Windows** | `EnumDisplayMonitors` + `QueryDisplayConfig` | Indirect Display Driver (`IddCx` UMDF) | GDI `StretchDIBits` → DXGI `IDXGISwapChain1` |
| **Linux** | DRM/KMS + Wayland `zwlr_output_management_v1` | `vkms` / headless Wayland outputs | `DMA-BUF` (`gbm_bo`) |
| **macOS** | `CoreGraphics` (`CGGetActiveDisplayList`) | `CGVirtualDisplay` | `IOSurface` + Metal |
| **Bare-Metal / VM** | UEFI GOP / `virtio-gpu` | Multi-head `b8g_fb_desc_t[]` | Physical RAM `FrameArena` |
