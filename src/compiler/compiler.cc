/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * stealify/modules/native/compiler/compiler.cc — Native FFI Compiler Module (`stealify-cc.dll`).
 *
 * Implements the 4-symbol ABI contract (`b8g_mod_info`, `b8g_mod_init`,
 * `b8g_mod_step`, `b8g_mod_close`) so `stealify.exe` (pure V8 + globalThis.ffi)
 * compiles `CompileUnit` C11/C++20 sources natively to `.dll` / `.exe` / `.o`
 * with ZERO Node.js.
 *
 * Arena layout (`stealify_cc_arena_t`):
 *   [0..31]    header (magic, status, mode: 0=shared 1=exe, lang: 0=c11 1=cpp20, src_len, log_len)
 *   [32..287]  out_path[256]
 *   [288..543] compiler_path[256] (optional override; auto-resolves if empty)
 *   [544..1055] extra_flags[512]
 *   [1056..263199] src[262144]
 *   [263200..279583] log[16384]
 */

#include "b8g-stealify-abi.h"
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <string>

#if defined(_WIN32)
  #define WIN32_LEAN_AND_MEAN
  #include <windows.h>
#endif

struct stealify_cc_arena_t {
  uint32_t magic;
  uint32_t status;
  uint32_t mode;    /* 0 = shared (.dll/.so), 1 = exe, 2 = raw/uefi/mbr (flags only) */
  uint32_t lang;    /* 0 = c11, 1 = cpp20, 2 = asm (Intel-syntax x86_64/x86/arm64) */
  uint32_t src_len;
  uint32_t log_len;
  uint32_t reserved[2];
  char out_path[256];
  char compiler_path[256];
  char extra_flags[512];
  char src[262144];
  char log[16384];
};

static stealify_cc_arena_t *g_arena = nullptr;

static const b8g_lo_info_t g_info = {
  B8G_STEALIFY_ABI_MAGIC,
  B8G_STEALIFY_ABI_VER,
  0x00000001u,
  static_cast<uint32_t>(sizeof(stealify_cc_arena_t)),
  "stealify-cc",
  "oci://stealify/modules/compiler:1.0.0"
};

#if defined(_WIN32)
static bool file_exists(const std::string &p) {
  DWORD a = GetFileAttributesA(p.c_str());
  return a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_DIRECTORY) == 0;
}

static std::string resolve_compiler(const char *override_path) {
  if (override_path && override_path[0] && file_exists(override_path)) return override_path;
  char env_buf[MAX_PATH]{};
  DWORD n = GetEnvironmentVariableA("STEALIFY_CC", env_buf, MAX_PATH);
  if (n > 0 && n < MAX_PATH && file_exists(env_buf)) return env_buf;
  n = GetEnvironmentVariableA("B8G_CC", env_buf, MAX_PATH);
  if (n > 0 && n < MAX_PATH && file_exists(env_buf)) return env_buf;
  const char *cands[] = {
    "E:\\awesome-os-repositorys\\compiler\\out\\oci\\bin\\b8g-cc.exe",
    "clang.exe"
  };
  for (const char *c : cands) {
    if (file_exists(c)) return c;
  }
  return "clang.exe";
}

static int run_compile(stealify_cc_arena_t *a) {
  char tmp_dir[MAX_PATH]{};
  GetTempPathA(MAX_PATH, tmp_dir);
  std::string ext = (a->lang == 2) ? ".S" : ((a->lang == 1) ? ".cc" : ".c");
  std::string tmp_src = std::string(tmp_dir) + "stealify-unit-" + std::to_string(GetCurrentProcessId()) + ext;
  {
    std::ofstream ofs(tmp_src, std::ios::binary);
    if (!ofs) {
      std::snprintf(a->log, sizeof(a->log), "cannot write temp source %s", tmp_src.c_str());
      return 2;
    }
    ofs.write(a->src, static_cast<std::streamsize>(a->src_len));
  }

  std::string cc = resolve_compiler(a->compiler_path);
  std::string cmd = "\"" + cc + "\" ";
  if (a->lang == 2) {
    cmd += "-x assembler-with-cpp ";
  } else if (a->lang == 1) {
    cmd += "-std=c++20 -fno-exceptions -fno-rtti -O2 ";
  } else {
    cmd += "-std=c11 -O2 ";
  }
  if (a->mode == 0) cmd += "-shared -DB8G_SHARED ";
  if (a->extra_flags[0]) { cmd += a->extra_flags; cmd += " "; }
  cmd += "\"" + tmp_src + "\" -o \"" + std::string(a->out_path) + "\"";

  SECURITY_ATTRIBUTES sa{};
  sa.nLength = sizeof(sa);
  sa.bInheritHandle = TRUE;
  HANDLE hRead = nullptr, hWrite = nullptr;
  CreatePipe(&hRead, &hWrite, &sa, 0);
  SetHandleInformation(hRead, HANDLE_FLAG_INHERIT, 0);

  STARTUPINFOA si{};
  si.cb = sizeof(si);
  si.dwFlags = STARTF_USESTDHANDLES;
  si.hStdOutput = hWrite;
  si.hStdError = hWrite;

  PROCESS_INFORMATION pi{};
  BOOL ok = CreateProcessA(nullptr, cmd.data(), nullptr, nullptr, TRUE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi);
  CloseHandle(hWrite);
  if (!ok) {
    CloseHandle(hRead);
    DeleteFileA(tmp_src.c_str());
    std::snprintf(a->log, sizeof(a->log), "CreateProcessA failed for %s (err=%lu)", cc.c_str(), GetLastError());
    return 3;
  }

  size_t total = 0;
  DWORD rd = 0;
  while (total + 1 < sizeof(a->log) && ReadFile(hRead, a->log + total, static_cast<DWORD>(sizeof(a->log) - 1 - total), &rd, nullptr) && rd > 0) {
    total += rd;
  }
  a->log[total] = '\0';
  a->log_len = static_cast<uint32_t>(total);
  CloseHandle(hRead);

  WaitForSingleObject(pi.hProcess, INFINITE);
  DWORD code = 1;
  GetExitCodeProcess(pi.hProcess, &code);
  CloseHandle(pi.hProcess);
  CloseHandle(pi.hThread);
  DeleteFileA(tmp_src.c_str());
  return static_cast<int>(code);
}
#endif

extern "C" {

B8G_STEALIFY_EXPORT const b8g_lo_info_t *b8g_mod_info(void) {
  return &g_info;
}

B8G_STEALIFY_EXPORT int32_t b8g_mod_init(void *arena_ptr, uint64_t arena_bytes) {
  if (!arena_ptr || arena_bytes < sizeof(stealify_cc_arena_t)) return -1;
  g_arena = static_cast<stealify_cc_arena_t *>(arena_ptr);
  g_arena->magic = B8G_STEALIFY_ABI_MAGIC;
  g_arena->status = 0;
  return 0;
}

B8G_STEALIFY_EXPORT int64_t b8g_mod_step(uint32_t op, uint64_t arg) {
  (void)arg;
  if (!g_arena || op != 1u) return -1;
#if defined(_WIN32)
  int rc = run_compile(g_arena);
  g_arena->status = static_cast<uint32_t>(rc);
  return rc == 0 ? 0 : -rc;
#else
  return -2;
#endif
}

B8G_STEALIFY_EXPORT void b8g_mod_close(void) {
  g_arena = nullptr;
}

} /* extern "C" */
