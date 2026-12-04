/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * stealify/modules/native/display/display.cc — Native Display Device (`stealify-display.dll`).
 *
 * Implements the 4-symbol `B8G_STEALIFY_ABI` (`b8g_mod_info`, `b8g_mod_init`,
 * `b8g_mod_step`, `b8g_mod_close`) as a decoupled, zero-copy `FrameArena`
 * display sink for Windows (Win32 + GDI `SetDIBitsToDevice`).
 *
 * Any producer (Hyper-V VM, Ring-0 ASM kernel, TypeScript desktop shell,
 * Sectium Canvas) writes BGRA32 pixels into `[320 .. 320 + w*h*4]` and calls
 * `step(1, 0n)` (PRESENT). Input events (`mouse_x`, `mouse_y`, `buttons`,
 * `last_key`, `quit`) flow back through the same zero-copy arena header.
 */

#include "b8g-stealify-abi.h"
#include <cstdint>
#include <cstdio>
#include <cstring>

#if defined(_WIN32)
  #define WIN32_LEAN_AND_MEAN
  #include <windows.h>
#endif

struct stealify_monitor_info_t {
  int32_t  x;               /* [0]  desktop X origin */
  int32_t  y;               /* [4]  desktop Y origin */
  uint32_t width;           /* [8]  pixel width */
  uint32_t height;          /* [12] pixel height */
  uint32_t refresh_hz;      /* [16] display refresh rate in Hz */
  uint32_t bpp;             /* [20] bits per pixel */
  uint32_t is_primary;      /* [24] 1 if primary monitor */
  uint32_t is_virtual;      /* [28] 1 if virtual/IddCx display */
  char     device_name[32]; /* [32..63] OS device name (e.g. \\.\DISPLAY1) */
};

struct stealify_display_arena_t {
  uint32_t magic;        /* [0]  0x33564742 */
  uint32_t width;        /* [4]  framebuffer width in pixels */
  uint32_t height;       /* [8]  framebuffer height in pixels */
  uint32_t frame_seq;    /* [12] monotonic present counter */
  uint32_t mouse_x;      /* [16] live pointer X */
  uint32_t mouse_y;      /* [20] live pointer Y */
  uint32_t buttons;      /* [24] bit0=LMB, bit1=RMB, bit2=MMB */
  uint32_t last_key;     /* [28] last VK keydown */
  uint32_t quit;         /* [32] 1 when user pressed Esc or closed window */
  uint32_t flags;        /* [36] bit0=TOPMOST, bit1=HEADLESS_NOOP, bit2=BORDERLESS, bit3=SECTIUM_PIPE */
  uint32_t hwnd_low;     /* [40] live native HWND (low 32 bits) */
  uint32_t is_visible;   /* [44] 1 if IsWindowVisible(hwnd) */
  uint32_t monitor_idx;  /* [48] target monitor index (0 = primary/first) */
  uint32_t monitor_cnt;  /* [52] populated by op=4 LIST_MONITORS */
  uint32_t reserved[2];  /* [56..63] 64-byte header alignment */
  char title[256];       /* [64..319] UTF-8/ASCII window title */
  /* [320..] BGRA32 pixels (op=1) OR stealify_monitor_info_t[16] (op=4) */
};

static stealify_display_arena_t *g_arena = nullptr;
static uint64_t g_arena_bytes = 0;

static const b8g_lo_info_t g_info = {
  B8G_STEALIFY_ABI_MAGIC,
  B8G_STEALIFY_ABI_VER,
  0x00000001u,
  static_cast<uint32_t>(sizeof(stealify_display_arena_t)),
  "stealify-display",
  "oci://stealify/modules/display:1.0.0"
};

#if defined(_WIN32)
static HWND g_hwnd = nullptr;
static HDC g_hdc = nullptr;
static HANDLE g_sectium_pipe = INVALID_HANDLE_VALUE;
static bool g_class_registered = false;

static const char *resolve_sectium_pipe(const stealify_display_arena_t *a) {
  if (a->title[0] == '\\' && a->title[1] == '\\') return a->title;
  return "\\\\.\\pipe\\sectium-dev";
}

static bool write_pipe_all(HANDLE h, const void *buf, uint32_t len) {
  const uint8_t *p = static_cast<const uint8_t *>(buf);
  uint32_t sent = 0;
  while (sent < len) {
    DWORD wr = 0;
    if (!WriteFile(h, p + sent, len - sent, &wr, nullptr) || wr == 0) return false;
    sent += wr;
  }
  return true;
}

static int64_t sectium_connect_and_attach(const stealify_display_arena_t *a) {
  if (g_sectium_pipe != INVALID_HANDLE_VALUE) return 0;
  const char *pipe_path = resolve_sectium_pipe(a);
  HANDLE h = CreateFileA(pipe_path, GENERIC_READ | GENERIC_WRITE, 0, nullptr, OPEN_EXISTING, 0, nullptr);
  if (h == INVALID_HANDLE_VALUE) return -5; /* DEVICE_OFFLINE (fail-closed, zero ad-hoc spawn) */
  const char *attach =
      "{\"id\":\"stealify-disp-attach\",\"op\":\"attach_channel\",\"channel\":\"display\","
      "\"clientId\":\"stealify-display\",\"sink\":\"b8g-frame-arena\",\"replaceExisting\":true}\n";
  if (!write_pipe_all(h, attach, static_cast<uint32_t>(std::strlen(attach)))) {
    CloseHandle(h);
    return -5;
  }
  g_sectium_pipe = h;
  return 0;
}

static int64_t sectium_ping(const stealify_display_arena_t *a) {
  const char *pipe_path = resolve_sectium_pipe(a);
  HANDLE h = CreateFileA(pipe_path, GENERIC_READ | GENERIC_WRITE, 0, nullptr, OPEN_EXISTING, 0, nullptr);
  if (h == INVALID_HANDLE_VALUE) return -5; /* DEVICE_OFFLINE */
  const char *ping = "{\"id\":\"stealify-disp-ping\",\"op\":\"ping\"}\n";
  bool ok = write_pipe_all(h, ping, static_cast<uint32_t>(std::strlen(ping)));
  CloseHandle(h);
  return ok ? 0 : -5;
}

static LRESULT CALLBACK display_wndproc(HWND hw, UINT msg, WPARAM wp, LPARAM lp) {
  if (g_arena) {
    if (msg == WM_CLOSE || msg == WM_DESTROY) {
      g_arena->quit = 1;
      PostQuitMessage(0);
      return 0;
    }
    if (msg == WM_KEYDOWN) {
      g_arena->last_key = static_cast<uint32_t>(wp & 0xFFFFu);
      if (wp == VK_ESCAPE) {
        g_arena->quit = 1;
        PostQuitMessage(0);
        return 0;
      }
    }
    if (msg == WM_MOUSEMOVE) {
      RECT cr{};
      GetClientRect(hw, &cr);
      uint32_t cw = (cr.right > cr.left) ? static_cast<uint32_t>(cr.right - cr.left) : g_arena->width;
      uint32_t ch = (cr.bottom > cr.top) ? static_cast<uint32_t>(cr.bottom - cr.top) : g_arena->height;
      uint32_t rx = static_cast<uint32_t>(lp & 0xFFFFu);
      uint32_t ry = static_cast<uint32_t>((lp >> 16) & 0xFFFFu);
      g_arena->mouse_x = (cw > 0) ? (rx * g_arena->width / cw) : rx;
      g_arena->mouse_y = (ch > 0) ? (ry * g_arena->height / ch) : ry;
    }
    if (msg == WM_LBUTTONDOWN) g_arena->buttons |= 1u;
    if (msg == WM_LBUTTONUP)   g_arena->buttons &= ~1u;
    if (msg == WM_RBUTTONDOWN) g_arena->buttons |= 2u;
    if (msg == WM_RBUTTONUP)   g_arena->buttons &= ~2u;
    if (msg == WM_MBUTTONDOWN) g_arena->buttons |= 4u;
    if (msg == WM_MBUTTONUP)   g_arena->buttons &= ~4u;
  }
  return DefWindowProcA(hw, msg, wp, lp);
}

struct enum_mon_ctx_t {
  stealify_monitor_info_t *out;
  uint32_t count;
  uint32_t max_count;
};

static BOOL CALLBACK enum_monitor_cb(HMONITOR hmon, HDC, LPRECT, LPARAM lparam) {
  auto *ctx = reinterpret_cast<enum_mon_ctx_t *>(lparam);
  if (!ctx || ctx->count >= ctx->max_count) return FALSE;
  MONITORINFOEXA mi{};
  mi.cbSize = sizeof(mi);
  if (!GetMonitorInfoA(hmon, &mi)) return TRUE;
  stealify_monitor_info_t &m = ctx->out[ctx->count++];
  std::memset(&m, 0, sizeof(m));
  m.x = mi.rcMonitor.left;
  m.y = mi.rcMonitor.top;
  m.width = static_cast<uint32_t>(mi.rcMonitor.right - mi.rcMonitor.left);
  m.height = static_cast<uint32_t>(mi.rcMonitor.bottom - mi.rcMonitor.top);
  m.is_primary = (mi.dwFlags & MONITORINFOF_PRIMARY) ? 1u : 0u;
  std::strncpy(m.device_name, mi.szDevice, sizeof(m.device_name) - 1);
  DEVMODEA dm{};
  dm.dmSize = sizeof(dm);
  if (EnumDisplaySettingsA(mi.szDevice, ENUM_CURRENT_SETTINGS, &dm)) {
    m.refresh_hz = dm.dmDisplayFrequency;
    m.bpp = dm.dmBitsPerPel;
    if (dm.dmPelsWidth > 0 && dm.dmPelsHeight > 0) {
      m.width = dm.dmPelsWidth;
      m.height = dm.dmPelsHeight;
    }
  }
  return TRUE;
}

static uint32_t enumerate_monitors(stealify_monitor_info_t *out, uint32_t max_count) {
  enum_mon_ctx_t ctx{ out, 0, max_count };
  EnumDisplayMonitors(nullptr, nullptr, enum_monitor_cb, reinterpret_cast<LPARAM>(&ctx));
  return ctx.count;
}

static bool ensure_window(stealify_display_arena_t *a) {
  if (g_hwnd) return true;
  HINSTANCE hinst = GetModuleHandleA(nullptr);
  if (!g_class_registered) {
    WNDCLASSA wc{};
    wc.lpfnWndProc = display_wndproc;
    wc.hInstance = hinst;
    wc.lpszClassName = "StealifyDisplayDevice";
    wc.hCursor = LoadCursorA(nullptr, IDC_ARROW);
    RegisterClassA(&wc);
    g_class_registered = true;
  }
  stealify_monitor_info_t mons[16]{};
  uint32_t mcnt = enumerate_monitors(mons, 16);
  int32_t ox = 120, oy = 120;
  int32_t win_w = a->reserved[0] ? static_cast<int32_t>(a->reserved[0]) : static_cast<int32_t>(a->width);
  int32_t win_h = a->reserved[1] ? static_cast<int32_t>(a->reserved[1]) : static_cast<int32_t>(a->height);
  bool borderless = (a->flags & 4u) != 0;
  bool centered = (a->flags & 16u) != 0;
  DWORD style = borderless ? WS_POPUP : WS_OVERLAPPEDWINDOW;
  RECT rc{ 0, 0, win_w, win_h };
  AdjustWindowRect(&rc, style, FALSE);
  int32_t total_w = rc.right - rc.left;
  int32_t total_h = rc.bottom - rc.top;
  if (mcnt > 0) {
    uint32_t idx = (a->monitor_idx < mcnt) ? a->monitor_idx : 0u;
    if (borderless) {
      ox = mons[idx].x;
      oy = mons[idx].y;
      total_w = static_cast<int32_t>(mons[idx].width);
      total_h = static_cast<int32_t>(mons[idx].height);
    } else if (centered) {
      ox = mons[idx].x + (static_cast<int32_t>(mons[idx].width) - total_w) / 2;
      oy = mons[idx].y + (static_cast<int32_t>(mons[idx].height) - total_h) / 2;
    } else {
      ox = mons[idx].x + 80;
      oy = mons[idx].y + 80;
    }
  }
  DWORD ex = (a->flags & 1u) ? WS_EX_TOPMOST : 0u;
  const char *title = a->title[0] ? a->title : "Stealify Display Device";
  g_hwnd = CreateWindowExA(
      ex, "StealifyDisplayDevice", title, style,
      ox, oy, total_w, total_h,
      nullptr, nullptr, hinst, nullptr);
  if (!g_hwnd) return false;
  ShowWindow(g_hwnd, SW_SHOW);
  ShowWindow(g_hwnd, SW_RESTORE);
  if (a->flags & 1u) {
    SetWindowPos(g_hwnd, HWND_TOPMOST, ox, oy, total_w, total_h, SWP_SHOWWINDOW);
  }
  UpdateWindow(g_hwnd);
  SetForegroundWindow(g_hwnd);
  g_hdc = GetDC(g_hwnd);
  a->hwnd_low = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_hwnd) & 0xFFFFFFFFu);
  a->is_visible = IsWindowVisible(g_hwnd) ? 1u : 0u;
  return g_hdc != nullptr;
}

static void pump_messages(stealify_display_arena_t *a) {
  MSG msg{};
  while (PeekMessageA(&msg, nullptr, 0, 0, PM_REMOVE)) {
    if (msg.message == WM_QUIT) a->quit = 1;
    TranslateMessage(&msg);
    DispatchMessageA(&msg);
  }
  if (g_hwnd) a->is_visible = IsWindowVisible(g_hwnd) ? 1u : 0u;
}
#endif

extern "C" {

B8G_STEALIFY_EXPORT const b8g_lo_info_t *b8g_mod_info(void) {
  return &g_info;
}

B8G_STEALIFY_EXPORT int32_t b8g_mod_init(void *arena_ptr, uint64_t arena_bytes) {
  if (!arena_ptr || arena_bytes < sizeof(stealify_display_arena_t)) return -1;
  g_arena = static_cast<stealify_display_arena_t *>(arena_ptr);
  g_arena_bytes = arena_bytes;
  g_arena->magic = B8G_STEALIFY_ABI_MAGIC;
  g_arena->quit = 0;
  return 0;
}

B8G_STEALIFY_EXPORT int64_t b8g_mod_step(uint32_t op, uint64_t arg) {
  (void)arg;
  if (!g_arena) return -1;

  /* op == 4: LIST_MONITORS -> writes up to 16 stealify_monitor_info_t at offset 320 */
  if (op == 4u) {
    uint64_t avail = (g_arena_bytes > sizeof(stealify_display_arena_t))
        ? (g_arena_bytes - sizeof(stealify_display_arena_t)) : 0ull;
    uint32_t max_mons = static_cast<uint32_t>(avail / sizeof(stealify_monitor_info_t));
    if (max_mons > 16u) max_mons = 16u;
    if (max_mons == 0u) return -2;
#if defined(_WIN32)
    auto *out = reinterpret_cast<stealify_monitor_info_t *>(
        reinterpret_cast<uint8_t *>(g_arena) + sizeof(stealify_display_arena_t));
    g_arena->monitor_cnt = enumerate_monitors(out, max_mons);
    return static_cast<int64_t>(g_arena->monitor_cnt);
#else
    return -4;
#endif
  }

  /* op == 5: SECTIUM_PING -> check if \\.\pipe\sectium-dev is online (0=online, -5=DEVICE_OFFLINE) */
  if (op == 5u) {
#if defined(_WIN32)
    return sectium_ping(g_arena);
#else
    return -4;
#endif
  }

  uint64_t pixel_bytes = static_cast<uint64_t>(g_arena->width) * static_cast<uint64_t>(g_arena->height) * 4ull;
  if (g_arena->width == 0 || g_arena->height == 0 ||
      sizeof(stealify_display_arena_t) + pixel_bytes > g_arena_bytes) {
    return -2;
  }

  /* Headless noop mode (bit 1) for CI / unit tests */
  if (g_arena->flags & 2u) {
    if (op == 1u) g_arena->frame_seq++;
    return g_arena->quit ? 1 : 0;
  }

  /* Sectium Display Appliance Pipe Transport (bit 3: \\.\pipe\sectium-dev) */
  if (g_arena->flags & 8u) {
#if defined(_WIN32)
    int64_t crc = sectium_connect_and_attach(g_arena);
    if (crc != 0) return crc; /* -5 = DEVICE_OFFLINE */
    if (op == 1u) {
      char hdr[256];
      int n = std::snprintf(
          hdr, sizeof(hdr),
          "{\"op\":\"present_frame\",\"channel\":\"display\",\"magic\":\"0x33564742\","
          "\"width\":%u,\"height\":%u,\"seq\":%u,\"pixelBytes\":%llu}\n",
          g_arena->width, g_arena->height, g_arena->frame_seq + 1u,
          static_cast<unsigned long long>(pixel_bytes));
      if (n <= 0 || !write_pipe_all(g_sectium_pipe, hdr, static_cast<uint32_t>(n))) {
        CloseHandle(g_sectium_pipe);
        g_sectium_pipe = INVALID_HANDLE_VALUE;
        return -5;
      }
      const uint8_t *pixels = reinterpret_cast<const uint8_t *>(g_arena) + sizeof(stealify_display_arena_t);
      if (!write_pipe_all(g_sectium_pipe, pixels, static_cast<uint32_t>(pixel_bytes))) {
        CloseHandle(g_sectium_pipe);
        g_sectium_pipe = INVALID_HANDLE_VALUE;
        return -5;
      }
      g_arena->frame_seq++;
    }
    return g_arena->quit ? 1 : 0;
#else
    return -4;
#endif
  }

#if defined(_WIN32)
  if (!ensure_window(g_arena)) return -3;
  pump_messages(g_arena);
  if (op == 1u && !g_arena->quit) {
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = static_cast<LONG>(g_arena->width);
    bi.bmiHeader.biHeight = -static_cast<LONG>(g_arena->height); /* top-down BGRA32 */
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    const uint8_t *pixels = reinterpret_cast<const uint8_t *>(g_arena) + sizeof(stealify_display_arena_t);
    RECT cr{};
    GetClientRect(g_hwnd, &cr);
    int dst_w = (cr.right > cr.left) ? (cr.right - cr.left) : static_cast<int>(g_arena->width);
    int dst_h = (cr.bottom > cr.top) ? (cr.bottom - cr.top) : static_cast<int>(g_arena->height);
    SetStretchBltMode(g_hdc, COLORONCOLOR);
    StretchDIBits(
        g_hdc, 0, 0, dst_w, dst_h,
        0, 0, static_cast<int>(g_arena->width), static_cast<int>(g_arena->height),
        pixels, &bi, DIB_RGB_COLORS, SRCCOPY);
    g_arena->frame_seq++;
  } else if (op == 3u && g_hwnd) {
    ShowWindow(g_hwnd, SW_SHOW);
    SetForegroundWindow(g_hwnd);
  }
  return g_arena->quit ? 1 : 0;
#else
  return -4;
#endif
}

B8G_STEALIFY_EXPORT void b8g_mod_close(void) {
#if defined(_WIN32)
  if (g_sectium_pipe != INVALID_HANDLE_VALUE) {
    const char *detach = "{\"id\":\"stealify-disp-detach\",\"op\":\"detach_channel\",\"channel\":\"display\",\"clientId\":\"stealify-display\"}\n";
    write_pipe_all(g_sectium_pipe, detach, static_cast<uint32_t>(std::strlen(detach)));
    CloseHandle(g_sectium_pipe);
    g_sectium_pipe = INVALID_HANDLE_VALUE;
  }
  if (g_hwnd && g_hdc) { ReleaseDC(g_hwnd, g_hdc); g_hdc = nullptr; }
  if (g_hwnd) { DestroyWindow(g_hwnd); g_hwnd = nullptr; }
#endif
  g_arena = nullptr;
  g_arena_bytes = 0;
}

} /* extern "C" */
