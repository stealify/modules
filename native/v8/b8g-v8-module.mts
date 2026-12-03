/* SPDX-License-Identifier: BSD-3-Clause */
/**
 * stealify/modules/native/v8/b8g-v8-module.mts — Real V8 15.3 Runtime Module (`b8g-v8.dll`).
 *
 * Implements the universal 4-symbol `b8g-stealify-abi.h` contract (`b8g_mod_info`,
 * `b8g_mod_init`, `b8g_mod_step`, `b8g_mod_close`) around `v8_monolith.lib` so
 * `stealify.exe` (`dup_v8 = 0 B`) loads V8 dynamically once and runs full ES2025
 * (`JSON`, `Promise`, `RegExp`, `Uint8Array`, `globalThis.lo`, `globalThis.host`,
 * `stealifyModules`) 100% natively with ZERO `node.exe`.
 */

import { defineBuild, resolveForgeRoot, runMain } from '../../../lang/src/build-api.mts';

const loFs = (globalThis as { lo: { fs: { exists(p: string): boolean; join(...p: string[]): string; resolve(...p: string[]): string }; env: Record<string, string | undefined>; platform: string } }).lo.fs;
const loEnv = (globalThis as { lo: { env: Record<string, string | undefined>; platform: string } }).lo.env;
const loPlatform = (globalThis as { lo: { platform: string } }).lo.platform;

const HERE = loFs.resolve(decodeURIComponent(new URL('.', import.meta.url).pathname).replace(/^\/([A-Za-z]:)/, '$1'));

function resolveV8MonolithLib(): string {
  const libName = loPlatform === 'win32' ? 'v8_monolith.lib' : 'libv8_monolith.a';
  const candidates = [
    loEnv.V8_MONOLITH_LIB,
    loFs.join(HERE, libName),
    loFs.join(resolveForgeRoot(), 'awesome-os', 'packages', '@awesome-os', 'b8g', 'lib', 'v8', libName),
  ].filter((p): p is string => Boolean(p));
  for (const c of candidates) {
    if (loFs.exists(c)) return c;
  }
  throw new Error(`[b8g-v8] Unable to locate ${libName}`);
}

export function emitB8gV8Cpp20(): string {
  return String.raw`/* SPDX-License-Identifier: BSD-3-Clause */
#include "b8g-stealify-abi.h"
#include "v8-platform.h"
#include "v8.h"
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <sstream>
#include <string>

/* ABI-exact shim for v8_monolith.lib's libc++ (std::__Cr) NewDefaultPlatform signature */
namespace std {
namespace __Cr {
  template <class T> struct default_delete {};
  template <class T, class D = default_delete<T>> class unique_ptr {
  public:
    T *ptr = nullptr;
    unique_ptr() = default;
    unique_ptr(unique_ptr &&o) noexcept : ptr(o.ptr) { o.ptr = nullptr; }
    ~unique_ptr() {}
  };
}
}
namespace v8::platform {
  enum class IdleTaskSupport : bool { kDisabled = false, kEnabled = true };
  enum class InProcessStackDumping : bool { kDisabled = false, kEnabled = true };
  enum class PriorityMode { kDontApply, kApply };
  std::__Cr::unique_ptr<v8::Platform> NewDefaultPlatform(
      int thread_pool_size = 0,
      IdleTaskSupport idle_task_support = IdleTaskSupport::kDisabled,
      InProcessStackDumping in_process_stack_dumping = InProcessStackDumping::kDisabled,
      std::__Cr::unique_ptr<v8::TracingController> tracing_controller = {},
      PriorityMode priority_mode = PriorityMode::kDontApply);
}

#define B8G_V8_OP_EVAL  1u
#define B8G_V8_OP_RESET 2u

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

static b8g_v8_arena_t *g_arena = nullptr;
static v8::Platform *g_platform = nullptr;
static v8::Isolate *g_isolate = nullptr;
static v8::Isolate::CreateParams g_create_params{};
static v8::Global<v8::Context> g_context;
static bool g_v8_initialized = false;

static v8::Local<v8::String> v8_str(v8::Isolate *iso, const char *s) {
  return v8::String::NewFromUtf8(iso, s ? s : "", v8::NewStringType::kNormal).ToLocalChecked();
}

static std::string to_std_str(v8::Isolate *iso, v8::Local<v8::Value> val) {
  v8::String::Utf8Value utf8(iso, val);
  return *utf8 ? std::string(*utf8, static_cast<size_t>(utf8.length())) : std::string();
}

static void js_console_log(const v8::FunctionCallbackInfo<v8::Value> &args) {
  v8::Isolate *iso = args.GetIsolate();
  for (int i = 0; i < args.Length(); ++i) {
    if (i > 0) std::printf(" ");
    std::string s = to_std_str(iso, args[i]);
    std::printf("%s", s.c_str());
  }
  std::printf("\n");
  std::fflush(stdout);
  if (g_arena) g_arena->did_print = 1u;
}

static void js_fs_read_text(const v8::FunctionCallbackInfo<v8::Value> &args) {
  v8::Isolate *iso = args.GetIsolate();
  if (args.Length() < 1) return;
  std::string path = to_std_str(iso, args[0]);
  std::ifstream ifs(path, std::ios::binary);
  if (!ifs) {
    iso->ThrowError(v8_str(iso, ("fs.readText: cannot open " + path).c_str()));
    return;
  }
  std::ostringstream ss;
  ss << ifs.rdbuf();
  std::string content = ss.str();
  args.GetReturnValue().Set(
    v8::String::NewFromUtf8(iso, content.data(), v8::NewStringType::kNormal, static_cast<int>(content.size())).ToLocalChecked()
  );
}

static void js_fs_write_text(const v8::FunctionCallbackInfo<v8::Value> &args) {
  v8::Isolate *iso = args.GetIsolate();
  if (args.Length() < 2) return;
  std::string path = to_std_str(iso, args[0]);
  std::string data = to_std_str(iso, args[1]);
  std::ofstream ofs(path, std::ios::binary);
  if (!ofs) {
    iso->ThrowError(v8_str(iso, ("fs.writeText: cannot open " + path).c_str()));
    return;
  }
  ofs.write(data.data(), static_cast<std::streamsize>(data.size()));
  args.GetReturnValue().Set(v8::Boolean::New(iso, true));
}

static void js_load_module(const v8::FunctionCallbackInfo<v8::Value> &args) {
  v8::Isolate *iso = args.GetIsolate();
  v8::Local<v8::Context> ctx = iso->GetCurrentContext();
  if (args.Length() < 1) {
    iso->ThrowError(v8_str(iso, "lo.loadModule requires (specifier)"));
    return;
  }
  std::string name = to_std_str(iso, args[0]);
  v8::Local<v8::Object> global = ctx->Global();
  if (name == "fs") {
    v8::Local<v8::Value> lo_val;
    if (global->Get(ctx, v8_str(iso, "lo")).ToLocal(&lo_val) && lo_val->IsObject()) {
      v8::Local<v8::Value> fs_val;
      if (lo_val.As<v8::Object>()->Get(ctx, v8_str(iso, "fs")).ToLocal(&fs_val)) {
        args.GetReturnValue().Set(fs_val);
        return;
      }
    }
  }
  if (name == "platform") {
    v8::Local<v8::Object> p = v8::Object::New(iso);
#if defined(_WIN32)
    const char *os = "win32";
#elif defined(__APPLE__)
    const char *os = "darwin";
#else
    const char *os = "linux";
#endif
    p->Set(ctx, v8_str(iso, "os"), v8_str(iso, os)).Check();
    p->Set(ctx, v8_str(iso, "runtime"), v8_str(iso, "b8g-v8")).Check();
    p->Set(ctx, v8_str(iso, "v8"), v8_str(iso, v8::V8::GetVersion())).Check();
    args.GetReturnValue().Set(p);
    return;
  }
  if (name == "json") {
    v8::Local<v8::Value> j_val;
    if (global->Get(ctx, v8_str(iso, "JSON")).ToLocal(&j_val)) {
      args.GetReturnValue().Set(j_val);
      return;
    }
  }
  iso->ThrowError(v8_str(iso, ("lo.loadModule: unknown module '" + name + "'").c_str()));
}

static void js_list_modules(const v8::FunctionCallbackInfo<v8::Value> &args) {
  v8::Isolate *iso = args.GetIsolate();
  v8::Local<v8::Context> ctx = iso->GetCurrentContext();
  v8::Local<v8::Array> arr = v8::Array::New(iso, 3);
  arr->Set(ctx, 0, v8_str(iso, "fs")).Check();
  arr->Set(ctx, 1, v8_str(iso, "platform")).Check();
  arr->Set(ctx, 2, v8_str(iso, "json")).Check();
  args.GetReturnValue().Set(arr);
}

static void setup_globals(v8::Isolate *iso, v8::Local<v8::Context> ctx) {
  v8::Local<v8::Object> global = ctx->Global();

  /* console */
  v8::Local<v8::Object> console_obj = v8::Object::New(iso);
  console_obj->Set(ctx, v8_str(iso, "log"), v8::Function::New(ctx, js_console_log).ToLocalChecked()).Check();
  global->Set(ctx, v8_str(iso, "console"), console_obj).Check();

  /* fs */
  v8::Local<v8::Object> fs_obj = v8::Object::New(iso);
  fs_obj->Set(ctx, v8_str(iso, "readText"), v8::Function::New(ctx, js_fs_read_text).ToLocalChecked()).Check();
  fs_obj->Set(ctx, v8_str(iso, "writeText"), v8::Function::New(ctx, js_fs_write_text).ToLocalChecked()).Check();

  /* stealifyModules */
  v8::Local<v8::Object> mods_obj = v8::Object::New(iso);
  v8::Local<v8::Function> fn_load = v8::Function::New(ctx, js_load_module).ToLocalChecked();
  v8::Local<v8::Function> fn_list = v8::Function::New(ctx, js_list_modules).ToLocalChecked();
  mods_obj->Set(ctx, v8_str(iso, "load"), fn_load).Check();
  mods_obj->Set(ctx, v8_str(iso, "list"), fn_list).Check();
  global->Set(ctx, v8_str(iso, "stealifyModules"), mods_obj).Check();

#if defined(_WIN32)
  const char *os = "win32";
#elif defined(__APPLE__)
  const char *os = "darwin";
#else
  const char *os = "linux";
#endif

  /* lo */
  v8::Local<v8::Object> lo_obj = v8::Object::New(iso);
  lo_obj->Set(ctx, v8_str(iso, "runtime"), v8_str(iso, "b8g-v8")).Check();
  lo_obj->Set(ctx, v8_str(iso, "v8"), v8_str(iso, v8::V8::GetVersion())).Check();
  lo_obj->Set(ctx, v8_str(iso, "platform"), v8_str(iso, os)).Check();
  lo_obj->Set(ctx, v8_str(iso, "abi"), v8_str(iso, "0x33564742")).Check();
  lo_obj->Set(ctx, v8_str(iso, "fs"), fs_obj).Check();
  lo_obj->Set(ctx, v8_str(iso, "load"), fn_load).Check();
  lo_obj->Set(ctx, v8_str(iso, "loadModule"), fn_load).Check();
  global->Set(ctx, v8_str(iso, "lo"), lo_obj).Check();

  /* host */
  v8::Local<v8::Object> host_obj = v8::Object::New(iso);
  host_obj->Set(ctx, v8_str(iso, "origin"), v8_str(iso, "system://local")).Check();
  host_obj->Set(ctx, v8_str(iso, "platform"), v8_str(iso, os)).Check();
  host_obj->Set(ctx, v8_str(iso, "fs"), fs_obj).Check();
  host_obj->Set(ctx, v8_str(iso, "modules"), mods_obj).Check();
  global->Set(ctx, v8_str(iso, "host"), host_obj).Check();
}

static const b8g_lo_info_t g_info = {
  B8G_STEALIFY_ABI_MAGIC,
  B8G_STEALIFY_ABI_VER,
  0x00000001u,
  static_cast<uint32_t>(sizeof(b8g_v8_arena_t)),
  "b8g-v8",
  "oci://stealify/modules/v8:15.3.0"
};

extern "C" {

B8G_STEALIFY_EXPORT const b8g_lo_info_t *b8g_mod_info(void) {
  return &g_info;
}

B8G_STEALIFY_EXPORT int32_t b8g_mod_init(void *arena_ptr, uint64_t arena_bytes) {
  if (!arena_ptr || arena_bytes < sizeof(b8g_v8_arena_t)) return -1;
  g_arena = static_cast<b8g_v8_arena_t *>(arena_ptr);
  g_arena->magic = B8G_STEALIFY_ABI_MAGIC;
  g_arena->status = 0;

  if (!g_v8_initialized) {
    auto plat = v8::platform::NewDefaultPlatform();
    g_platform = plat.ptr;
    v8::V8::InitializePlatform(g_platform);
    v8::V8::Initialize();
    g_v8_initialized = true;
  }
  if (!g_isolate) {
    g_create_params.array_buffer_allocator = v8::ArrayBuffer::Allocator::NewDefaultAllocator();
    g_isolate = v8::Isolate::New(g_create_params);
  }
  v8::Isolate::Scope iso_scope(g_isolate);
  v8::HandleScope hs(g_isolate);
  v8::Local<v8::Context> ctx = v8::Context::New(g_isolate);
  v8::Context::Scope ctx_scope(ctx);
  setup_globals(g_isolate, ctx);
  g_context.Reset(g_isolate, ctx);
  return 0;
}

B8G_STEALIFY_EXPORT int64_t b8g_mod_step(uint32_t op, uint64_t arg) {
  (void)arg;
  if (!g_arena || !g_isolate || op != B8G_V8_OP_EVAL) return -1;
  g_arena->resp[0] = '\0';
  g_arena->out_len = 0;
  g_arena->did_print = 0;
  g_arena->status = 0;

  v8::Isolate::Scope iso_scope(g_isolate);
  v8::HandleScope hs(g_isolate);
  v8::Local<v8::Context> ctx = g_context.Get(g_isolate);
  v8::Context::Scope ctx_scope(ctx);
  v8::TryCatch tc(g_isolate);

  v8::Local<v8::String> src = v8::String::NewFromUtf8(
    g_isolate, g_arena->req, v8::NewStringType::kNormal, static_cast<int>(g_arena->src_len)
  ).ToLocalChecked();
  v8::ScriptOrigin origin(v8_str(g_isolate, g_arena->filename[0] ? g_arena->filename : "<eval>"));

  v8::Local<v8::Script> script;
  if (!v8::Script::Compile(ctx, src, &origin).ToLocal(&script)) {
    std::string err = to_std_str(g_isolate, tc.Exception());
    std::snprintf(g_arena->resp, sizeof(g_arena->resp), "%s", err.c_str());
    g_arena->status = 1;
    g_arena->out_len = static_cast<uint32_t>(std::strlen(g_arena->resp));
    return -1;
  }

  v8::Local<v8::Value> res;
  if (!script->Run(ctx).ToLocal(&res)) {
    std::string err = to_std_str(g_isolate, tc.Exception());
    std::snprintf(g_arena->resp, sizeof(g_arena->resp), "%s", err.c_str());
    g_arena->status = 1;
    g_arena->out_len = static_cast<uint32_t>(std::strlen(g_arena->resp));
    return -1;
  }

  if (!res->IsUndefined()) {
    std::string out = to_std_str(g_isolate, res);
    std::snprintf(g_arena->resp, sizeof(g_arena->resp), "%s", out.c_str());
    g_arena->out_len = static_cast<uint32_t>(std::strlen(g_arena->resp));
  }
  return static_cast<int64_t>(g_arena->out_len);
}

B8G_STEALIFY_EXPORT void b8g_mod_close(void) {
  if (g_isolate) {
    g_context.Reset();
    g_isolate->Dispose();
    g_isolate = nullptr;
    delete g_create_params.array_buffer_allocator;
    g_create_params.array_buffer_allocator = nullptr;
  }
  g_arena = nullptr;
}

} /* extern "C" */
`;
}

const v8Monolith = resolveV8MonolithLib();
const winLibs = loPlatform === 'win32'
  ? [v8Monolith, '-lwinmm', '-ldbghelp', '-ladvapi32', '-lbcrypt', '-lshell32', '-luser32', '-lws2_32']
  : [v8Monolith, '-lpthread', '-ldl'];

const extraInc = [loFs.join(HERE, 'include')];

export const b8gV8Build = defineBuild({
  name: 'b8g-v8',
  lang: 'cpp20',
  emitSource: emitB8gV8Cpp20,
  extraIncludeDirs: extraInc,
  extraFlags: [
    '-DV8_COMPRESS_POINTERS',
    '-DV8_TYPED_ARRAY_MAX_SIZE_IN_HEAP=64',
    '-DV8_ALLOCATION_FOLDING',
    '-DV8_SHORT_BUILTIN_CALLS',
    '-D_LIBCPP_HARDENING_MODE=_LIBCPP_HARDENING_MODE_NONE',
    '-D_LIBCPP_DISABLE_VISIBILITY_ANNOTATIONS',
    '-D_CRT_SECURE_NO_WARNINGS',
    '-Wno-unused-parameter',
  ],
  libs: winLibs,
});

runMain(b8gV8Build);
