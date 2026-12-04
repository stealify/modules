/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * stealify/modules/native/gpu/gpu.cc — Native Hardware GPU Module (`stealify-gpu.dll`).
 *
 * Implements the 4-symbol `B8G_STEALIFY_ABI` (`b8g_mod_info`, `b8g_mod_init`,
 * `b8g_mod_step`, `b8g_mod_close`) backed by real Windows D3D11 + DXGI hardware
 * acceleration (`d3d11.dll`, `dxgi.dll`, `d3dcompiler_47.dll` loaded dynamically).
 *
 * Any guest VM (Hyper-V VT-x 64-bit ASM kernel, Linux virtio-gpu, TS shell)
 * writes 32-byte `b8g_gpu_cmd_t` commands into the `B8G_ARENA_V1` command ring
 * at offset `512` and calls `step(1, 0n)` (SUBMIT_AND_PRESENT).
 */

#include "b8g-stealify-abi.h"
#include <cstdint>
#include <cstdio>
#include <cstring>

#if defined(_WIN32)
  #define WIN32_LEAN_AND_MEAN
  #include <windows.h>
  #include <d3d11.h>
  #include <dxgi.h>
  #include <d3dcompiler.h>
#endif

struct b8g_gpu_cmd_t {
  uint32_t op;     /* 1=CLEAR, 2=RECT, 3=PRESENT */
  int32_t  x;
  int32_t  y;
  uint32_t w;
  uint32_t h;
  uint32_t color;  /* 0xAARRGGBB (BGRA32 little-endian) */
  uint32_t p0;
  uint32_t p1;
};

struct stealify_gpu_arena_t {
  uint32_t magic;            /* [0]   0x33564742 */
  uint32_t width;            /* [4]   logical viewport width (e.g. 640) */
  uint32_t height;           /* [8]   logical viewport height (e.g. 360) */
  uint32_t frame_seq;        /* [12]  monotonic GPU present counter */
  uint32_t cmd_count;        /* [16]  number of commands in ring (<= 256) */
  uint32_t flags;            /* [20]  bit0=TOPMOST, bit1=HEADLESS_GPU, bit2=BORDERLESS, bit4=CENTERED */
  uint32_t mouse_x;          /* [24]  live pointer X (0..width-1) */
  uint32_t mouse_y;          /* [28]  live pointer Y (0..height-1) */
  uint32_t buttons;          /* [32]  bit0=LMB, bit1=RMB, bit2=MMB */
  uint32_t last_key;         /* [36]  last VK keydown */
  uint32_t quit;             /* [40]  1 on Esc / window close */
  uint32_t monitor_idx;      /* [44]  target monitor index */
  uint32_t win_w;            /* [48]  initial window width (0=width) */
  uint32_t win_h;            /* [52]  initial window height (0=height) */
  uint32_t vendor_id;        /* [56]  real PCI GPU VendorId */
  uint32_t device_id;        /* [60]  real PCI GPU DeviceId */
  uint32_t vram_mb;          /* [64]  dedicated GPU VRAM in MB */
  uint32_t feature_level;    /* [68]  D3D_FEATURE_LEVEL */
  char     adapter_name[128];/* [72..199] real DXGI hardware adapter name */
  char     title[256];       /* [200..455] window title */
  uint32_t hwnd_low;         /* [456] native HWND */
  uint32_t is_visible;       /* [460] 1 if visible */
  uint32_t reserved[12];     /* [464..511] 512-byte header alignment */
  b8g_gpu_cmd_t cmds[256];   /* [512..8703] GPU command ring */
};

static stealify_gpu_arena_t *g_arena = nullptr;

static const b8g_lo_info_t g_info = {
  B8G_STEALIFY_ABI_MAGIC,
  B8G_STEALIFY_ABI_VER,
  0x00000001u,
  static_cast<uint32_t>(sizeof(stealify_gpu_arena_t)),
  "stealify-gpu",
  "oci://stealify/modules/gpu:1.0.0"
};

#if defined(_WIN32)
struct gpu_vertex_t {
  float x, y;
  float r, g, b, a;
};

static HWND g_hwnd = nullptr;
static bool g_class_reg = false;
static ID3D11Device *g_dev = nullptr;
static ID3D11DeviceContext *g_ctx = nullptr;
static IDXGISwapChain *g_swap = nullptr;
static ID3D11RenderTargetView *g_rtv = nullptr;
static ID3D11Texture2D *g_offscreen = nullptr;
static ID3D11VertexShader *g_vs = nullptr;
static ID3D11PixelShader *g_ps = nullptr;
static ID3D11InputLayout *g_layout = nullptr;
static ID3D11Buffer *g_vbuf = nullptr;
static bool g_gpu_ready = false;

static const char *GPU_HLSL =
    "struct VSIn { float2 pos : POSITION; float4 col : COLOR; };\n"
    "struct PSIn { float4 pos : SV_POSITION; float4 col : COLOR; };\n"
    "PSIn VSMain(VSIn i) { PSIn o; o.pos = float4(i.pos, 0.0f, 1.0f); o.col = i.col; return o; }\n"
    "float4 PSMain(PSIn i) : SV_TARGET { return i.col; }\n";

static LRESULT CALLBACK gpu_wndproc(HWND hw, UINT msg, WPARAM wp, LPARAM lp) {
  if (g_arena) {
    if (msg == WM_CLOSE || msg == WM_DESTROY) { g_arena->quit = 1; PostQuitMessage(0); return 0; }
    if (msg == WM_KEYDOWN) {
      g_arena->last_key = static_cast<uint32_t>(wp & 0xFFFFu);
      if (wp == VK_ESCAPE) { g_arena->quit = 1; PostQuitMessage(0); return 0; }
    }
    if (msg == WM_MOUSEMOVE) {
      RECT cr{}; GetClientRect(hw, &cr);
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
  }
  return DefWindowProcA(hw, msg, wp, lp);
}

static void probe_dxgi_adapter(stealify_gpu_arena_t *a) {
  HMODULE dxgi = LoadLibraryA("dxgi.dll");
  if (!dxgi) return;
  using fn_CreateDXGIFactory1 = HRESULT (WINAPI *)(REFIID, void **);
  auto pCreate = reinterpret_cast<fn_CreateDXGIFactory1>(GetProcAddress(dxgi, "CreateDXGIFactory1"));
  if (!pCreate) return;
  IDXGIFactory1 *fac = nullptr;
  static const GUID iid_fac1 = { 0x770aae78, 0xf26f, 0x4dba, { 0xa8, 0x29, 0x25, 0x3c, 0x83, 0xd1, 0xb3, 0x87 } };
  if (FAILED(pCreate(iid_fac1, reinterpret_cast<void **>(&fac))) || !fac) return;
  IDXGIAdapter1 *ad = nullptr;
  if (SUCCEEDED(fac->EnumAdapters1(0, &ad)) && ad) {
    DXGI_ADAPTER_DESC1 desc{};
    if (SUCCEEDED(ad->GetDesc1(&desc))) {
      a->vendor_id = desc.VendorId;
      a->device_id = desc.DeviceId;
      a->vram_mb = static_cast<uint32_t>(desc.DedicatedVideoMemory / (1024ull * 1024ull));
      int n = WideCharToMultiByte(CP_UTF8, 0, desc.Description, -1, a->adapter_name, sizeof(a->adapter_name), nullptr, nullptr);
      if (n <= 0) a->adapter_name[0] = '\0';
    }
    ad->Release();
  }
  fac->Release();
}

static bool init_d3d11_pipeline(stealify_gpu_arena_t *a) {
  if (g_gpu_ready) return true;
  probe_dxgi_adapter(a);

  HMODULE d3d11 = LoadLibraryA("d3d11.dll");
  HMODULE d3dc = LoadLibraryA("d3dcompiler_47.dll");
  if (!d3d11 || !d3dc) return false;

  auto pCreateDev = reinterpret_cast<PFN_D3D11_CREATE_DEVICE>(GetProcAddress(d3d11, "D3D11CreateDevice"));
  auto pCreateSwap = reinterpret_cast<PFN_D3D11_CREATE_DEVICE_AND_SWAP_CHAIN>(GetProcAddress(d3d11, "D3D11CreateDeviceAndSwapChain"));
  auto pCompile = reinterpret_cast<pD3DCompile>(GetProcAddress(d3dc, "D3DCompile"));
  if (!pCreateDev || !pCreateSwap || !pCompile) return false;

  D3D_FEATURE_LEVEL fl_req[2] = { D3D_FEATURE_LEVEL_11_1, D3D_FEATURE_LEVEL_11_0 };
  D3D_FEATURE_LEVEL fl_out = D3D_FEATURE_LEVEL_11_0;
  bool headless = (a->flags & 2u) != 0;

  if (headless) {
    if (FAILED(pCreateDev(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, fl_req, 2, D3D11_SDK_VERSION, &g_dev, &fl_out, &g_ctx))) {
      return false;
    }
    D3D11_TEXTURE2D_DESC td{};
    td.Width = a->width;
    td.Height = a->height;
    td.MipLevels = 1;
    td.ArraySize = 1;
    td.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    td.SampleDesc.Count = 1;
    td.Usage = D3D11_USAGE_DEFAULT;
    td.BindFlags = D3D11_BIND_RENDER_TARGET;
    if (FAILED(g_dev->CreateTexture2D(&td, nullptr, &g_offscreen))) return false;
    if (FAILED(g_dev->CreateRenderTargetView(g_offscreen, nullptr, &g_rtv))) return false;
  } else {
    HINSTANCE hinst = GetModuleHandleA(nullptr);
    if (!g_class_reg) {
      WNDCLASSA wc{};
      wc.lpfnWndProc = gpu_wndproc;
      wc.hInstance = hinst;
      wc.lpszClassName = "StealifyGpuDisplay";
      wc.hCursor = LoadCursorA(nullptr, IDC_ARROW);
      RegisterClassA(&wc);
      g_class_reg = true;
    }
    int32_t ww = a->win_w ? static_cast<int32_t>(a->win_w) : static_cast<int32_t>(a->width);
    int32_t wh = a->win_h ? static_cast<int32_t>(a->win_h) : static_cast<int32_t>(a->height);
    bool borderless = (a->flags & 4u) != 0;
    bool centered = (a->flags & 16u) != 0;
    DWORD style = borderless ? WS_POPUP : WS_OVERLAPPEDWINDOW;
    RECT rc{ 0, 0, ww, wh };
    AdjustWindowRect(&rc, style, FALSE);
    int32_t tw = rc.right - rc.left, th = rc.bottom - rc.top;
    int32_t ox = centered ? (GetSystemMetrics(SM_CXSCREEN) - tw) / 2 : 120;
    int32_t oy = centered ? (GetSystemMetrics(SM_CYSCREEN) - th) / 2 : 120;
    DWORD ex = (a->flags & 1u) ? WS_EX_TOPMOST : 0u;
    const char *title = a->title[0] ? a->title : "Stealify Native GPU (D3D11/DXGI)";
    g_hwnd = CreateWindowExA(ex, "StealifyGpuDisplay", title, style, ox, oy, tw, th, nullptr, nullptr, hinst, nullptr);
    if (!g_hwnd) return false;
    ShowWindow(g_hwnd, SW_SHOW);
    ShowWindow(g_hwnd, SW_RESTORE);
    if (a->flags & 1u) SetWindowPos(g_hwnd, HWND_TOPMOST, ox, oy, tw, th, SWP_SHOWWINDOW);
    UpdateWindow(g_hwnd);
    SetForegroundWindow(g_hwnd);
    a->hwnd_low = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_hwnd) & 0xFFFFFFFFu);
    a->is_visible = IsWindowVisible(g_hwnd) ? 1u : 0u;

    DXGI_SWAP_CHAIN_DESC scd{};
    scd.BufferCount = 2;
    scd.BufferDesc.Width = static_cast<UINT>(ww);
    scd.BufferDesc.Height = static_cast<UINT>(wh);
    scd.BufferDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    scd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    scd.OutputWindow = g_hwnd;
    scd.SampleDesc.Count = 1;
    scd.Windowed = TRUE;
    scd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;
    if (FAILED(pCreateSwap(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, fl_req, 2, D3D11_SDK_VERSION, &scd, &g_swap, &g_dev, &fl_out, &g_ctx))) {
      return false;
    }
    ID3D11Texture2D *bb = nullptr;
    static const GUID iid_tex2d = { 0x6f15aaf2, 0xd208, 0x4e89, { 0x9a, 0xb4, 0x48, 0x95, 0x35, 0xd3, 0x4f, 0x9c } };
    if (FAILED(g_swap->GetBuffer(0, iid_tex2d, reinterpret_cast<void **>(&bb))) || !bb) return false;
    HRESULT hr = g_dev->CreateRenderTargetView(bb, nullptr, &g_rtv);
    bb->Release();
    if (FAILED(hr)) return false;
  }

  a->feature_level = static_cast<uint32_t>(fl_out);

  ID3DBlob *vsb = nullptr, *psb = nullptr, *err = nullptr;
  if (FAILED(pCompile(GPU_HLSL, std::strlen(GPU_HLSL), nullptr, nullptr, nullptr, "VSMain", "vs_4_0", 0, 0, &vsb, &err))) {
    if (err) err->Release();
    return false;
  }
  if (FAILED(pCompile(GPU_HLSL, std::strlen(GPU_HLSL), nullptr, nullptr, nullptr, "PSMain", "ps_4_0", 0, 0, &psb, &err))) {
    vsb->Release();
    if (err) err->Release();
    return false;
  }
  g_dev->CreateVertexShader(vsb->GetBufferPointer(), vsb->GetBufferSize(), nullptr, &g_vs);
  g_dev->CreatePixelShader(psb->GetBufferPointer(), psb->GetBufferSize(), nullptr, &g_ps);

  D3D11_INPUT_ELEMENT_DESC ied[2] = {
    { "POSITION", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
    { "COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 8, D3D11_INPUT_PER_VERTEX_DATA, 0 },
  };
  g_dev->CreateInputLayout(ied, 2, vsb->GetBufferPointer(), vsb->GetBufferSize(), &g_layout);
  vsb->Release();
  psb->Release();

  D3D11_BUFFER_DESC bd{};
  bd.ByteWidth = sizeof(gpu_vertex_t) * 6 * 256;
  bd.Usage = D3D11_USAGE_DYNAMIC;
  bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
  bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
  g_dev->CreateBuffer(&bd, nullptr, &g_vbuf);

  g_gpu_ready = (g_vs && g_ps && g_layout && g_vbuf && g_rtv);
  return g_gpu_ready;
}

static void unpack_bgra(uint32_t c, float out[4]) {
  out[0] = static_cast<float>((c >> 16) & 0xFFu) / 255.0f; /* R */
  out[1] = static_cast<float>((c >> 8) & 0xFFu) / 255.0f;  /* G */
  out[2] = static_cast<float>(c & 0xFFu) / 255.0f;         /* B */
  out[3] = static_cast<float>((c >> 24) & 0xFFu) / 255.0f; /* A */
}

static void release_gpu() {
  if (g_vbuf) { g_vbuf->Release(); g_vbuf = nullptr; }
  if (g_layout) { g_layout->Release(); g_layout = nullptr; }
  if (g_ps) { g_ps->Release(); g_ps = nullptr; }
  if (g_vs) { g_vs->Release(); g_vs = nullptr; }
  if (g_rtv) { g_rtv->Release(); g_rtv = nullptr; }
  if (g_offscreen) { g_offscreen->Release(); g_offscreen = nullptr; }
  if (g_swap) { g_swap->Release(); g_swap = nullptr; }
  if (g_ctx) { g_ctx->Release(); g_ctx = nullptr; }
  if (g_dev) { g_dev->Release(); g_dev = nullptr; }
  if (g_hwnd) { DestroyWindow(g_hwnd); g_hwnd = nullptr; }
  g_gpu_ready = false;
}
#endif

extern "C" {

B8G_STEALIFY_EXPORT const b8g_lo_info_t *b8g_mod_info(void) {
  return &g_info;
}

B8G_STEALIFY_EXPORT int32_t b8g_mod_init(void *arena_ptr, uint64_t arena_bytes) {
  if (!arena_ptr || arena_bytes < sizeof(stealify_gpu_arena_t)) return -1;
  g_arena = static_cast<stealify_gpu_arena_t *>(arena_ptr);
  g_arena->magic = B8G_STEALIFY_ABI_MAGIC;
  g_arena->quit = 0;
  return 0;
}

B8G_STEALIFY_EXPORT int64_t b8g_mod_step(uint32_t op, uint64_t arg) {
  (void)arg;
  if (!g_arena) return -1;

#if defined(_WIN32)
  /* op == 2: PROBE_ADAPTER (real hardware DXGI GPU info, zero window) */
  if (op == 2u) {
    probe_dxgi_adapter(g_arena);
    return g_arena->vendor_id ? 0 : -2;
  }
  if (op != 1u) return -1;
  if (g_arena->width == 0 || g_arena->height == 0) return -2;
  if (!init_d3d11_pipeline(g_arena)) return -3;

  if (g_hwnd) {
    MSG msg{};
    while (PeekMessageA(&msg, nullptr, 0, 0, PM_REMOVE)) {
      if (msg.message == WM_QUIT) g_arena->quit = 1;
      TranslateMessage(&msg);
      DispatchMessageA(&msg);
    }
    g_arena->is_visible = IsWindowVisible(g_hwnd) ? 1u : 0u;
    if (g_arena->quit) return 1;
  }

  float vp_w = static_cast<float>(g_arena->win_w && g_hwnd ? g_arena->win_w : g_arena->width);
  float vp_h = static_cast<float>(g_arena->win_h && g_hwnd ? g_arena->win_h : g_arena->height);
  D3D11_VIEWPORT vp{ 0.0f, 0.0f, vp_w, vp_h, 0.0f, 1.0f };
  g_ctx->RSSetViewports(1, &vp);
  g_ctx->OMSetRenderTargets(1, &g_rtv, nullptr);

  uint32_t count = g_arena->cmd_count <= 256u ? g_arena->cmd_count : 256u;
  gpu_vertex_t verts[6 * 256];
  uint32_t vcount = 0;
  float inv_w = 2.0f / static_cast<float>(g_arena->width);
  float inv_h = 2.0f / static_cast<float>(g_arena->height);

  for (uint32_t i = 0; i < count; i++) {
    const b8g_gpu_cmd_t &c = g_arena->cmds[i];
    if (c.op == 1u) { /* GPU_CLEAR */
      float col[4];
      unpack_bgra(c.color, col);
      g_ctx->ClearRenderTargetView(g_rtv, col);
    } else if (c.op == 2u && vcount + 6 <= 6 * 256) { /* GPU_RECT */
      float x0 = static_cast<float>(c.x) * inv_w - 1.0f;
      float y0 = 1.0f - static_cast<float>(c.y) * inv_h;
      float x1 = static_cast<float>(c.x + static_cast<int32_t>(c.w)) * inv_w - 1.0f;
      float y1 = 1.0f - static_cast<float>(c.y + static_cast<int32_t>(c.h)) * inv_h;
      float col[4];
      unpack_bgra(c.color, col);
      verts[vcount++] = { x0, y0, col[0], col[1], col[2], col[3] };
      verts[vcount++] = { x1, y0, col[0], col[1], col[2], col[3] };
      verts[vcount++] = { x1, y1, col[0], col[1], col[2], col[3] };
      verts[vcount++] = { x0, y0, col[0], col[1], col[2], col[3] };
      verts[vcount++] = { x1, y1, col[0], col[1], col[2], col[3] };
      verts[vcount++] = { x0, y1, col[0], col[1], col[2], col[3] };
    }
  }

  if (vcount > 0) {
    D3D11_MAPPED_SUBRESOURCE ms{};
    if (SUCCEEDED(g_ctx->Map(g_vbuf, 0, D3D11_MAP_WRITE_DISCARD, 0, &ms))) {
      std::memcpy(ms.pData, verts, sizeof(gpu_vertex_t) * vcount);
      g_ctx->Unmap(g_vbuf, 0);
    }
    UINT stride = sizeof(gpu_vertex_t), offset = 0;
    g_ctx->IASetInputLayout(g_layout);
    g_ctx->IASetVertexBuffers(0, 1, &g_vbuf, &stride, &offset);
    g_ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    g_ctx->VSSetShader(g_vs, nullptr, 0);
    g_ctx->PSSetShader(g_ps, nullptr, 0);
    g_ctx->Draw(vcount, 0);
  }

  if (g_swap) {
    g_swap->Present(1, 0);
  } else {
    g_ctx->Flush();
  }
  g_arena->frame_seq++;
  return g_arena->quit ? 1 : 0;
#else
  return -4;
#endif
}

B8G_STEALIFY_EXPORT void b8g_mod_close(void) {
#if defined(_WIN32)
  release_gpu();
#endif
  g_arena = nullptr;
}

} /* extern "C" */
