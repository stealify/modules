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
#include <unordered_set>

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

static bool ends_with(const std::string &s, const char *suf) {
  size_t sl = std::strlen(suf);
  return s.size() >= sl && s.compare(s.size() - sl, sl, suf) == 0;
}

/* Lightweight erasable-TypeScript stripper for .ts / .mts files.
 * Preserves strings, comments, and template literals (`asm\`...\``) verbatim. */
static std::string strip_erasable_ts(const std::string &src) {
  std::string out;
  out.reserve(src.size());
  const size_t n = src.size();
  size_t i = 0;

  auto is_id = [](char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
           (c >= '0' && c <= '9') || c == '_' || c == '$';
  };
  auto match_kw = [&](size_t pos, const char *kw) -> bool {
    size_t kl = std::strlen(kw);
    if (pos + kl > n || src.compare(pos, kl, kw) != 0) return false;
    if (pos > 0 && is_id(src[pos - 1])) return false;
    if (pos + kl < n && is_id(src[pos + kl])) return false;
    return true;
  };
  auto skip_ws = [&](size_t &p) {
    while (p < n && (src[p] == ' ' || src[p] == '\t' || src[p] == '\r' || src[p] == '\n')) {
      if (src[p] == '\n') out.push_back('\n');
      p++;
    }
  };
  auto skip_type_expr = [&](size_t &p) {
    int angle = 0, paren = 0, brace = 0, brack = 0;
    while (p < n) {
      char c = src[p];
      if (c == '<') angle++;
      else if (c == '>' && angle > 0) angle--;
      else if (c == '(') paren++;
      else if (c == ')') { if (paren == 0 && angle == 0 && brace == 0 && brack == 0) break; if (paren > 0) paren--; }
      else if (c == '{') { if (angle == 0 && paren == 0 && brace == 0 && brack == 0) break; brace++; }
      else if (c == '}') { if (brace == 0 && angle == 0 && paren == 0 && brack == 0) break; if (brace > 0) brace--; }
      else if (c == '[') brack++;
      else if (c == ']') { if (brack == 0) break; brack--; }
      else if (angle == 0 && paren == 0 && brace == 0 && brack == 0 &&
               (c == '=' || c == ',' || c == ';' || c == '\n')) break;
      if (c == '\n') out.push_back('\n');
      p++;
    }
  };

  int brace_depth = 0;
  int paren_depth = 0;
  std::string opener_stack;
  bool in_decl_head = false; /* after const/let/var/function/class field modifier */

  while (i < n) {
    char c = src[i];
    /* Line comment */
    if (c == '/' && i + 1 < n && src[i + 1] == '/') {
      while (i < n && src[i] != '\n') out.push_back(src[i++]);
      continue;
    }
    /* Block comment */
    if (c == '/' && i + 1 < n && src[i + 1] == '*') {
      out.push_back(src[i++]); out.push_back(src[i++]);
      while (i < n) {
        if (src[i] == '*' && i + 1 < n && src[i + 1] == '/') {
          out.push_back(src[i++]); out.push_back(src[i++]); break;
        }
        out.push_back(src[i++]);
      }
      continue;
    }
    /* Single/double-quoted string */
    if (c == '\'' || c == '"') {
      char q = c;
      out.push_back(src[i++]);
      while (i < n) {
        char sc = src[i++];
        out.push_back(sc);
        if (sc == '\\' && i < n) out.push_back(src[i++]);
        else if (sc == q) break;
      }
      continue;
    }
    /* Template literal (preserves asm`...` verbatim!) */
    if (c == '`') {
      out.push_back(src[i++]);
      while (i < n) {
        char tc = src[i++];
        out.push_back(tc);
        if (tc == '\\' && i < n) out.push_back(src[i++]);
        else if (tc == '`') break;
      }
      continue;
    }

    /* Strip `export ` keyword so .ts/.mts runs directly as a V8 script */
    if (brace_depth == 0 && match_kw(i, "export")) {
      i += 6;
      continue;
    }
    /* Strip top-level `interface Name { ... }` */
    if (brace_depth == 0 && match_kw(i, "interface")) {
      while (i < n && src[i] != '{') { if (src[i] == '\n') out.push_back('\n'); i++; }
      if (i < n && src[i] == '{') {
        int d = 1; i++;
        while (i < n && d > 0) {
          if (src[i] == '{') d++;
          else if (src[i] == '}') d--;
          if (src[i] == '\n') out.push_back('\n');
          i++;
        }
      }
      continue;
    }
    /* Strip top-level `type Name = ...;` */
    if (brace_depth == 0 && match_kw(i, "type")) {
      size_t p = i + 4;
      while (p < n && (src[p] == ' ' || src[p] == '\t')) p++;
      if (p < n && is_id(src[p])) {
        while (i < n && src[i] != ';' && src[i] != '\n') i++;
        if (i < n && src[i] == ';') i++;
        continue;
      }
    }
    /* Strip `readonly ` / `private ` / `public ` / `protected ` and mark field decl */
    if (match_kw(i, "readonly")) { i += 8; in_decl_head = true; continue; }
    if (match_kw(i, "private")) { i += 7; in_decl_head = true; continue; }
    if (match_kw(i, "public")) { i += 6; in_decl_head = true; continue; }
    if (match_kw(i, "protected")) { i += 9; in_decl_head = true; continue; }

    /* Track declaration heads for safe `: Type` stripping */
    if (match_kw(i, "const") || match_kw(i, "let") || match_kw(i, "var") || match_kw(i, "function")) {
      in_decl_head = true;
    }
    if (c == '(') { paren_depth++; opener_stack.push_back('('); }
    else if (c == ')') {
      if (paren_depth > 0) paren_depth--;
      if (!opener_stack.empty() && opener_stack.back() == '(') opener_stack.pop_back();
      out.push_back(src[i++]);
      /* Strip function return type `): RetType {` or `): { a: T } {` or `): RetType =>` */
      size_t p = i;
      while (p < n && (src[p] == ' ' || src[p] == '\t')) p++;
      if (p < n && src[p] == ':') {
        p++;
        while (p < n && (src[p] == ' ' || src[p] == '\t')) p++;
        if (p < n && src[p] == '{') {
          int d = 1; p++;
          while (p < n && d > 0) {
            if (src[p] == '{') d++;
            else if (src[p] == '}') d--;
            if (src[p] == '\n') out.push_back('\n');
            p++;
          }
        }
        skip_type_expr(p);
        i = p;
      }
      continue;
    } else if (c == '{') { brace_depth++; opener_stack.push_back('{'); in_decl_head = false; }
    else if (c == '}') {
      if (brace_depth > 0) brace_depth--;
      if (!opener_stack.empty() && opener_stack.back() == '{') opener_stack.pop_back();
    }
    else if (c == '=' || c == ';') { in_decl_head = false; }

    /* Strip `: Type` inside parameter lists (top of opener_stack == '(') or decl heads */
    bool in_param_list = !opener_stack.empty() && opener_stack.back() == '(';
    if (c == ':' && (in_param_list || in_decl_head)) {
      size_t p = i + 1;
      while (p < n && (src[p] == ' ' || src[p] == '\t')) p++;
      if (p < n && (is_id(src[p]) || src[p] == '{' || src[p] == '(' || src[p] == '[')) {
        size_t b = i;
        while (b > 0 && (src[b - 1] == ' ' || src[b - 1] == '\t')) b--;
        bool prev_ok = (b > 0 && (is_id(src[b - 1]) || src[b - 1] == '?'));
        if (prev_ok) {
          i++;
          skip_type_expr(i);
          continue;
        }
      }
    }

    /* Strip `as Type` assertions */
    if (match_kw(i, "as")) {
      size_t p = i + 2;
      while (p < n && (src[p] == ' ' || src[p] == '\t')) p++;
      if (p < n && is_id(src[p])) {
        i = p;
        skip_type_expr(i);
        continue;
      }
    }

    out.push_back(src[i++]);
  }
  return out;
}

static std::string dirname_of(const std::string &p) {
  auto pos = p.find_last_of("\\/");
  return pos == std::string::npos ? "." : p.substr(0, pos);
}

static std::string join_rel(const std::string &base_dir, const std::string &rel) {
  std::string joined = base_dir + PATH_SEP + rel;
#if defined(_WIN32)
  char full[MAX_PATH]{};
  if (GetFullPathNameA(joined.c_str(), MAX_PATH, full, nullptr) > 0) return std::string(full);
#endif
  return joined;
}

static std::string load_with_imports(const std::string &path, std::unordered_set<std::string> &seen) {
  std::string canon = join_rel(".", path);
  if (!seen.insert(canon).second) return {};
  std::ifstream ifs(path, std::ios::binary);
  if (!ifs) return {};
  std::ostringstream ss;
  ss << ifs.rdbuf();
  std::string raw = ss.str();
  if (ends_with(path, ".ts") || ends_with(path, ".mts")) {
    raw = strip_erasable_ts(raw);
  }
  std::string dir = dirname_of(path);
  std::string preamble;
  std::string body;
  std::istringstream lines(raw);
  std::string line;
  while (std::getline(lines, line)) {
    std::string trimmed = line;
    size_t s = trimmed.find_first_not_of(" \t\r");
    if (s != std::string::npos) trimmed = trimmed.substr(s);
    if (trimmed.rfind("import ", 0) == 0) {
      size_t from_pos = trimmed.find(" from ");
      if (from_pos != std::string::npos) {
        size_t q1 = trimmed.find_first_of("'\"", from_pos + 6);
        if (q1 != std::string::npos) {
          char q = trimmed[q1];
          size_t q2 = trimmed.find(q, q1 + 1);
          if (q2 != std::string::npos) {
            std::string spec = trimmed.substr(q1 + 1, q2 - q1 - 1);
            if (!spec.empty() && spec[0] == '.') {
              preamble += load_with_imports(join_rel(dir, spec), seen);
              preamble += "\n";
              body += "\n";
              continue;
            }
          }
        }
      }
    }
    body += line;
    body += "\n";
  }
  return preamble + body;
}

static int run_file(const std::string &path) {
  if (!file_exists(path)) {
    std::fprintf(stderr, "[stealify] FAIL: cannot read %s\n", path.c_str());
    return 1;
  }
  std::unordered_set<std::string> seen;
  std::string src = load_with_imports(path, seen);
  V8FfiRuntime rt;
  if (!rt.open()) {
    std::fprintf(stderr, "[stealify] FAIL: b8g-v8.dll not found next to stealify.exe\n");
    return 1;
  }
  int rc = rt.eval(src, path, false);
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
  const char *order[] = { "stealify.json", "stealify.ts", "stealify.mts" };
  for (const char *name : order) {
    std::string p = dir.empty() ? std::string(name) : (dir + PATH_SEP + name);
    if (file_exists(p)) return p;
  }
  return {};
}

static std::string json_extract_string(const std::string &json, const char *key) {
  std::string pat = std::string("\"") + key + "\"";
  size_t k = json.find(pat);
  if (k == std::string::npos) return {};
  size_t c = json.find(':', k + pat.size());
  if (c == std::string::npos) return {};
  size_t q1 = json.find('"', c + 1);
  if (q1 == std::string::npos) return {};
  size_t q2 = json.find('"', q1 + 1);
  if (q2 == std::string::npos) return {};
  return json.substr(q1 + 1, q2 - q1 - 1);
}

static int run_entry(const std::string &path) {
  if (ends_with(path, ".json")) {
    std::ifstream ifs(path, std::ios::binary);
    if (!ifs) return 1;
    std::ostringstream ss;
    ss << ifs.rdbuf();
    std::string body = ss.str();
    std::string entry = json_extract_string(body, "entry");
    if (!entry.empty()) {
      auto slash = path.find_last_of("\\/");
      std::string target = (slash == std::string::npos) ? entry : (path.substr(0, slash + 1) + entry);
      if (file_exists(target)) return run_file(target);
    }
    std::printf("%s\n", body.c_str());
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
