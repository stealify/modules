/* SPDX-License-Identifier: BSD-3-Clause */
/**
 * stealify/modules/native/v8/b8g-v8-module.mts — Pure FFI-Only V8 15.3 Runtime (`b8g-v8.dll`).
 *
 * Exposes ONLY the native FFI boundary to V8 (`globalThis.ffi` + `console.log`):
 *   - `ffi.open(path)`              -> BigInt handle (`LoadLibraryA` / `dlopen`)
 *   - `ffi.sym(handle, name)`       -> BigInt fn ptr (`GetProcAddress` / `dlsym`)
 *   - `ffi.close(handle)`           -> boolean (`FreeLibrary` / `dlclose`)
 *   - `ffi.call(fnPtr, ...args)`    -> BigInt result (0..4 int/BigInt/string/ArrayBuffer args)
 *   - `ffi.b8g(path)`               -> 4-symbol `b8g-stealify-abi.h` handle `{ info(), init(ab), step(op, arg), close() }`
 *   - `ffi.v8` / `ffi.platform`     -> runtime metadata
 *
 * ZERO `node:*` imports. ZERO hardcoded FS/module wrappers. Pure FFI boundary.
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
#include <string>

#if defined(_WIN32)
  #define WIN32_LEAN_AND_MEAN
  #include <windows.h>
  static uintptr_t os_dlopen(const char *p) { return reinterpret_cast<uintptr_t>(LoadLibraryA(p)); }
  static uintptr_t os_dlsym(uintptr_t h, const char *s) { return reinterpret_cast<uintptr_t>(GetProcAddress(reinterpret_cast<HMODULE>(h), s)); }
  static bool os_dlclose(uintptr_t h) { return h ? (FreeLibrary(reinterpret_cast<HMODULE>(h)) != 0) : false; }
#else
  #include <dlfcn.h>
  static uintptr_t os_dlopen(const char *p) { return reinterpret_cast<uintptr_t>(dlopen(p, RTLD_NOW | RTLD_LOCAL)); }
  static uintptr_t os_dlsym(uintptr_t h, const char *s) { return reinterpret_cast<uintptr_t>(dlsym(reinterpret_cast<void *>(h), s)); }
  static bool os_dlclose(uintptr_t h) { return h ? (dlclose(reinterpret_cast<void *>(h)) == 0) : false; }
#endif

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

static uintptr_t to_uptr(v8::Isolate *iso, v8::Local<v8::Value> val) {
  if (val->IsBigInt()) {
    bool lossless = false;
    return static_cast<uintptr_t>(val.As<v8::BigInt>()->Uint64Value(&lossless));
  }
  if (val->IsNumber()) {
    return static_cast<uintptr_t>(val->IntegerValue(iso->GetCurrentContext()).FromMaybe(0));
  }
  return 0;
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

static void js_ffi_open(const v8::FunctionCallbackInfo<v8::Value> &args) {
  v8::Isolate *iso = args.GetIsolate();
  if (args.Length() < 1) { iso->ThrowError(v8_str(iso, "ffi.open(path) required")); return; }
  std::string path = to_std_str(iso, args[0]);
  uintptr_t h = os_dlopen(path.c_str());
  args.GetReturnValue().Set(v8::BigInt::NewFromUnsigned(iso, static_cast<uint64_t>(h)));
}

static void js_ffi_sym(const v8::FunctionCallbackInfo<v8::Value> &args) {
  v8::Isolate *iso = args.GetIsolate();
  if (args.Length() < 2) { iso->ThrowError(v8_str(iso, "ffi.sym(handle, name) required")); return; }
  uintptr_t h = to_uptr(iso, args[0]);
  std::string name = to_std_str(iso, args[1]);
  uintptr_t fn = os_dlsym(h, name.c_str());
  args.GetReturnValue().Set(v8::BigInt::NewFromUnsigned(iso, static_cast<uint64_t>(fn)));
}

static void js_ffi_close(const v8::FunctionCallbackInfo<v8::Value> &args) {
  v8::Isolate *iso = args.GetIsolate();
  if (args.Length() < 1) { args.GetReturnValue().Set(v8::Boolean::New(iso, false)); return; }
  args.GetReturnValue().Set(v8::Boolean::New(iso, os_dlclose(to_uptr(iso, args[0]))));
}

static void js_ffi_call(const v8::FunctionCallbackInfo<v8::Value> &args) {
  v8::Isolate *iso = args.GetIsolate();
  if (args.Length() < 1) { iso->ThrowError(v8_str(iso, "ffi.call(fnPtr, ...args) required")); return; }
  uintptr_t fn_addr = to_uptr(iso, args[0]);
  if (!fn_addr) { iso->ThrowError(v8_str(iso, "ffi.call: null function pointer")); return; }

  std::string str_storage[4];
  uint64_t a[4] = {0, 0, 0, 0};
  int nargs = args.Length() - 1;
  if (nargs > 4) nargs = 4;
  for (int i = 0; i < nargs; ++i) {
    v8::Local<v8::Value> v = args[i + 1];
    if (v->IsString()) {
      str_storage[i] = to_std_str(iso, v);
      a[i] = reinterpret_cast<uint64_t>(str_storage[i].c_str());
    } else if (v->IsArrayBuffer()) {
      a[i] = reinterpret_cast<uint64_t>(v.As<v8::ArrayBuffer>()->Data());
    } else if (v->IsArrayBufferView()) {
      auto view = v.As<v8::ArrayBufferView>();
      a[i] = reinterpret_cast<uint64_t>(static_cast<uint8_t *>(view->Buffer()->Data()) + view->ByteOffset());
    } else {
      a[i] = static_cast<uint64_t>(to_uptr(iso, v));
    }
  }

  int64_t ret = 0;
  switch (nargs) {
    case 0: ret = reinterpret_cast<int64_t(*)()>(fn_addr)(); break;
    case 1: ret = reinterpret_cast<int64_t(*)(uint64_t)>(fn_addr)(a[0]); break;
    case 2: ret = reinterpret_cast<int64_t(*)(uint64_t, uint64_t)>(fn_addr)(a[0], a[1]); break;
    case 3: ret = reinterpret_cast<int64_t(*)(uint64_t, uint64_t, uint64_t)>(fn_addr)(a[0], a[1], a[2]); break;
    default: ret = reinterpret_cast<int64_t(*)(uint64_t, uint64_t, uint64_t, uint64_t)>(fn_addr)(a[0], a[1], a[2], a[3]); break;
  }
  args.GetReturnValue().Set(v8::BigInt::New(iso, ret));
}

struct B8gFfiMod {
  uintptr_t handle;
  b8g_mod_info_fn fn_info;
  b8g_mod_init_fn fn_init;
  b8g_mod_step_fn fn_step;
  b8g_mod_close_fn fn_close;
};

static constexpr v8::ExternalPointerTypeTag B8G_FFI_TAG = static_cast<v8::ExternalPointerTypeTag>(1);

static void js_b8g_info(const v8::FunctionCallbackInfo<v8::Value> &args) {
  v8::Isolate *iso = args.GetIsolate();
  v8::Local<v8::Context> ctx = iso->GetCurrentContext();
  auto *m = static_cast<B8gFfiMod *>(args.Data().As<v8::External>()->Value(B8G_FFI_TAG));
  const b8g_lo_info_t *mi = m->fn_info();
  v8::Local<v8::Object> o = v8::Object::New(iso);
  o->Set(ctx, v8_str(iso, "name"), v8_str(iso, mi->name)).Check();
  o->Set(ctx, v8_str(iso, "ociRef"), v8_str(iso, mi->oci_ref)).Check();
  o->Set(ctx, v8_str(iso, "magic"), v8::Integer::NewFromUnsigned(iso, mi->magic)).Check();
  o->Set(ctx, v8_str(iso, "abiVersion"), v8::Integer::NewFromUnsigned(iso, mi->abi_version)).Check();
  o->Set(ctx, v8_str(iso, "arenaMinBytes"), v8::Integer::NewFromUnsigned(iso, mi->arena_min_bytes)).Check();
  args.GetReturnValue().Set(o);
}

static void js_b8g_init(const v8::FunctionCallbackInfo<v8::Value> &args) {
  v8::Isolate *iso = args.GetIsolate();
  auto *m = static_cast<B8gFfiMod *>(args.Data().As<v8::External>()->Value(B8G_FFI_TAG));
  if (args.Length() < 1 || !args[0]->IsArrayBuffer()) {
    iso->ThrowError(v8_str(iso, "b8g.init(ArrayBuffer) required"));
    return;
  }
  auto ab = args[0].As<v8::ArrayBuffer>();
  int32_t rc = m->fn_init(ab->Data(), static_cast<uint64_t>(ab->ByteLength()));
  args.GetReturnValue().Set(v8::Integer::New(iso, rc));
}

static void js_b8g_step(const v8::FunctionCallbackInfo<v8::Value> &args) {
  v8::Isolate *iso = args.GetIsolate();
  auto *m = static_cast<B8gFfiMod *>(args.Data().As<v8::External>()->Value(B8G_FFI_TAG));
  uint32_t op = args.Length() >= 1 ? static_cast<uint32_t>(to_uptr(iso, args[0])) : 0u;
  uint64_t arg = args.Length() >= 2 ? static_cast<uint64_t>(to_uptr(iso, args[1])) : 0u;
  args.GetReturnValue().Set(v8::BigInt::New(iso, m->fn_step(op, arg)));
}

static void js_b8g_close(const v8::FunctionCallbackInfo<v8::Value> &args) {
  auto *m = static_cast<B8gFfiMod *>(args.Data().As<v8::External>()->Value(B8G_FFI_TAG));
  if (m->handle) {
    m->fn_close();
    os_dlclose(m->handle);
    m->handle = 0;
  }
}

static void js_ffi_b8g(const v8::FunctionCallbackInfo<v8::Value> &args) {
  v8::Isolate *iso = args.GetIsolate();
  v8::Local<v8::Context> ctx = iso->GetCurrentContext();
  if (args.Length() < 1) { iso->ThrowError(v8_str(iso, "ffi.b8g(dllPath) required")); return; }
  std::string path = to_std_str(iso, args[0]);
  uintptr_t h = os_dlopen(path.c_str());
  if (!h) { iso->ThrowError(v8_str(iso, ("ffi.b8g: cannot open " + path).c_str())); return; }

  auto *m = new B8gFfiMod{
    h,
    reinterpret_cast<b8g_mod_info_fn>(os_dlsym(h, "b8g_mod_info")),
    reinterpret_cast<b8g_mod_init_fn>(os_dlsym(h, "b8g_mod_init")),
    reinterpret_cast<b8g_mod_step_fn>(os_dlsym(h, "b8g_mod_step")),
    reinterpret_cast<b8g_mod_close_fn>(os_dlsym(h, "b8g_mod_close")),
  };
  if (!m->fn_info || !m->fn_init || !m->fn_step || !m->fn_close) {
    os_dlclose(h);
    delete m;
    iso->ThrowError(v8_str(iso, ("ffi.b8g: missing 4-symbol b8g-stealify-abi exports in " + path).c_str()));
    return;
  }
  v8::Local<v8::External> ext = v8::External::New(iso, m, B8G_FFI_TAG);
  v8::Local<v8::Object> o = v8::Object::New(iso);
  o->Set(ctx, v8_str(iso, "info"),  v8::Function::New(ctx, js_b8g_info,  ext).ToLocalChecked()).Check();
  o->Set(ctx, v8_str(iso, "init"),  v8::Function::New(ctx, js_b8g_init,  ext).ToLocalChecked()).Check();
  o->Set(ctx, v8_str(iso, "step"),  v8::Function::New(ctx, js_b8g_step,  ext).ToLocalChecked()).Check();
  o->Set(ctx, v8_str(iso, "close"), v8::Function::New(ctx, js_b8g_close, ext).ToLocalChecked()).Check();
  args.GetReturnValue().Set(o);
}

static void setup_globals(v8::Isolate *iso, v8::Local<v8::Context> ctx) {
  v8::Local<v8::Object> global = ctx->Global();

  v8::Local<v8::Object> console_obj = v8::Object::New(iso);
  console_obj->Set(ctx, v8_str(iso, "log"), v8::Function::New(ctx, js_console_log).ToLocalChecked()).Check();
  global->Set(ctx, v8_str(iso, "console"), console_obj).Check();

#if defined(_WIN32)
  const char *os = "win32";
#elif defined(__APPLE__)
  const char *os = "darwin";
#else
  const char *os = "linux";
#endif

  v8::Local<v8::Object> ffi_obj = v8::Object::New(iso);
  ffi_obj->Set(ctx, v8_str(iso, "open"),     v8::Function::New(ctx, js_ffi_open).ToLocalChecked()).Check();
  ffi_obj->Set(ctx, v8_str(iso, "sym"),      v8::Function::New(ctx, js_ffi_sym).ToLocalChecked()).Check();
  ffi_obj->Set(ctx, v8_str(iso, "close"),    v8::Function::New(ctx, js_ffi_close).ToLocalChecked()).Check();
  ffi_obj->Set(ctx, v8_str(iso, "call"),     v8::Function::New(ctx, js_ffi_call).ToLocalChecked()).Check();
  ffi_obj->Set(ctx, v8_str(iso, "b8g"),      v8::Function::New(ctx, js_ffi_b8g).ToLocalChecked()).Check();
  ffi_obj->Set(ctx, v8_str(iso, "v8"),       v8_str(iso, v8::V8::GetVersion())).Check();
  ffi_obj->Set(ctx, v8_str(iso, "platform"), v8_str(iso, os)).Check();
  ffi_obj->Set(ctx, v8_str(iso, "abi"),      v8_str(iso, "0x33564742")).Check();
  global->Set(ctx, v8_str(iso, "ffi"), ffi_obj).Check();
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

export const b8gV8Build = defineBuild({
  name: 'b8g-v8',
  lang: 'cpp20',
  emitSource: emitB8gV8Cpp20,
  extraIncludeDirs: [loFs.join(HERE, 'include')],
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
