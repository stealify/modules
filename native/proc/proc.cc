/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * stealify/modules/native/proc/proc.cc — Process, System & CPU Affinity Module (`stealify-proc.dll`).
 * 4-symbol `B8G_STEALIFY_ABI`: op=1 SYS_INFO, 2 SET_AFFINITY, 3 EXEC_CAPTURE.
 */

#include "b8g-stealify-abi.h"
#include <cstdint>
#include <cstring>

#if defined(_WIN32)
  #define WIN32_LEAN_AND_MEAN
  #include <windows.h>
#endif

struct stealify_proc_arena_t {
  uint32_t magic;            /* [0] */
  uint32_t status;           /* [4] */
  uint32_t pid;              /* [8] */
  uint32_t cpu_count;        /* [12] */
  uint32_t exit_code;        /* [16] */
  uint32_t out_len;          /* [20] */
  uint64_t affinity_mask;    /* [24..31] */
  char     cmd[1024];        /* [32..1055] */
  char     output[65536];    /* [1056..66591] */
};

static stealify_proc_arena_t *g_a = nullptr;

static const b8g_lo_info_t g_info = {
  B8G_STEALIFY_ABI_MAGIC, B8G_STEALIFY_ABI_VER, 1u,
  static_cast<uint32_t>(sizeof(stealify_proc_arena_t)),
  "stealify-proc", "oci://stealify/modules/proc:1.0.0"
};

extern "C" {

B8G_STEALIFY_EXPORT const b8g_lo_info_t *b8g_mod_info(void) { return &g_info; }

B8G_STEALIFY_EXPORT int32_t b8g_mod_init(void *p, uint64_t n) {
  if (!p || n < sizeof(stealify_proc_arena_t)) return -1;
  g_a = static_cast<stealify_proc_arena_t *>(p);
  g_a->magic = B8G_STEALIFY_ABI_MAGIC;
  g_a->status = 0;
  return 0;
}

B8G_STEALIFY_EXPORT int64_t b8g_mod_step(uint32_t op, uint64_t arg) {
  if (!g_a) return -1;
#if defined(_WIN32)
  if (op == 1u) { /* SYS_INFO */
    SYSTEM_INFO si{};
    GetSystemInfo(&si);
    g_a->pid = static_cast<uint32_t>(GetCurrentProcessId());
    g_a->cpu_count = static_cast<uint32_t>(si.dwNumberOfProcessors);
    DWORD_PTR pm = 0, sm = 0;
    if (GetProcessAffinityMask(GetCurrentProcess(), &pm, &sm)) {
      g_a->affinity_mask = static_cast<uint64_t>(pm);
    }
    return 0;
  }
  if (op == 2u) { /* SET_AFFINITY */
    if (arg == 0) return -1;
    if (!SetProcessAffinityMask(GetCurrentProcess(), static_cast<DWORD_PTR>(arg))) return -1;
    g_a->affinity_mask = arg;
    return 0;
  }
  if (op == 3u) { /* EXEC_CAPTURE */
    SECURITY_ATTRIBUTES sa{ sizeof(sa), nullptr, TRUE };
    HANDLE hRead = nullptr, hWrite = nullptr;
    if (!CreatePipe(&hRead, &hWrite, &sa, 0)) return -1;
    SetHandleInformation(hRead, HANDLE_FLAG_INHERIT, 0);
    STARTUPINFOA si{}; si.cb = sizeof(si); si.dwFlags = STARTF_USESTDHANDLES;
    si.hStdOutput = hWrite; si.hStdError = hWrite;
    PROCESS_INFORMATION pi{};
    char cmd_mut[1024];
    std::memcpy(cmd_mut, g_a->cmd, sizeof(cmd_mut));
    cmd_mut[1023] = 0;
    BOOL ok = CreateProcessA(nullptr, cmd_mut, nullptr, nullptr, TRUE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi);
    CloseHandle(hWrite);
    if (!ok) { CloseHandle(hRead); return -2; }
    uint32_t total = 0;
    DWORD rd = 0;
    while (total + 1 < sizeof(g_a->output) &&
           ReadFile(hRead, g_a->output + total, static_cast<DWORD>(sizeof(g_a->output) - 1 - total), &rd, nullptr) && rd > 0) {
      total += rd;
    }
    g_a->output[total] = 0;
    g_a->out_len = total;
    CloseHandle(hRead);
    WaitForSingleObject(pi.hProcess, INFINITE);
    DWORD code = 1;
    GetExitCodeProcess(pi.hProcess, &code);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
    g_a->exit_code = code;
    return static_cast<int64_t>(code);
  }
#endif
  return -2;
}

B8G_STEALIFY_EXPORT void b8g_mod_close(void) { g_a = nullptr; }

} /* extern "C" */
