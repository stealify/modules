/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * stealify/modules/cli/cli.cc — Pure FFI-Only `stealify.exe` (ZERO Node.js!).
 *
 * Linked ONLY against `b8g-stealify-abi.h`. Loads `b8g-v8.dll` (real V8 15.3
 * exposing ONLY `globalThis.ffi` + `console.log`) via 4-symbol FFI:
 *   - `-e` / `--eval "<js>"`  -> evaluate natively in V8, exit 0/1
 *   - `-p` / `--print "<js>"` -> evaluate natively in V8, print .toString()
 *   - `-v` / `--version`      -> print binary version
 *   - `<file.js|mjs|dir>`     -> run file (or `<dir>/stealify.js`) natively in V8
 *   - Default: `./stealify.js` -> `<exeDir>/stealify.js` -> native V8 REPL
 */

#include "b8g-stealify-abi.h"
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <string_view>

#if defined(_WIN32)
  #define WIN32_LEAN_AND_MEAN
  #include <windows.h>
  using LibHandle = HMODULE;
  static LibHandle lib_open(const char *p) { return LoadLibraryA(p); }
  static void *lib_sym(LibHandle h, const char *s) { return reinterpret_cast<void *>(GetProcAddress(h, s)); }
  static void lib_close(LibHandle h) { if (h) FreeLibrary(h); }
  static constexpr char PATH_SEP = '\\';
#else
  #include <dlfcn.h>
  #include <sys/stat.h>
  #include <unistd.h>
  using LibHandle = void *;
  static LibHandle lib_open(const char *p) { return dlopen(p, RTLD_NOW | RTLD_LOCAL); }
  static void *lib_sym(LibHandle h, const char *s) { return dlsym(h, s); }
  static void lib_close(LibHandle h) { if (h) dlclose(h); }
  static constexpr char PATH_SEP = '/';
#endif

struct b8g_v8_arena_t {
  uint32_t magic;
  uint32_t status;
  uint32_t src_len;
  uint32_t out_len;
  uint32_t did_print;
  uint32_t reserved[3];
  char filename[256];
  char req[262144];
  char resp[65536];
};

static bool file_exists(const std::string &p) {
#if defined(_WIN32)
  DWORD attr = GetFileAttributesA(p.c_str());
  return (attr != INVALID_FILE_ATTRIBUTES) && ((attr & FILE_ATTRIBUTE_DIRECTORY) == 0);
#else
  struct stat st{};
  return stat(p.c_str(), &st) == 0 && S_ISREG(st.st_mode);
#endif
}

static bool dir_exists(const std::string &p) {
#if defined(_WIN32)
  DWORD attr = GetFileAttributesA(p.c_str());
  return (attr != INVALID_FILE_ATTRIBUTES) && ((attr & FILE_ATTRIBUTE_DIRECTORY) != 0);
#else
  struct stat st{};
  return stat(p.c_str(), &st) == 0 && S_ISDIR(st.st_mode);
#endif
}

static std::string exe_dir() {
#if defined(_WIN32)
  char buf[MAX_PATH]{};
  DWORD n = GetModuleFileNameA(nullptr, buf, MAX_PATH);
  if (n == 0 || n >= MAX_PATH) return ".";
  std::string s(buf, n);
  auto pos = s.find_last_of("\\/");
  return pos == std::string::npos ? "." : s.substr(0, pos);
#else
  return ".";
#endif
}

struct V8FfiRuntime {
  LibHandle lib = nullptr;
  b8g_mod_init_fn fn_init = nullptr;
  b8g_mod_step_fn fn_step = nullptr;
  b8g_mod_close_fn fn_close = nullptr;
  b8g_v8_arena_t *arena = nullptr;
  std::string name;

  bool open() {
    std::string dir = exe_dir();
#if defined(_WIN32)
    const char *engines[] = { "b8g-v8.dll", "ecma-script-vm-eval.dll" };
#else
    const char *engines[] = { "libb8g-v8.so", "libecma-script-vm-eval.so" };
#endif
    for (const char *eng : engines) {
      std::string p = dir + PATH_SEP + eng;
      lib = lib_open(p.c_str());
      if (lib) { name = eng; break; }
    }
    if (!lib) return false;
    fn_init  = reinterpret_cast<b8g_mod_init_fn>(lib_sym(lib, "b8g_mod_init"));
    fn_step  = reinterpret_cast<b8g_mod_step_fn>(lib_sym(lib, "b8g_mod_step"));
    fn_close = reinterpret_cast<b8g_mod_close_fn>(lib_sym(lib, "b8g_mod_close"));
    if (!fn_init || !fn_step || !fn_close) { close(); return false; }
    arena = static_cast<b8g_v8_arena_t *>(std::calloc(1, sizeof(b8g_v8_arena_t)));
    if (!arena || fn_init(arena, sizeof(b8g_v8_arena_t)) != 0) { close(); return false; }
    return true;
  }

  int eval(const std::string &src, const std::string &filename, bool always_print) {
    if (!arena || src.size() >= sizeof(arena->req)) return 1;
    std::snprintf(arena->filename, sizeof(arena->filename), "%s", filename.c_str());
    std::memcpy(arena->req, src.data(), src.size());
    arena->req[src.size()] = '\0';
    arena->src_len = static_cast<uint32_t>(src.size());
    int64_t rc = fn_step(1u, 0u);
    if (rc < 0 || arena->status != 0) {
      std::fprintf(stderr, "[stealify:%s] ERROR: %s\n", filename.c_str(), arena->resp);
      return 1;
    }
    if (always_print) {
      std::printf("%s\n", arena->out_len > 0 ? arena->resp : "undefined");
    } else if (arena->out_len > 0 && !arena->did_print) {
      std::printf("%s\n", arena->resp);
    }
    return 0;
  }

  void close() {
    if (fn_close && arena) fn_close();
    if (arena) { std::free(arena); arena = nullptr; }
    if (lib) { lib_close(lib); lib = nullptr; }
  }
};

static int run_file(const std::string &path) {
  std::ifstream ifs(path, std::ios::binary);
  if (!ifs) {
    std::fprintf(stderr, "[stealify] FAIL: cannot read %s\n", path.c_str());
    return 1;
  }
  std::ostringstream ss;
  ss << ifs.rdbuf();
  V8FfiRuntime rt;
  if (!rt.open()) {
    std::fprintf(stderr, "[stealify] FAIL: b8g-v8.dll not found next to stealify.exe\n");
    return 1;
  }
  int rc = rt.eval(ss.str(), path, false);
  rt.close();
  return rc;
}

static int run_repl() {
  V8FfiRuntime rt;
  if (!rt.open()) {
    std::fprintf(stderr, "[stealify] FAIL: b8g-v8.dll not found next to stealify.exe\n");
    return 1;
  }
  std::printf("stealify 2.0.0 FFI REPL (%s · b8g-stealify-abi 0x%08X) — .exit to quit\n",
              rt.name.c_str(), B8G_STEALIFY_ABI_MAGIC);
  std::string line;
  while (true) {
    std::printf("stealify> ");
    std::fflush(stdout);
    if (!std::getline(std::cin, line)) break;
    if (line == ".exit" || line == "exit" || line == "quit") break;
    if (line.empty()) continue;
    rt.eval(line, "<repl>", true);
  }
  rt.close();
  return 0;
}

static std::string resolve_folder_entry(const std::string &dir) {
  const char *order[] = { "stealify.json", "stealify.ts", "stealify.mts", "stealify.js" };
  for (const char *name : order) {
    std::string p = dir.empty() ? std::string(name) : (dir + PATH_SEP + name);
    if (file_exists(p)) return p;
  }
  return {};
}

static int run_entry(const std::string &path) {
  if (path.size() >= 5 && path.substr(path.size() - 5) == ".json") {
    std::ifstream ifs(path, std::ios::binary);
    if (!ifs) return 1;
    std::ostringstream ss;
    ss << ifs.rdbuf();
    std::printf("%s\n", ss.str().c_str());
    return 0;
  }
  return run_file(path);
}

#ifndef B8G_SHARED
int main(int argc, char **argv) {
  if (argc >= 2) {
    std::string_view arg1(argv[1]);
    if (arg1 == "-v" || arg1 == "--version") {
      std::printf("stealify 2.0.0 (pure FFI · b8g-v8.dll · .json>.ts>.mts)\n");
      return 0;
    }
    if (arg1 == "-e" || arg1 == "--eval" || arg1 == "-p" || arg1 == "--print") {
      bool always_print = (arg1 == "-p" || arg1 == "--print");
      if (argc < 3) {
        std::fprintf(stderr, "Usage: stealify %.*s \"<js>\"\n", static_cast<int>(arg1.size()), arg1.data());
        return 1;
      }
      V8FfiRuntime rt;
      if (!rt.open()) {
        std::fprintf(stderr, "[stealify] FAIL: b8g-v8.dll not found next to stealify.exe\n");
        return 1;
      }
      int rc = rt.eval(argv[2], always_print ? "<print>" : "<eval>", always_print);
      rt.close();
      return rc;
    }
    std::string target(arg1);
    if (dir_exists(target)) {
      std::string entry = resolve_folder_entry(target);
      if (!entry.empty()) return run_entry(entry);
    }
    if (file_exists(target)) {
      return run_entry(target);
    }
  }

  std::string cwd_entry = resolve_folder_entry("");
  if (!cwd_entry.empty()) return run_entry(cwd_entry);
  std::string exe_entry = resolve_folder_entry(exe_dir());
  if (!exe_entry.empty()) return run_entry(exe_entry);
  return run_repl();
}
#endif
