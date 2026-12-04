/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * stealify/modules/native/io/io.cc — Async Event Loop & Poller Module (`stealify-io.dll`).
 * 4-symbol `B8G_STEALIFY_ABI` over Windows IOCP (op=1 INIT, 2 POST, 3 POLL, 4 NOW_US).
 */

#include "b8g-stealify-abi.h"
#include <cstdint>

#if defined(_WIN32)
  #define WIN32_LEAN_AND_MEAN
  #include <windows.h>
#endif

struct stealify_io_event_t {
  uint64_t key;
  uint32_t bytes;
  uint32_t flags;
  uint64_t ts_us;
  uint64_t reserved;
};

struct stealify_io_arena_t {
  uint32_t magic;                  /* [0] */
  uint32_t status;                 /* [4] */
  uint32_t ready_count;            /* [8] */
  uint32_t timeout_ms;             /* [12] */
  uint64_t now_us;                 /* [16..23] */
  uint64_t iocp_handle;            /* [24..31] */
  stealify_io_event_t events[32];  /* [32..1055] */
};

static stealify_io_arena_t *g_a = nullptr;
#if defined(_WIN32)
static HANDLE g_iocp = nullptr;
static LARGE_INTEGER g_freq{};

static uint64_t monotonic_us() {
  if (g_freq.QuadPart == 0) QueryPerformanceFrequency(&g_freq);
  LARGE_INTEGER c{};
  QueryPerformanceCounter(&c);
  return (g_freq.QuadPart > 0) ? static_cast<uint64_t>((c.QuadPart * 1000000ll) / g_freq.QuadPart) : 0ull;
}
#endif

static const b8g_lo_info_t g_info = {
  B8G_STEALIFY_ABI_MAGIC, B8G_STEALIFY_ABI_VER, 1u,
  static_cast<uint32_t>(sizeof(stealify_io_arena_t)),
  "stealify-io", "oci://stealify/modules/io:1.0.0"
};

extern "C" {

B8G_STEALIFY_EXPORT const b8g_lo_info_t *b8g_mod_info(void) { return &g_info; }

B8G_STEALIFY_EXPORT int32_t b8g_mod_init(void *p, uint64_t n) {
  if (!p || n < sizeof(stealify_io_arena_t)) return -1;
  g_a = static_cast<stealify_io_arena_t *>(p);
  g_a->magic = B8G_STEALIFY_ABI_MAGIC;
  g_a->status = 0;
  return 0;
}

B8G_STEALIFY_EXPORT int64_t b8g_mod_step(uint32_t op, uint64_t arg) {
  if (!g_a) return -1;
#if defined(_WIN32)
  g_a->now_us = monotonic_us();
  if (op == 4u) return static_cast<int64_t>(g_a->now_us);
  if (op == 1u) { /* INIT_IOCP */
    if (!g_iocp) g_iocp = CreateIoCompletionPort(INVALID_HANDLE_VALUE, nullptr, 0, 0);
    if (!g_iocp) return -1;
    g_a->iocp_handle = reinterpret_cast<uint64_t>(g_iocp);
    return 0;
  }
  if (op == 2u) { /* POST_EVENT */
    if (!g_iocp) return -1;
    return PostQueuedCompletionStatus(g_iocp, 0, static_cast<ULONG_PTR>(arg), nullptr) ? 0 : -1;
  }
  if (op == 3u) { /* POLL */
    if (!g_iocp) return -1;
    uint32_t count = 0;
    DWORD timeout = g_a->timeout_ms;
    while (count < 32u) {
      DWORD bytes = 0;
      ULONG_PTR key = 0;
      LPOVERLAPPED ov = nullptr;
      BOOL ok = GetQueuedCompletionStatus(g_iocp, &bytes, &key, &ov, count == 0 ? timeout : 0);
      if (!ok && !ov) break;
      g_a->events[count].key = static_cast<uint64_t>(key);
      g_a->events[count].bytes = static_cast<uint32_t>(bytes);
      g_a->events[count].flags = ok ? 1u : 0u;
      g_a->events[count].ts_us = monotonic_us();
      count++;
    }
    g_a->ready_count = count;
    return static_cast<int64_t>(count);
  }
#endif
  return -2;
}

B8G_STEALIFY_EXPORT void b8g_mod_close(void) {
#if defined(_WIN32)
  if (g_iocp) { CloseHandle(g_iocp); g_iocp = nullptr; }
#endif
  g_a = nullptr;
}

} /* extern "C" */
