/* ============================================================================
 * lo.cc - Core Engine Bridge for the 'lo' Runtime
 * ============================================================================
 *
 * WHAT IS THIS FILE?
 * ------------------
 * This file serves as the primary bridge between Google's V8 JavaScript
 * engine and the low-level 'ABI' runtime. It handles initializing V8,
 * spinning up and tearing down JavaScript execution environments (Isolates
 * and Contexts), compiling and evaluating ECMAScript (ES) modules, exposing
 * high-performance C/C++ primitives to JavaScript (via both standard V8
 * callbacks and V8 Fast API Calls), and implementing the 'LO-ABI' C bridge
 * so that native modules can interface with the runtime without tight coupling
 * to V8's internal C++ classes.
 *
 * ----------------------------------------------------------------------------
 * ESSENTIAL V8 CONCEPTS FOR NEWCOMERS
 * ----------------------------------------------------------------------------
 * If you are new to V8 or embedding JavaScript engines in C++, here are the
 * fundamental concepts you need to understand this codebase:
 *
 * 1. ISOLATE (v8::Isolate):
 *    - An Isolate represents an entirely independent instance of the V8 VM.
 *    - It owns its own managed heap, garbage collector (GC), call stack,
 *      and JIT compiler (Ignition/Sparkplug/Maglev/TurboFan).
 *    - Two Isolates NEVER share memory directly and can run completely in
 *      parallel on separate OS threads without taking any global VM locks.
 *    - In 'lo', you can spawn multiple Isolates to run worker threads or
 *      isolated tasks concurrently.
 *
 * 2. CONTEXT (v8::Context):
 *    - A Context represents a sandboxed JavaScript execution environment
 *      inside an Isolate.
 *    - It provides a global object (the 'globalThis' or 'global' in JS) and
 *      all the built-in JavaScript intrinsics (Object, Array, Promise, etc.).
 *    - A single Isolate can have multiple Contexts (e.g. for security
 *      isolation or iframe-like sandboxes). In 'lo', each isolate typically
 *      creates at least one Context where 'lo' and user scripts execute.
 *
 * 3. HANDLES & SCOPES (Local<T>, Global<T>, HandleScope):
 *    - V8 objects live on a garbage-collected heap. Because the GC can move
 *      objects during compaction, C++ code CANNOT hold raw C++ pointers
 *      directly to JS objects (e.g. no `v8::Object*`).
 *    - Instead, C++ holds "handles":
 *        * Local<T>: A short-lived handle managed on the C++ stack. Its
 *          lifetime is bound to an active `v8::HandleScope`. When the
 *          HandleScope goes out of scope, the GC is free to collect the
 *          underlying JS object if no other references exist.
 *        * Global<T> (or Persistent<T>): A persistent handle that survives
 *          across multiple HandleScopes and C++ function calls. It keeps the
 *          JS object alive until explicitly cleared via `.Reset()`.
 *        * HandleScope: An RAII stack object. Every C++ function called by
 *          or calling into V8 must have a HandleScope active to contain any
 *          Local handles it creates.
 *
 * 4. TEMPLATES (ObjectTemplate, FunctionTemplate):
 *    - Templates are blueprints for creating JavaScript objects and functions
 *      before an actual Context is created.
 *    - FunctionTemplate: Blueprint for a JavaScript function that delegates
 *      calls to a C++ callback function.
 *    - ObjectTemplate: Blueprint for an object (like the global object or
 *      the 'lo' runtime object), defining which properties, functions, and
 *      accessors (getters/setters) will exist on instances created from it.
 *
 * 5. V8 FAST API CALLS (v8::CFunction, v8-fast-api-calls.h):
 *    - Standard V8 callbacks ("Slow Callbacks") take a
 * `FunctionCallbackInfo<Value>&`. V8 must box arguments into JS handles, check
 * types dynamically, and switch stack frames. This incurs measurable overhead
 * for high-frequency operations like reading timestamps, memory copies, or
 * syscalls.
 *    - Fast API Calls allow V8's optimizing JIT compilers (TurboFan/Maglev)
 *      to emit direct machine-code CALL instructions directly to raw C/C++
 *      functions (passing raw integers, pointers, and floats in CPU registers).
 *    - If JIT optimization isn't ready or argument types don't match, V8
 *      gracefully falls back to the slow callback.
 *
 * 6. MEMORY & BACKING STORES (ArrayBuffer, SharedArrayBuffer):
 *    - JavaScript TypedArrays (Uint8Array, etc.) wrap an ArrayBuffer.
 *    - An ArrayBuffer's raw memory is held in a `v8::BackingStore`.
 *    - 'lo' leverages `ArrayBuffer::NewBackingStore` with custom deleters
 *      (like `EmptyDeleter` or `FreeMemory`) to wrap arbitrary system memory
 *      (e.g., mmap'd regions, network buffers, native structs) into JS
 *      TypedArrays without any copying!
 *
 * 7. ECMASCRIPT (ES) MODULES:
 *    - Standard JS modules have a three-phase lifecycle:
 *        1) Parse/Compile: Source text is parsed into a `v8::Module`.
 *        2) Instantiate: Dependencies (`import` statements) are resolved
 *           and linked via the `OnModuleInstantiate` callback.
 *        3) Evaluate: Top-level module code is executed.
 * ============================================================================
 */

#include "v8_binding.h"
#include "v8_snapshot.h"
#include <map>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

extern "C" int ts_strip_types(const char* src, size_t src_len, char* dest, size_t dest_len);

#if defined(B8G_EMBED_SNAPSHOT) || defined(LO_EMBED_SNAPSHOT)
extern char _binary_snapshot_bin_start[];
extern char _binary_snapshot_bin_end[];
#endif

#if !defined _WIN32 && !defined __CYGWIN__
#include <signal.h>
#include <stdlib.h>
#include <string.h>
#endif

#if defined(COMPONENT_BINDINGS) || defined(LO_BINDINGS) ||                     \
    defined(NODE_MODULE) || defined(NODE_GYP_MODULE_NAME)
// When compiling as a Node.js addon or shared library, CFunctionInfo/CFunction
// definitions are not exported from node.lib on Windows. We provide fallback
// constructor definitions here so that Fast API symbols link properly.
v8::CFunctionInfo::CFunctionInfo(const v8::CTypeInfo &return_info,
                                 unsigned int arg_count,
                                 const v8::CTypeInfo *arg_info,
                                 v8::CFunctionInfo::Int64Representation repr)
    : return_info_(return_info), repr_(repr), arg_count_(arg_count),
      arg_info_(arg_info) {}

const v8::CTypeInfo &v8::CFunctionInfo::ArgumentInfo(unsigned int index) const {
  return arg_info_[index];
}

v8::CFunction::CFunction(const void *address,
                         const v8::CFunctionInfo *type_info)
    : address_(address), type_info_(type_info) {}
#endif

/* ============================================================================
 * MARK: LO-ABI C Bridge Implementation
 * ============================================================================
 * The LO-ABI provides a stable, pure-C interface (Application Binary Interface)
 * that allows native extensions and external plugins to interface with 'lo'
 * without having to link against V8's C++ mangled symbols or depend on specific
 * V8 C++ header versions.
 *
 * Native plugins declare methods and constants using a function pointer table
 * (`v8_api_t`), while this bridge translates those requests into the
 * corresponding V8 ObjectTemplate, FunctionTemplate, or Value operations.
 * ============================================================================
 */

// Global pools to keep dynamically created Fast API call metadata alive for the
// process lifetime. V8 requires CTypeInfo and CFunctionInfo pointers to stay
// valid as long as JIT code may invoke them.
static std::vector<v8::CTypeInfo *> *g_fast_call_ctypes = nullptr;
static std::vector<v8::CFunctionInfo *> *g_fast_call_infos = nullptr;
static std::map<int, std::string> g_module_names;

/**
 * ComponentTypeToV8CType:
 * Maps Component ABI portable type definitions (component_type_t) to V8's internal JIT type
 * enum (v8::CTypeInfo::Type).
 *
 * Why this matters:
 * When V8 compiles a JavaScript function into machine code using TurboFan or
 * Maglev, it needs to know the exact ABI types (e.g. 32-bit int in register
 * EDI, 64-bit int in RDI, double in XMM0) so it can emit direct assembly CALL
 * instructions without JS boxing overhead.
 */
static v8::CTypeInfo::Type ComponentTypeToV8CType(int t) {
  switch (t) {
  case COMPONENT_TYPE_VOID:
    return v8::CTypeInfo::Type::kVoid;
  case COMPONENT_TYPE_BOOL:
    return v8::CTypeInfo::Type::kBool;
  case COMPONENT_TYPE_I8:
  case COMPONENT_TYPE_I16:
  case COMPONENT_TYPE_I32:
    return v8::CTypeInfo::Type::kInt32;
  case COMPONENT_TYPE_U8:
  case COMPONENT_TYPE_U16:
  case COMPONENT_TYPE_U32:
    return v8::CTypeInfo::Type::kUint32;
  case COMPONENT_TYPE_I64:
    return v8::CTypeInfo::Type::kInt64;
  case COMPONENT_TYPE_U64:
    return v8::CTypeInfo::Type::kUint64;
  case COMPONENT_TYPE_F32:
    return v8::CTypeInfo::Type::kFloat32;
  case COMPONENT_TYPE_F64:
    return v8::CTypeInfo::Type::kFloat64;
  case COMPONENT_TYPE_POINTER:
  case COMPONENT_TYPE_BUFFER:
  case COMPONENT_TYPE_U32ARRAY:
  case COMPONENT_TYPE_CAPABILITY:
  case COMPONENT_TYPE_PROMISE_CAP:
    return v8::CTypeInfo::Type::kUint64;
  case COMPONENT_TYPE_STRING:
    return v8::CTypeInfo::Type::kSeqOneByteString;
  default:
    return v8::CTypeInfo::Type::kVoid;
  }
}

// Backward-compatible alias for any legacy callers
static inline v8::CTypeInfo::Type LoTypeToV8CType(int t) {
  return ComponentTypeToV8CType(t);
}

/**
 * v8_api_create_module:
 * Allocates a new module descriptor for a native plugin.
 * Creates a fresh V8 ObjectTemplate that serves as the blueprint for the
 * module's exports.
 */
static v8_module_t *v8_api_create_module(v8_env_t *env, const char *name) {
  v8::Isolate *isolate = env ? env->isolate : v8::Isolate::GetCurrent();
  v8_module_t *mod = new v8_module_t();
  mod->isolate = isolate;
  mod->target_template = v8::ObjectTemplate::New(isolate);
  mod->is_template = true;
  return mod;
}

/**
 * v8_api_set_submodule:
 * Attaches a nested submodule template or object onto a parent module.
 * E.g., creates hierarchical namespaces like `lo.core` or `crypto.constants`.
 */
static void v8_api_set_submodule(v8_module_t *target, const char *name,
                                 v8_module_t *submod) {
  if (!target || !submod)
    return;
  v8::Isolate *isolate = target->isolate;
  v8::Local<v8::String> key =
      v8::String::NewFromUtf8(isolate, name, v8::NewStringType::kInternalized)
          .ToLocalChecked();
  if (target->is_template) {
    if (submod->is_template) {
      target->target_template->Set(key, submod->target_template);
    } else {
      target->target_template->Set(key, submod->target_object);
    }
  } else if (!target->target_object.IsEmpty()) {
    v8::Local<v8::Context> ctx = isolate->GetCurrentContext();
    if (submod->is_template) {
      target->target_object
          ->Set(ctx, key,
                submod->target_template->NewInstance(ctx).ToLocalChecked())
          .Check();
    } else {
      target->target_object->Set(ctx, key, submod->target_object).Check();
    }
  }
}

/**
 * v8_api_slow_callback_adapter:
 * Bridge adapter between V8's C++ callback mechanism and pure-C LO-ABI function
 * pointers.
 *
 * How it works:
 * 1. When JS code executes a function, V8 invokes this adapter with
 * `FunctionCallbackInfo<v8::Value>`.
 * 2. `info.Data()` carries the user's C function pointer wrapped in a
 * `v8::External`.
 * 3. We unpack the pointer (`v8_callback_fn`) and invoke it with `v8_args_t`.
 */
static void
v8_api_slow_callback_adapter(const v8::FunctionCallbackInfo<v8::Value> &info) {
  v8_args_t args;
  args.info = &info;
  v8::Local<v8::External> ext = info.Data().As<v8::External>();
#if B8G_V8_EXTERNAL_TAG
  v8_callback_fn fn = reinterpret_cast<v8_callback_fn>(
      ext->Value(v8::kExternalPointerTypeTagDefault));
#else
  v8_callback_fn fn = reinterpret_cast<v8_callback_fn>(ext->Value());
#endif
  if (fn)
    fn(&args);
}

/* ============================================================================
 * MARK: External Reference Table for V8 Snapshot Support
 * ============================================================================
 */
static std::vector<intptr_t> g_external_references;
static std::vector<intptr_t> g_external_references_table;
static std::mutex g_external_refs_mutex;

void v8::register_external_reference(intptr_t ref) {
  if (ref == 0)
    return;
  std::lock_guard<std::mutex> lock(g_external_refs_mutex);
  for (intptr_t existing : g_external_references) {
    if (existing == ref)
      return;
  }
  g_external_references.push_back(ref);
  g_external_references_table.clear();
}

extern "C" void v8_register_external_reference(intptr_t ref) {
  v8::register_external_reference(ref);
}

/**
 * v8_api_set_method:
 * Registers a standard C callback function under `name` on the module.
 * Creates a V8 `FunctionTemplate` that invokes `v8_api_slow_callback_adapter`
 * with the C function pointer passed as external data.
 */
static void v8_api_set_method(v8_module_t *mod, const char *name,
                              v8_callback_fn fn) {
  if (!mod || !fn)
    return;
  v8::register_external_reference(
      reinterpret_cast<intptr_t>(v8_api_slow_callback_adapter));
  v8::register_external_reference(reinterpret_cast<intptr_t>(fn));
  v8::Isolate *isolate = mod->isolate;
#if B8G_V8_EXTERNAL_TAG
  v8::Local<v8::External> data =
      v8::External::New(isolate, reinterpret_cast<void *>(fn),
                        v8::kExternalPointerTypeTagDefault);
#else
  v8::Local<v8::External> data =
      v8::External::New(isolate, reinterpret_cast<void *>(fn));
#endif
  v8::Local<v8::FunctionTemplate> ft =
      v8::FunctionTemplate::New(isolate, v8_api_slow_callback_adapter, data);
  v8::Local<v8::String> key =
      v8::String::NewFromUtf8(isolate, name, v8::NewStringType::kInternalized)
          .ToLocalChecked();
  if (mod->is_template) {
    mod->target_template->Set(key, ft);
  } else if (!mod->target_object.IsEmpty()) {
    v8::Local<v8::Context> ctx = isolate->GetCurrentContext();
    mod->target_object->Set(ctx, key, ft->GetFunction(ctx).ToLocalChecked())
        .Check();
  }
}

/**
 * v8_api_set_fast_method:
 * Registers a V8 Fast API Call method on the module.
 *
 * Fast API Calls require TWO implementations:
 * 1) A fast C function pointer (`fast_fn`): called directly by V8's JIT
 * compiler using CPU registers. 2) A slow fallback function pointer
 * (`slow_fn`): called during interpreter execution (Ignition) or when argument
 * types don't match the optimized signature.
 *
 * Here, we construct parameter and return type signatures (`CTypeInfo`,
 * `v8::FastCallInfo`) and pass `&cfunc` into `FunctionTemplate::New`, enabling
 * TurboFan/Maglev to emit direct machine calls!
 */
static void v8_api_set_fast_method(v8_module_t *mod,
                                   const v8_fast_call_def_t *def) {
  if (!mod || !def)
    return;
  v8::register_external_reference(
      reinterpret_cast<intptr_t>(v8_api_slow_callback_adapter));
  if (def->slow_fn)
    v8::register_external_reference(reinterpret_cast<intptr_t>(def->slow_fn));
  if (def->fast_fn)
    v8::register_external_reference(reinterpret_cast<intptr_t>(def->fast_fn));
  v8::Isolate *isolate = mod->isolate;
  if (!g_fast_call_ctypes)
    g_fast_call_ctypes = new std::vector<v8::CTypeInfo *>();
  if (!g_fast_call_infos)
    g_fast_call_infos = new std::vector<v8::CFunctionInfo *>();

  uint32_t total_args = def->param_count + (def->has_receiver ? 1 : 0);
  v8::CTypeInfo *ctypes =
      static_cast<v8::CTypeInfo *>(malloc(sizeof(v8::CTypeInfo) * total_args));
  g_fast_call_ctypes->push_back(ctypes);

  uint32_t idx = 0;
  if (def->has_receiver) {
    new (&ctypes[idx++]) v8::CTypeInfo(v8::CTypeInfo::Type::kV8Value);
  }
  for (uint8_t i = 0; i < def->param_count; i++) {
    new (&ctypes[idx++]) v8::CTypeInfo(ComponentTypeToV8CType(def->param_types[i]));
  }

  v8::CTypeInfo ret_type = v8::CTypeInfo(ComponentTypeToV8CType(def->return_type));
  v8::FastCallInfo *info = new v8::FastCallInfo(ret_type, total_args, ctypes);
  g_fast_call_infos->push_back(info);

  v8::CFunction cfunc(def->fast_fn, info);
#if B8G_V8_EXTERNAL_TAG
  v8::Local<v8::External> data =
      v8::External::New(isolate, reinterpret_cast<void *>(def->slow_fn),
                        v8::kExternalPointerTypeTagDefault);
#else
  v8::Local<v8::External> data =
      v8::External::New(isolate, reinterpret_cast<void *>(def->slow_fn));
#endif
  v8::Local<v8::FunctionTemplate> ft = v8::FunctionTemplate::New(
      isolate, v8_api_slow_callback_adapter, data, v8::Local<v8::Signature>(),
      0, v8::ConstructorBehavior::kThrow, v8::SideEffectType::kHasNoSideEffect,
      &cfunc);

  v8::Local<v8::String> key =
      v8::String::NewFromUtf8(isolate, def->name,
                              v8::NewStringType::kInternalized)
          .ToLocalChecked();
  if (mod->is_template) {
    mod->target_template->Set(key, ft);
  } else if (!mod->target_object.IsEmpty()) {
    v8::Local<v8::Context> ctx = isolate->GetCurrentContext();
    mod->target_object->Set(ctx, key, ft->GetFunction(ctx).ToLocalChecked())
        .Check();
  }
}

/* --- LO-ABI Constant Setters ---
 * Expose compile-time C constants (integers, floats, strings) to JavaScript
 * objects or templates.
 */
static void v8_api_set_constant_i32(v8_module_t *mod, const char *name,
                                    int32_t val) {
  if (!mod)
    return;
  v8::Isolate *isolate = mod->isolate;
  v8::Local<v8::String> key =
      v8::String::NewFromUtf8(isolate, name, v8::NewStringType::kInternalized)
          .ToLocalChecked();
  if (mod->is_template) {
    mod->target_template->Set(key, v8::Integer::New(isolate, val));
  } else if (!mod->target_object.IsEmpty()) {
    v8::Local<v8::Context> ctx = isolate->GetCurrentContext();
    mod->target_object->Set(ctx, key, v8::Integer::New(isolate, val)).Check();
  }
}

static void v8_api_set_constant_u32(v8_module_t *mod, const char *name,
                                    uint32_t val) {
  if (!mod)
    return;
  v8::Isolate *isolate = mod->isolate;
  v8::Local<v8::String> key =
      v8::String::NewFromUtf8(isolate, name, v8::NewStringType::kInternalized)
          .ToLocalChecked();
  if (mod->is_template) {
    mod->target_template->Set(key, v8::Integer::NewFromUnsigned(isolate, val));
  } else if (!mod->target_object.IsEmpty()) {
    v8::Local<v8::Context> ctx = isolate->GetCurrentContext();
    mod->target_object
        ->Set(ctx, key, v8::Integer::NewFromUnsigned(isolate, val))
        .Check();
  }
}

static void v8_api_set_constant_i64(v8_module_t *mod, const char *name,
                                    int64_t val) {
  if (!mod)
    return;
  v8::Isolate *isolate = mod->isolate;
  v8::Local<v8::String> key =
      v8::String::NewFromUtf8(isolate, name, v8::NewStringType::kInternalized)
          .ToLocalChecked();
  v8::Local<v8::Value> v = v8::Number::New(isolate, static_cast<double>(val));
  if (mod->is_template) {
    mod->target_template->Set(key, v);
  } else if (!mod->target_object.IsEmpty()) {
    v8::Local<v8::Context> ctx = isolate->GetCurrentContext();
    mod->target_object->Set(ctx, key, v).Check();
  }
}

static void v8_api_set_constant_u64(v8_module_t *mod, const char *name,
                                    uint64_t val) {
  if (!mod)
    return;
  v8::Isolate *isolate = mod->isolate;
  v8::Local<v8::String> key =
      v8::String::NewFromUtf8(isolate, name, v8::NewStringType::kInternalized)
          .ToLocalChecked();
  v8::Local<v8::Value> v = v8::Number::New(isolate, static_cast<double>(val));
  if (mod->is_template) {
    mod->target_template->Set(key, v);
  } else if (!mod->target_object.IsEmpty()) {
    v8::Local<v8::Context> ctx = isolate->GetCurrentContext();
    mod->target_object->Set(ctx, key, v).Check();
  }
}

static void v8_api_set_constant_f64(v8_module_t *mod, const char *name,
                                    double val) {
  if (!mod)
    return;
  v8::Isolate *isolate = mod->isolate;
  v8::Local<v8::String> key =
      v8::String::NewFromUtf8(isolate, name, v8::NewStringType::kInternalized)
          .ToLocalChecked();
  v8::Local<v8::Value> v = v8::Number::New(isolate, val);
  if (mod->is_template) {
    mod->target_template->Set(key, v);
  } else if (!mod->target_object.IsEmpty()) {
    v8::Local<v8::Context> ctx = isolate->GetCurrentContext();
    mod->target_object->Set(ctx, key, v).Check();
  }
}

static void v8_api_set_constant_string(v8_module_t *mod, const char *name,
                                       const char *val) {
  if (!mod)
    return;
  v8::Isolate *isolate = mod->isolate;
  v8::Local<v8::String> key =
      v8::String::NewFromUtf8(isolate, name, v8::NewStringType::kInternalized)
          .ToLocalChecked();
  v8::Local<v8::Value> v =
      v8::String::NewFromUtf8(isolate, val ? val : "").ToLocalChecked();
  if (mod->is_template) {
    mod->target_template->Set(key, v);
  } else if (!mod->target_object.IsEmpty()) {
    v8::Local<v8::Context> ctx = isolate->GetCurrentContext();
    mod->target_object->Set(ctx, key, v).Check();
  }
}

/* --- LO-ABI Argument Extraction (Unboxing) Helpers ---
 * These helpers extract JavaScript arguments from the V8 FunctionCallbackInfo
 * and convert them into native C types (bool, int32, uint32, int64, uint64,
 * float64, raw pointer, string, buffer).
 */
static int v8_api_args_length(v8_args_t *args) {
  return args && args->info ? args->info->Length() : 0;
}

static bool v8_api_arg_bool(v8_args_t *args, int index) {
  if (!args || !args->info || index >= args->info->Length())
    return false;
  return (*args->info)[index]->BooleanValue(args->info->GetIsolate());
}

static int32_t v8_api_arg_i32(v8_args_t *args, int index) {
  if (!args || !args->info || index >= args->info->Length())
    return 0;
  v8::Local<v8::Context> ctx = args->info->GetIsolate()->GetCurrentContext();
  return (*args->info)[index]->Int32Value(ctx).FromMaybe(0);
}

static uint32_t v8_api_arg_u32(v8_args_t *args, int index) {
  if (!args || !args->info || index >= args->info->Length())
    return 0;
  v8::Local<v8::Context> ctx = args->info->GetIsolate()->GetCurrentContext();
  return (*args->info)[index]->Uint32Value(ctx).FromMaybe(0);
}

static int64_t v8_api_arg_i64(v8_args_t *args, int index) {
  if (!args || !args->info || index >= args->info->Length())
    return 0;
  v8::Local<v8::Value> val = (*args->info)[index];
  if (val->IsBigInt()) {
    return val.As<v8::BigInt>()->Int64Value();
  }
  v8::Local<v8::Context> ctx = args->info->GetIsolate()->GetCurrentContext();
  return val->IntegerValue(ctx).FromMaybe(0);
}

static uint64_t v8_api_arg_u64(v8_args_t *args, int index) {
  if (!args || !args->info || index >= args->info->Length())
    return 0;
  v8::Local<v8::Value> val = (*args->info)[index];
  if (val->IsBigInt()) {
    return val.As<v8::BigInt>()->Uint64Value();
  }
  v8::Local<v8::Context> ctx = args->info->GetIsolate()->GetCurrentContext();
  return static_cast<uint64_t>(
      val->NumberValue(ctx).FromMaybe(0));
}

static double v8_api_arg_f64(v8_args_t *args, int index) {
  if (!args || !args->info || index >= args->info->Length())
    return 0.0;
  v8::Local<v8::Context> ctx = args->info->GetIsolate()->GetCurrentContext();
  return (*args->info)[index]->NumberValue(ctx).FromMaybe(0.0);
}

static void *v8_api_arg_pointer(v8_args_t *args, int index) {
  if (!args || !args->info || index >= args->info->Length())
    return nullptr;
  v8::Local<v8::Value> val = (*args->info)[index];
  if (val->IsArrayBuffer()) {
    return val.As<v8::ArrayBuffer>()->Data();
  }
  if (val->IsArrayBufferView()) {
    v8::Local<v8::ArrayBufferView> view = val.As<v8::ArrayBufferView>();
    return reinterpret_cast<uint8_t *>(view->Buffer()->Data()) +
           view->ByteOffset();
  }
  if (val->IsBigInt()) {
    return reinterpret_cast<void *>(
        static_cast<uintptr_t>(val.As<v8::BigInt>()->Uint64Value()));
  }
  v8::Local<v8::Context> ctx = args->info->GetIsolate()->GetCurrentContext();
  uint64_t val_num = static_cast<uint64_t>(
      val->NumberValue(ctx).FromMaybe(0));
  return reinterpret_cast<void *>(static_cast<uintptr_t>(val_num));
}

static const char *v8_api_arg_string(v8_args_t *args, int index,
                                     size_t *out_len) {
  if (!args || !args->info || index >= args->info->Length()) {
    if (out_len)
      *out_len = 0;
    return "";
  }
  v8::Isolate *isolate = args->info->GetIsolate();
  v8::String::Utf8Value utf8(isolate, (*args->info)[index]);
  if (out_len)
    *out_len = utf8.length();
  static thread_local std::string str_storage;
  str_storage = *utf8 ? *utf8 : "";
  return str_storage.c_str();
}

static bool v8_api_get_buffer_info(v8_args_t *args, int index,
                                   v8_buffer_info_t *out_info) {
  if (!args || !args->info || !out_info || index >= args->info->Length())
    return false;
  v8::Local<v8::Value> val = (*args->info)[index];
  if (val->IsArrayBuffer()) {
    v8::Local<v8::ArrayBuffer> ab = val.As<v8::ArrayBuffer>();
    out_info->data = ab->Data();
    out_info->length = ab->ByteLength();
    return true;
  } else if (val->IsArrayBufferView()) {
    v8::Local<v8::ArrayBufferView> view = val.As<v8::ArrayBufferView>();
    out_info->data = reinterpret_cast<uint8_t *>(view->Buffer()->Data()) +
                     view->ByteOffset();
    out_info->length = view->ByteLength();
    return true;
  }
  return false;
}

static uint8_t *v8_api_arg_buffer(v8_args_t *args, int index, size_t *out_len) {
  v8_buffer_info_t info = {nullptr, 0};
  v8_api_get_buffer_info(args, index, &info);
  if (out_len)
    *out_len = info.length;
  return static_cast<uint8_t *>(info.data);
}

/* --- LO-ABI Return Value (Boxing) Helpers ---
 * These helpers box native C return values into V8 JavaScript values
 * and set them on the current callback's return slot
 * (`info->GetReturnValue().Set(...)`).
 */
static void v8_api_return_void(v8_args_t *args) {}

static void v8_api_return_bool(v8_args_t *args, bool val) {
  if (args && args->info)
    args->info->GetReturnValue().Set(val);
}

static void v8_api_return_i32(v8_args_t *args, int32_t val) {
  if (args && args->info)
    args->info->GetReturnValue().Set(val);
}

static void v8_api_return_u32(v8_args_t *args, uint32_t val) {
  if (args && args->info)
    args->info->GetReturnValue().Set(val);
}

static void v8_api_return_i64(v8_args_t *args, int64_t val) {
  if (args && args->info) {
    v8::Isolate *isolate = args->info->GetIsolate();
    args->info->GetReturnValue().Set(
        v8::Number::New(isolate, static_cast<double>(val)));
  }
}

static void v8_api_return_u64(v8_args_t *args, uint64_t val) {
  if (args && args->info) {
    v8::Isolate *isolate = args->info->GetIsolate();
    args->info->GetReturnValue().Set(
        v8::Number::New(isolate, static_cast<double>(val)));
  }
}

static void v8_api_return_f64(v8_args_t *args, double val) {
  if (args && args->info)
    args->info->GetReturnValue().Set(val);
}

static void v8_api_return_pointer(v8_args_t *args, void *ptr) {
  if (args && args->info) {
    v8::Isolate *isolate = args->info->GetIsolate();
    args->info->GetReturnValue().Set(v8::Number::New(
        isolate, static_cast<double>(reinterpret_cast<uintptr_t>(ptr))));
  }
}

static void v8_api_return_string(v8_args_t *args, const char *str, size_t len) {
  if (args && args->info) {
    v8::Isolate *isolate = args->info->GetIsolate();
    args->info->GetReturnValue().Set(
        v8::String::NewFromUtf8(isolate, str ? str : "",
                                v8::NewStringType::kNormal,
                                static_cast<int>(len))
            .ToLocalChecked());
  }
}

/**
 * v8_api_return_buffer:
 * Returns a zero-copy Uint8Array wrapping an arbitrary native memory buffer.
 *
 * How zero-copy memory wrapping works in V8:
 * Instead of allocating a new JS buffer and memcpy-ing bytes into V8's heap,
 * we create an ArrayBuffer backed by a `v8::BackingStore` pointing directly to
 * `ptr`. We specify `v8::BackingStore::EmptyDeleter` so V8's garbage collector
 * will NOT attempt to free this native memory when the JavaScript Uint8Array is
 * collected.
 */
static void v8_api_return_buffer(v8_args_t *args, void *ptr, size_t len) {
  if (args && args->info) {
    v8::Isolate *isolate = args->info->GetIsolate();
    std::unique_ptr<v8::BackingStore> bs = v8::ArrayBuffer::NewBackingStore(
        ptr, len, v8::BackingStore::EmptyDeleter, nullptr);
    v8::Local<v8::ArrayBuffer> ab =
        v8::ArrayBuffer::New(isolate, std::move(bs));
    args->info->GetReturnValue().Set(v8::Uint8Array::New(ab, 0, len));
  }
}

static void v8_api_throw_error(v8_args_t *args, const char *message) {
  if (!args || !args->info)
    return;
  v8::Isolate *isolate = args->info->GetIsolate();
  isolate->ThrowException(v8::Exception::Error(
      v8::String::NewFromUtf8(isolate, message ? message : "Error")
          .ToLocalChecked()));
}

/* Master V8 API function dispatch table.
 * Exported to external plugins dynamically loaded at runtime.
 */
static const v8_api_t g_v8_api_table = {
    V8_API_VERSION,
    v8_api_create_module,
    v8_api_set_submodule,
    v8_api_set_method,
    v8_api_set_fast_method,
    nullptr, // set_prop
    nullptr, // set_fast_prop
    v8_api_set_constant_i32,
    v8_api_set_constant_u32,
    v8_api_set_constant_i64,
    v8_api_set_constant_u64,
    v8_api_set_constant_f64,
    v8_api_set_constant_string,
    v8_api_args_length,
    v8_api_arg_bool,
    v8_api_arg_i32,
    v8_api_arg_u32,
    v8_api_arg_i64,
    v8_api_arg_u64,
    v8_api_arg_f64,
    v8_api_arg_pointer,
    v8_api_arg_string,
    v8_api_arg_buffer,
    v8_api_return_void,
    v8_api_return_bool,
    v8_api_return_i32,
    v8_api_return_u32,
    v8_api_return_i64,
    v8_api_return_u64,
    v8_api_return_f64,
    v8_api_return_pointer,
    v8_api_return_string,
    v8_api_return_buffer,
    nullptr, // create_buffer
    v8_api_get_buffer_info,
    v8_api_throw_error,
    nullptr, // create_async_work
    nullptr, // queue_async_work
    nullptr, // cancel_async_work
    nullptr, // delete_async_work
    v8_register_external_reference,
};

using v8::Array;
using v8::ArrayBuffer;
using v8::BackingStore;
using v8::Boolean;
using v8::CFunction;
using v8::CFunctionInfo;
using v8::ConstructorBehavior;
using v8::Context;
using v8::CTypeInfo;
using v8::Data;
using v8::Exception;
using v8::FixedArray;
using v8::Function;
using v8::FunctionCallback;
using v8::FunctionCallbackInfo;
using v8::FunctionTemplate;
using v8::Global;
using v8::HandleScope;
using v8::Integer;
using v8::Isolate;
using v8::Local;
using v8::Maybe;
using v8::MaybeLocal;
using v8::Message;
using v8::Module;
using v8::ModuleRequest;
using v8::NewStringType;
using v8::Number;
using v8::Object;
using v8::ObjectTemplate;
using v8::OOMDetails;
using v8::Platform;
using v8::PrimitiveArray;
using v8::Promise;
using v8::PromiseRejectMessage;
using v8::PropertyAttribute;
using v8::ScriptCompiler;
using v8::ScriptOrigin;
using v8::SharedArrayBuffer;
using v8::SideEffectType;
using v8::Signature;
using v8::StackFrame;
using v8::StackTrace;
using v8::String;
using v8::TryCatch;
using v8::TypedArray;
using v8::Uint32Array;
using v8::Uint8Array;
using v8::V8;
using v8::Value;
#if B8G_V8_PROMISE_REJECT_EVENT_RENAMED
using v8::kDeprecatedPromiseRejectAfterResolved;
using v8::kDeprecatedPromiseResolveAfterResolved;
#else
using v8::kPromiseRejectAfterResolved;
using v8::kPromiseResolveAfterResolved;
#endif
using v8::BigUint64Array;
using v8::HeapStatistics;
using v8::kPromiseHandlerAddedAfterReject;
using v8::Script;

#ifdef _WIN32
static uint64_t hrtime_frequency_ = 0;
#else
int random_fd = -1;
#endif

extern char **environ;

// In-memory registry of embedded JavaScript source files compiled directly into
// the binary. Keyed by name (e.g. "fs", "lo:fs", "net", etc.).
std::unordered_map<std::string, v8::builtin *> builtins;

// Registry of statically or dynamically linked native C/C++ plugins.
std::map<std::string, v8::register_plugin> modules;

// Process-wide V8 platform instance. Manages thread pools for V8 background
// tasks (compilation, GC).
std::unique_ptr<v8::Platform> default_platform;

/* ============================================================================
 * V8 Fast API Call Signatures
 * ============================================================================
 * For every function exposed via V8 Fast API Calls, we must define:
 * 1. An array of CTypeInfo objects specifying the argument types.
 *    - The first argument is typically `kV8Value` representing the JS receiver
 * (`this`).
 * 2. A CTypeInfo specifying the return type.
 * 3. A CFunctionInfo binding the return type and parameter count/types.
 * 4. A CFunction linking the raw C/C++ function pointer with its CFunctionInfo.
 *
 * When V8 JIT compiles JavaScript code calling these methods, it bypasses the
 * interpreter's stack frame setup and calls directly into these raw C function
 * pointers!
 * ============================================================================
 */

// hrtime: returns high-resolution monotonic time (nanoseconds)
CTypeInfo cargshrtime[2] = {CTypeInfo(CTypeInfo::Type::kV8Value),
                            CTypeInfo(CTypeInfo::Type::kUint64)};
CTypeInfo rchrtime = CTypeInfo(CTypeInfo::Type::kVoid);
CFunctionInfo infohrtime = CFunctionInfo(rchrtime, 2, cargshrtime);
CFunction pFhrtime = CFunction((const void *)&v8::fastHRTime, &infohrtime);

// utf8Length: calculates byte length of a single-byte UTF-8 string
CTypeInfo cargsutf8length[2] = {CTypeInfo(CTypeInfo::Type::kV8Value),
                                CTypeInfo(CTypeInfo::Type::kSeqOneByteString)};
CTypeInfo rcutf8length = CTypeInfo(CTypeInfo::Type::kInt32);
CFunctionInfo infoutf8length = CFunctionInfo(rcutf8length, 2, cargsutf8length);
CFunction pFutf8length =
    CFunction((const void *)&v8::fastUtf8Length, &infoutf8length);

// utf8EncodeInto: encodes a UTF-8 string directly into a raw memory buffer
// pointer
CTypeInfo cargsutf8encodeinto[3] = {
    CTypeInfo(CTypeInfo::Type::kV8Value),
    CTypeInfo(CTypeInfo::Type::kSeqOneByteString),
    CTypeInfo(CTypeInfo::Type::kUint64)};
CTypeInfo rcutf8encodeinto = CTypeInfo(CTypeInfo::Type::kInt32);
CFunctionInfo infoutf8encodeinto =
    CFunctionInfo(rcutf8encodeinto, 3, cargsutf8encodeinto);
CFunction pFutf8encodeinto =
    CFunction((const void *)&v8::fastUtf8EncodeInto, &infoutf8encodeinto);

// utf8EncodeIntoAtOffset: encodes UTF-8 string into raw memory buffer at a byte
// offset
CTypeInfo cargsutf8encodeintoatoffset[4] = {
    CTypeInfo(CTypeInfo::Type::kV8Value),
    CTypeInfo(CTypeInfo::Type::kSeqOneByteString),
    CTypeInfo(CTypeInfo::Type::kUint64), CTypeInfo(CTypeInfo::Type::kUint32)};
CTypeInfo rcutf8encodeintoatoffset = CTypeInfo(CTypeInfo::Type::kInt32);
CFunctionInfo infoutf8encodeintoatoffset =
    CFunctionInfo(rcutf8encodeintoatoffset, 4, cargsutf8encodeintoatoffset);
CFunction pFutf8encodeintoatoffset = CFunction(
    (const void *)&v8::fastUtf8EncodeIntoAtOffset, &infoutf8encodeintoatoffset);

// readMemory: fast memcpy from a source pointer to a destination buffer
CTypeInfo cargsreadmemory[4] = {
    CTypeInfo(CTypeInfo::Type::kV8Value), CTypeInfo(CTypeInfo::Type::kUint64),
    CTypeInfo(CTypeInfo::Type::kUint64), CTypeInfo(CTypeInfo::Type::kUint32)};
CTypeInfo rcreadmemory = CTypeInfo(CTypeInfo::Type::kVoid);
CFunctionInfo inforeadmemory = CFunctionInfo(rcreadmemory, 4, cargsreadmemory);
CFunction pFreadmemory =
    CFunction((const void *)&v8::fastReadMemory, &inforeadmemory);

// readMemoryAtOffset: fast memcpy with offset
CTypeInfo cargsreadmemoryatoffset[5] = {
    CTypeInfo(CTypeInfo::Type::kV8Value), CTypeInfo(CTypeInfo::Type::kUint64),
    CTypeInfo(CTypeInfo::Type::kUint64), CTypeInfo(CTypeInfo::Type::kUint32),
    CTypeInfo(CTypeInfo::Type::kUint32)};
CTypeInfo rcreadmemoryatoffset = CTypeInfo(CTypeInfo::Type::kVoid);
CFunctionInfo inforeadmemoryatoffset =
    CFunctionInfo(rcreadmemoryatoffset, 5, cargsreadmemoryatoffset);
CFunction pFreadmemoryatoffset = CFunction(
    (const void *)&v8::fastReadMemoryAtOffset, &inforeadmemoryatoffset);

// fastSetErrno & fastGetErrno: fast read/write of OS thread-local `errno`
CTypeInfo cargserrnoset[2] = {CTypeInfo(CTypeInfo::Type::kV8Value),
                              CTypeInfo(CTypeInfo::Type::kInt32)};
CTypeInfo rcerrnoset = CTypeInfo(CTypeInfo::Type::kVoid);
CFunctionInfo infoerrnoset = CFunctionInfo(rcerrnoset, 2, cargserrnoset);
CFunction pFerrnoset =
    CFunction((const void *)&v8::fastSetErrno, &infoerrnoset);
CTypeInfo cargserrnoget[1] = {CTypeInfo(CTypeInfo::Type::kV8Value)};
CTypeInfo rcerrnoget = CTypeInfo(CTypeInfo::Type::kInt32);
CFunctionInfo infoerrnoget = CFunctionInfo(rcerrnoget, 1, cargserrnoget);
CFunction pFerrnoget =
    CFunction((const void *)&v8::fastGetErrno, &infoerrnoget);

/* ============================================================================
 * V8 Isolate Callbacks (Diagnostics & Error Handling)
 * ============================================================================
 * An Isolate invokes these hooks during critical runtime events:
 * - Near Heap Limit: Triggered when memory usage approaches the maximum heap
 * limit.
 * - Fatal Error: Triggered on unrecoverable internal V8 assertions or check
 * failures.
 * - Out Of Memory (OOM): Triggered when memory allocation fails.
 * ============================================================================
 */
size_t v8::nearHeapLimitCallback(void *data, size_t current_heap_limit,
                                 size_t initial_heap_limit) {
  fprintf(stderr, "nearHeapLimitCallback\n");
  return 0; // Return 0 to indicate no heap expansion could be granted
}

void fatalErrorcallback(const char *location, const char *message) {
  fprintf(stderr, "fatalErrorcallback\n%s\n%s\n", location, message);
}

void OOMErrorcallback(const char *location, const OOMDetails &details) {
  fprintf(stderr, "OOMErrorcallback\n%s\nis heap oom? %d\n%s\n", location,
          details.is_heap_oom, details.detail);
}

/**
 * v8::builtins_add:
 * Registers embedded JavaScript sources or binary assets into the global
 * `builtins` map. This allows modules like `import fs from 'lo:fs'` to be
 * loaded instantly from memory without hitting the filesystem.
 */
void v8::builtins_add(const char *name, const char *source, unsigned int size) {
  auto iter = builtins.find(name);
  struct builtin *b;
  if (iter != builtins.end()) {
    b = iter->second;
  } else {
    b = new builtin();
    b->size = size;
    b->source = source;
    builtins[name] = b;
    std::string v8_name = "lo:";
    v8_name += name;
    builtins[v8_name] = b;
  }
}

/**
 * v8::modules_add:
 * Registers a native C/C++ plugin initializer function by name.
 */
void v8::modules_add(const char *name, register_plugin plugin_handler) {
  modules[name] = plugin_handler;
}

void v8::FreeMemory(void *buf, size_t length, void *data) { free(buf); }

/**
 * cleanupIsolate:
 * Completely tears down and disposes of a V8 Isolate.
 *
 * Sequence:
 * 1. `ContextDisposedNotification`: Informs V8 that all contexts are dead so it
 * can run final GC passes.
 * 2. `ClearKeptObjects`: Clears any JS WeakRef / FinalizationRegistry kept
 * objects.
 * 3. `Dispose`: Destroys the isolate, freeing its heap, GC threads, and JIT
 * data structures.
 */
void cleanupIsolate(Isolate *isolate) {
  isolate->ContextDisposedNotification();
  isolate->ClearKeptObjects();
  isolate->Dispose();
}

/* ============================================================================
 * V8 Template Configuration Helpers
 * ============================================================================
 * In V8, properties, methods, and submodules can be attached to an
 * ObjectTemplate before instances are created. These helpers simplify adding
 * bindings to templates:
 * - SET_PROP: Adds an accessor property with custom C++ getter & setter
 * callbacks.
 * - SET_METHOD: Adds a standard callable JavaScript function backed by a C++
 * callback.
 * - SET_MODULE: Nests an ObjectTemplate sub-namespace inside a parent template.
 * - SET_VALUE: Sets a constant primitive or object value.
 * - SET_FAST_METHOD: Registers both a Fast API CFunction and a slow callback
 * fallback.
 * - SET_FAST_PROP: Registers fast and slow accessor getters/setters.
 * ============================================================================
 */
void v8::SET_PROP(Isolate *isolate, Local<ObjectTemplate> recv,
                  const char *name, FunctionCallback getter,
                  FunctionCallback setter) {
  enum PropertyAttribute attributes = static_cast<PropertyAttribute>(
      PropertyAttribute::None | PropertyAttribute::DontDelete);
  recv->SetAccessorProperty(String::NewFromUtf8(isolate, name).ToLocalChecked(),
                            FunctionTemplate::New(isolate, getter),
                            FunctionTemplate::New(isolate, setter), attributes);
}

void v8::SET_METHOD(Isolate *isolate, Local<ObjectTemplate> recv,
                    const char *name, FunctionCallback callback) {
  recv->Set(String::NewFromUtf8(isolate, name, NewStringType::kInternalized)
                .ToLocalChecked(),
            FunctionTemplate::New(isolate, callback));
}

void v8::SET_MODULE(Isolate *isolate, Local<ObjectTemplate> recv,
                    const char *name, Local<ObjectTemplate> module) {
  recv->Set(String::NewFromUtf8(isolate, name, NewStringType::kInternalized)
                .ToLocalChecked(),
            module);
}

void v8::SET_VALUE(Isolate *isolate, Local<ObjectTemplate> recv,
                   const char *name, Local<Value> value) {
  recv->Set(String::NewFromUtf8(isolate, name, NewStringType::kInternalized)
                .ToLocalChecked(),
            value);
}

void v8::SET_FAST_METHOD(Isolate *isolate, Local<ObjectTemplate> exports,
                         const char *name, CFunction *fastCFunc,
                         FunctionCallback slowFunc) {
  Local<FunctionTemplate> funcTemplate = FunctionTemplate::New(
      isolate, slowFunc, Local<Value>(), Local<Signature>(), 0,
      ConstructorBehavior::kThrow, SideEffectType::kHasNoSideEffect, fastCFunc);
  exports->Set(String::NewFromUtf8(isolate, name).ToLocalChecked(),
               funcTemplate);
}

void v8::SET_FAST_PROP(Isolate *isolate, Local<ObjectTemplate> exports,
                       const char *name, CFunction *fastGetter,
                       FunctionCallback slowGetter, CFunction *fastSetter,
                       FunctionCallback slowSetter) {
  Local<FunctionTemplate> getter =
      FunctionTemplate::New(isolate, slowGetter, Local<Value>(),
                            Local<Signature>(), 0, ConstructorBehavior::kThrow,
                            SideEffectType::kHasNoSideEffect, fastGetter);
  Local<FunctionTemplate> setter =
      FunctionTemplate::New(isolate, slowSetter, Local<Value>(),
                            Local<Signature>(), 0, ConstructorBehavior::kThrow,
                            SideEffectType::kHasNoSideEffect, fastSetter);
  enum PropertyAttribute attributes = static_cast<PropertyAttribute>(
      PropertyAttribute::None | PropertyAttribute::DontDelete);
  exports->SetAccessorProperty(
      String::NewFromUtf8(isolate, name).ToLocalChecked(), getter, setter,
      attributes);
}

/**
 * v8::PrintStackTrace:
 * Pretty-prints an uncaught JavaScript exception and its call stack to stderr.
 * Inspects each `v8::StackFrame` to extract script name, line number, column,
 * and function name.
 */
void v8::PrintStackTrace(Isolate *isolate, const TryCatch &try_catch) {
  Local<Value> exception = try_catch.Exception();
  String::Utf8Value exception_str(isolate, exception);
  Local<Message> message = try_catch.Message();
  if (message.IsEmpty()) {
    fprintf(stderr, "Exception: %s\n",
            *exception_str ? *exception_str : "(unknown exception)");
    fflush(stderr);
    return;
  }
  Local<StackTrace> stack = message->GetStackTrace();
  Local<Value> scriptName = message->GetScriptResourceName();
  String::Utf8Value scriptname(isolate, scriptName);
  Local<Context> context = isolate->GetCurrentContext();
  int linenum = message->GetLineNumber(context).FromMaybe(0);
  String::Utf8Value err_message(isolate, message->Get().As<String>());
  fprintf(stderr, "%s in %s on line %i\n", *err_message,
          *scriptname ? *scriptname : "unknown", linenum);
  fflush(stderr);
  if (stack.IsEmpty())
    return;
  for (int i = 0; i < stack->GetFrameCount(); i++) {
    Local<StackFrame> stack_frame = stack->GetFrame(isolate, i);
    Local<String> functionName = stack_frame->GetFunctionName();
    Local<String> scriptName = stack_frame->GetScriptName();
    String::Utf8Value fn_name_s(isolate, functionName);
    String::Utf8Value script_name(isolate, scriptName);
    const int line_number = stack_frame->GetLineNumber();
    const int column = stack_frame->GetColumn();
    if (stack_frame->IsEval()) {
      if (stack_frame->GetScriptId() == Message::kNoScriptIdInfo) {
        fprintf(stderr, "    at [eval]:%i:%i\n", line_number, column);
      } else {
        fprintf(stderr, "    at [eval] (%s:%i:%i)\n", *script_name, line_number,
                column);
      }
      break;
    }
    if (fn_name_s.length() == 0) {
      fprintf(stderr, "    at %s:%i:%i\n", *script_name, line_number, column);
    } else {
      fprintf(stderr, "    at %s (%s:%i:%i)\n", *fn_name_s, *script_name,
              line_number, column);
    }
  }
  fflush(stderr);
}

/**
 * v8::PromiseRejectCallback:
 * Intercepts unhandled Promise rejections and routes them to
 * `global.onUnhandledRejection(err)`. If no JS-level handler exists, it ensures
 * the error is logged before terminating.
 */
void v8::PromiseRejectHandler(PromiseRejectMessage data) {
#if B8G_V8_PROMISE_REJECT_EVENT_RENAMED
  if (data.GetEvent() == kDeprecatedPromiseRejectAfterResolved ||
      data.GetEvent() == kDeprecatedPromiseResolveAfterResolved) {
#else
  if (data.GetEvent() == kPromiseRejectAfterResolved ||
      data.GetEvent() == kPromiseResolveAfterResolved) {
#endif
    return;
  }
  Isolate *isolate = v8::Isolate::GetCurrent();
  if (data.GetEvent() == kPromiseHandlerAddedAfterReject) {
    return;
  }
  Local<Value> exception = data.GetValue();
  Local<Message> message;
  if (exception->IsObject()) {
    message = Exception::CreateMessage(isolate, exception);
  }
  if (!exception->IsNativeError() &&
      (message.IsEmpty() || message->GetStackTrace().IsEmpty())) {
    exception = Exception::Error(
        String::NewFromUtf8Literal(isolate, "Unhandled Promise."));
    message = Exception::CreateMessage(isolate, exception);
  }
  Local<Context> context = isolate->GetCurrentContext();
  TryCatch try_catch(isolate);
  Local<Object> globalInstance = context->Global();
  Local<Value> func;
  if (globalInstance
          ->Get(context,
                String::NewFromUtf8Literal(isolate, "onUnhandledRejection",
                                           NewStringType::kNormal))
          .ToLocal(&func) &&
      func->IsFunction()) {
    Local<Function> onUnhandledRejection = Local<Function>::Cast(func);
    Local<Value> argv[1] = {exception};
#if B8G_V8_CALL_HAS_ISOLATE_OVERLOAD
    Local<Value> unused;
    if (onUnhandledRejection->Call(isolate, context, globalInstance, 1, argv)
            .ToLocal(&unused)) {
    }
#else
    Local<Value> unused;
    if (onUnhandledRejection->Call(context, globalInstance, 1, argv)
            .ToLocal(&unused)) {
    }
#endif
    return;
  }
  String::Utf8Value err_str(isolate, exception);
  fprintf(stderr, "Unhandled Promise Rejection: %s\n",
          *err_str ? *err_str : "unknown");
}

/**
 * v8::OnModuleInstantiate:
 * V8 ES Module Linker Callback.
 *
 * How ES Module loading works in V8:
 * When an ES module contains `import { foo } from 'bar'`, V8 does NOT resolve
 * or load 'bar' itself. Instead, during `module->InstantiateModule()`, V8
 * invokes this host callback with:
 * - `specifier`: the import string (e.g. "./utils.js" or "lo:fs")
 * - `referrer`: the module initiating the import
 *
 * 'lo' resolves the module by calling its JavaScript-side module resolver
 * (stored in context embedder data slot 2). The JS resolver loads/compiles the
 * target module and returns an integer identity hash. We look up that identity
 * hash in `module_map` and return the compiled `v8::Local<Module>` to V8.
 */
struct ResolvedModuleSource {
  const char *src = nullptr;
  size_t src_len = 0;
  std::string resolved_path;
  std::vector<char> file_buf;
  std::vector<char> stripped_ts_buf;
};

static ResolvedModuleSource ResolveModuleSourceHelper(const std::string &specifier, const std::string &referrer_path) {
  ResolvedModuleSource res;
  std::string key = specifier;
  bool is_rel = (key.rfind("./", 0) == 0 || key.rfind("../", 0) == 0 || key.rfind(".\\", 0) == 0 || key.rfind("..\\", 0) == 0);

  // 1. Support COMPONENT::specifier, component:specifier, and node:specifier URI schemes
  std::string comp_name = "";
  std::string node_name = "";
  if (key.rfind("COMPONENT::", 0) == 0) {
    comp_name = key.substr(11);
  } else if (key.rfind("component:", 0) == 0) {
    comp_name = key.substr(10);
  } else if (key.rfind("node:", 0) == 0) {
    node_name = key.substr(5);
  }
  if (!comp_name.empty()) {
    key = comp_name;
    is_rel = false;
  } else if (!node_name.empty()) {
    key = node_name;
    is_rel = false;
  }

  // 2. Filesystem checks (Disk is the source of truth for modular components)
  std::string ref_dir = "";
  if (!referrer_path.empty()) {
    size_t last_slash = referrer_path.find_last_of("/\\");
    if (last_slash != std::string::npos) {
      ref_dir = referrer_path.substr(0, last_slash + 1);
    }
  }

  std::vector<std::string> search_candidates;
  if (!ref_dir.empty() && is_rel) {
    search_candidates.push_back(ref_dir + key);
  }

  std::vector<std::string> roots = {
    "",
    "lib/",
    "packages/@awesome-os/b8g/lib/",
    "packages/@awesome-os/b8g/",
    "../lib/",
    "../../packages/@awesome-os/b8g/lib/"
  };

  if (!comp_name.empty()) {
    size_t slash_pos = comp_name.find('/');
    for (const auto &r : roots) {
      if (slash_pos != std::string::npos) {
        search_candidates.push_back(r + comp_name);
        search_candidates.push_back(r + comp_name + ".mts");
        search_candidates.push_back(r + comp_name + ".ts");
        search_candidates.push_back(r + comp_name + ".js");
      } else {
        search_candidates.push_back(r + comp_name + "/index.ts");
        search_candidates.push_back(r + comp_name + "/index.mts");
        search_candidates.push_back(r + comp_name + "/index.js");
        search_candidates.push_back(r + comp_name + "/" + comp_name + ".mts");
        search_candidates.push_back(r + comp_name + "/" + comp_name + ".ts");
        search_candidates.push_back(r + comp_name + "/" + comp_name + ".js");
        search_candidates.push_back(r + comp_name + "/" + comp_name + ".component.mts");
      }
    }
  }

  if (!node_name.empty()) {
    for (const auto &r : roots) {
      search_candidates.push_back(r + "node/" + node_name + ".mts");
      search_candidates.push_back(r + "node/" + node_name + ".ts");
      search_candidates.push_back(r + "node/" + node_name + ".js");
      search_candidates.push_back(r + "node/" + node_name + "/index.ts");
      search_candidates.push_back(r + "node/" + node_name + "/index.js");
      search_candidates.push_back(r + "lib/node/" + node_name + ".mts");
      search_candidates.push_back(r + "lib/node/" + node_name + ".ts");
      search_candidates.push_back(r + "lib/node/" + node_name + ".js");
      search_candidates.push_back(r + "lib/node/" + node_name + "/index.ts");
      search_candidates.push_back(r + "lib/node/" + node_name + "/index.js");
      search_candidates.push_back(r + "lib/lo-main/lib/node/" + node_name + ".js");
      search_candidates.push_back(r + "lo-main/lib/node/" + node_name + ".js");
    }
  }

  for (const auto &r : roots) {
    search_candidates.push_back(r + key);
    search_candidates.push_back(r + key + ".mts");
    search_candidates.push_back(r + key + ".ts");
    search_candidates.push_back(r + key + ".js");
    search_candidates.push_back(r + key + "/index.ts");
    search_candidates.push_back(r + key + "/index.mts");
    search_candidates.push_back(r + key + "/index.js");
  }

  if (key == "@component-manager/b8g-component" || key == "@component-manager/awesome-os-component") {
    search_candidates.push_back("packages/@component-manager/b8g-component/src/builder/awesome-os-component.mts");
    search_candidates.push_back("../../packages/@component-manager/b8g-component/src/builder/awesome-os-component.mts");
    search_candidates.push_back("lib/awesome-os-component/src/builder/awesome-os-component.mts");
    search_candidates.push_back("lib/awesome-os-component/awesome-os-component.js");
    search_candidates.push_back("../@component-manager/b8g-component/src/builder/awesome-os-component.mts");
    search_candidates.push_back("../../node_modules/@component-manager/b8g-component/src/builder/awesome-os-component.mts");
    search_candidates.push_back("node_modules/@component-manager/b8g-component/src/builder/awesome-os-component.mts");
  }
  search_candidates.push_back("node_modules/" + key);
  search_candidates.push_back("node_modules/" + key + "/index.js");
  search_candidates.push_back("node_modules/" + key + "/index.mts");
  search_candidates.push_back("../../node_modules/" + key);
  search_candidates.push_back("../../node_modules/" + key + "/index.js");

  for (const auto &p : search_candidates) {
    FILE *f = fopen(p.c_str(), "rb");
    if (f) {
      res.resolved_path = p;
      fseek(f, 0, SEEK_END);
      long sz = ftell(f);
      fseek(f, 0, SEEK_SET);
      if (sz > 0) {
        res.file_buf.resize(sz);
        fread(res.file_buf.data(), 1, sz, f);
        res.src = res.file_buf.data();
        res.src_len = sz;
      }
      fclose(f);
      break;
    }
  }

  // 3. Builtins fallback if not found on disk
  if (!res.src) {
    std::string clean_key = key;
    if (clean_key.rfind("./", 0) == 0) clean_key = clean_key.substr(2);
    else if (clean_key.rfind(".\\", 0) == 0) clean_key = clean_key.substr(2);

    std::vector<std::string> builtin_keys = {
      specifier,
      key,
      clean_key,
      key + ".js",
      clean_key + ".js",
      "lib/" + clean_key,
      "lib/" + clean_key + ".js",
      "lib/" + clean_key + "/" + clean_key + ".js",
      "lib/" + clean_key + "/index.js"
    };
    if (!comp_name.empty()) {
      builtin_keys.push_back("COMPONENT::" + comp_name);
      builtin_keys.push_back("component:" + comp_name);
      builtin_keys.push_back("lib/" + comp_name + "/" + comp_name + ".js");
      builtin_keys.push_back("lib/" + comp_name + "/index.js");
      builtin_keys.push_back("lib/" + comp_name + ".js");
      builtin_keys.push_back(comp_name + ".js");
      builtin_keys.push_back(comp_name);
    }
    if (!node_name.empty()) {
      builtin_keys.push_back("node:" + node_name);
      builtin_keys.push_back("lib/node/" + node_name + ".js");
      builtin_keys.push_back("node/" + node_name + ".js");
      builtin_keys.push_back(node_name + ".js");
      builtin_keys.push_back(node_name);
    }
    size_t last_slash = clean_key.find_last_of("/\\");
    if (last_slash != std::string::npos) {
      std::string base = clean_key.substr(last_slash + 1);
      builtin_keys.push_back(base);
      builtin_keys.push_back(base + ".js");
    }

    for (const auto &bk : builtin_keys) {
      auto it = builtins.find(bk);
      if (it != builtins.end()) {
        res.src = it->second->source;
        res.src_len = it->second->size;
        res.resolved_path = bk;
        break;
      }
    }
  }

  // 4. Strip TypeScript types if applicable
  if (res.src && res.src_len > 0) {
    std::string target_check = res.resolved_path.empty() ? key : res.resolved_path;
    bool is_ts = !comp_name.empty() || (target_check.size() >= 3 && (
      target_check.rfind(".ts") == target_check.size() - 3 ||
      target_check.rfind(".mts") == target_check.size() - 4 ||
      target_check.rfind(".tsx") == target_check.size() - 4));
    if (is_ts) {
      res.stripped_ts_buf.resize(res.src_len * 2 + 2048);
      int w = ts_strip_types(res.src, res.src_len, res.stripped_ts_buf.data(), res.stripped_ts_buf.size());
      if (w > 0) {
        res.src = res.stripped_ts_buf.data();
        res.src_len = static_cast<size_t>(w);
      }
    }
  }

  return res;
}

MaybeLocal<Module> v8::OnModuleInstantiate(Local<Context> context,
                                           Local<String> specifier,
                                           Local<FixedArray> import_assertions,
                                           Local<Module> referrer) {
  Isolate *isolate = v8::Isolate::GetCurrent();
  String::Utf8Value str(isolate, specifier);
  Local<Value> slot2 = context->GetEmbedderData(2);
  if (!slot2->IsFunction()) {
    const char *spec_str = *str ? *str : "";
    std::string ref_path = "";
    if (!referrer.IsEmpty()) {
      auto ref_it = g_module_names.find(referrer->GetIdentityHash());
      if (ref_it != g_module_names.end()) {
        ref_path = ref_it->second;
      }
    }
    ResolvedModuleSource mod_res = ResolveModuleSourceHelper(spec_str, ref_path);
    if (mod_res.src && mod_res.src_len > 0) {
      Local<String> source_str =
          String::NewFromUtf8(isolate, mod_res.src, NewStringType::kNormal, static_cast<int>(mod_res.src_len))
              .ToLocalChecked();

      ScriptOrigin origin(
          String::NewFromUtf8(isolate, spec_str, NewStringType::kNormal).ToLocalChecked(),
          0, 0, false, -1, Local<Value>(), false, false, true);
      ScriptCompiler::Source source(source_str, origin);
      Local<Module> mod;
      TryCatch try_catch(isolate);
      if (ScriptCompiler::CompileModule(isolate, &source).ToLocal(&mod)) {
        std::map<int, Global<Module>> *module_map =
            static_cast<std::map<int, Global<Module>> *>(isolate->GetData(0));
        if (module_map) {
          (*module_map).insert(std::make_pair(mod->GetIdentityHash(), Global<Module>(isolate, mod)));
        }
        g_module_names[mod->GetIdentityHash()] = mod_res.resolved_path.empty() ? spec_str : mod_res.resolved_path;
        return mod;
      } else {
        if (try_catch.HasCaught()) {
          PrintStackTrace(isolate, try_catch);
        }
      }
    }
    return MaybeLocal<Module>();
  }

  Local<Function> callback = slot2.As<Function>();
  Local<Value> referrer_name = v8::Null(isolate);
  if (!referrer.IsEmpty()) {
    auto it = g_module_names.find(referrer->GetIdentityHash());
    if (it != g_module_names.end()) {
      referrer_name =
          String::NewFromUtf8(isolate, it->second.c_str()).ToLocalChecked();
    }
  }
  Local<Value> argv[2] = {specifier, referrer_name};
#if B8G_V8_CALL_HAS_ISOLATE_OVERLOAD
  MaybeLocal<Value> result =
      callback->Call(isolate, context, context->Global(), 2, argv);
#else
  MaybeLocal<Value> result =
      callback->Call(context, context->Global(), 2, argv);
#endif
  if (result.IsEmpty()) {
    return MaybeLocal<Module>();
  }
  Local<Value> local_result;
  if (!result.ToLocal(&local_result) || !local_result->IsUint32()) {
    return MaybeLocal<Module>();
  }
  int identity = local_result->Uint32Value(context).ToChecked();
  std::map<int, Global<Module>> *module_map =
      static_cast<std::map<int, Global<Module>> *>(isolate->GetData(0));
  if (!module_map || module_map->find(identity) == module_map->end()) {
    return MaybeLocal<Module>();
  }
  Local<Module> module = (*module_map)[identity].Get(isolate);
  return module;
}

MaybeLocal<Promise> OnDynamicImport(Local<Context> context,
                                    Local<Data> host_defined_options,
                                    Local<Value> resource_name,
                                    Local<String> specifier,
                                    Local<FixedArray> import_assertions) {
  Local<Value> slot1 = context->GetEmbedderData(1);
  if (slot1->IsFunction()) {
    Local<Function> callback = slot1.As<Function>();
    Local<Value> argv[2] = {specifier, resource_name};
    MaybeLocal<Value> result =
        callback->Call(context, context->Global(), 2, argv);
    if (!result.IsEmpty()) {
      Local<Value> local_res;
      if (result.ToLocal(&local_res) && local_res->IsPromise()) {
        return Local<Promise>::Cast(local_res);
      }
    }
  }

  Isolate *isolate = v8::Isolate::GetCurrent();
  Local<Promise::Resolver> resolver =
      Promise::Resolver::New(context).ToLocalChecked();

  String::Utf8Value spec_utf8(isolate, specifier);
  std::string spec_str = *spec_utf8 ? *spec_utf8 : "";

  std::string ref_path = "";
  if (!resource_name.IsEmpty() && resource_name->IsString()) {
    String::Utf8Value res_utf8(isolate, resource_name);
    if (*res_utf8) ref_path = *res_utf8;
  }

  ResolvedModuleSource mod_res = ResolveModuleSourceHelper(spec_str, ref_path);
  if (mod_res.src && mod_res.src_len > 0) {
    TryCatch try_catch(isolate);
    ScriptOrigin origin(String::NewFromUtf8(isolate, spec_str.c_str()).ToLocalChecked(),
                        0, 0, false, -1, Local<Value>(), false, false, true);
    Local<String> source_str =
        String::NewFromUtf8(isolate, mod_res.src, NewStringType::kNormal, static_cast<int>(mod_res.src_len))
            .ToLocalChecked();
    ScriptCompiler::Source source(source_str, origin);
    Local<Module> module;
    if (!ScriptCompiler::CompileModule(isolate, &source).ToLocal(&module)) {
      if (try_catch.HasCaught()) {
        PrintStackTrace(isolate, try_catch);
      }
    } else {
      g_module_names[module->GetIdentityHash()] = mod_res.resolved_path.empty() ? spec_str : mod_res.resolved_path;
      std::map<int, Global<Module>> *module_map =
          static_cast<std::map<int, Global<Module>> *>(isolate->GetData(0));
      if (module_map) {
        (*module_map).insert(std::make_pair(module->GetIdentityHash(), Global<Module>(isolate, module)));
      }
      if (!module->InstantiateModule(context, v8::OnModuleInstantiate).FromMaybe(false)) {
        if (try_catch.HasCaught()) {
          PrintStackTrace(isolate, try_catch);
        }
      } else {
        MaybeLocal<Value> eval_res = module->Evaluate(context);
        if (eval_res.IsEmpty()) {
          if (try_catch.HasCaught()) {
            PrintStackTrace(isolate, try_catch);
          }
        } else {
          resolver->Resolve(context, module->GetModuleNamespace()).Check();
          return resolver->GetPromise();
        }
      }
    }
  }

  Local<String> err_msg =
      String::NewFromUtf8(isolate,
                         (std::string("Cannot find or load module '") + spec_str + "'").c_str())
          .ToLocalChecked();
  resolver->Reject(context, Exception::Error(err_msg)).Check();
  return resolver->GetPromise();
}

/*
this can be used to hook into jit events. we could allow setting this
when new isolate context is created for tracing jit events.
it has some overhead even when empty - ~300-400 microseconds
*/
void JitCodeEventHandler(const v8::JitCodeEvent *event) {
  //  fprintf(stderr, "jit\n");
}

// this can be used to record counters for internal v8 events. it has negligible
// overhead when empty
int *CounterLookupCallback(const char *name) {
  //  fprintf(stderr, "%s\n", name);
  return 0;
}

bool AbortOnUncaughtException(Isolate *isolate) { return true; }

void LogEvent(const char *name, int status) {
  fprintf(stderr, "log %i %s\n", status, name);
}

void HistogramSampleCallback(void *histogram, int sample) {}

void onJitEvent(const v8::JitCodeEvent *ev) {
  fprintf(stderr, "onJitEvent %i\n", ev->type);
}

/**
 * v8::CreateIsolate:
 * The primary entry point for spinning up a complete V8 Isolate, setting up
 * its Context, bootstrapping the runtime global environment, compiling the
 * entry ES module, linking its dependencies, executing top-level code, and
 * running the event loop.
 *
 * Parameters:
 * - argc / argv: command-line arguments passed to JS as `lo.args`
 * - main_src / main_len: primary JavaScript source text (e.g. entry script or
 * main.js)
 * - js / js_len: optional fallback or worker JS source text
 * - buf / buflen: optional shared memory buffer passed as a SharedArrayBuffer
 * to JS
 * - fd: optional initial file descriptor passed to the runtime
 * - start: timestamp of process start
 * - globalobj: name of the runtime object to inject into global scope (usually
 * "lo")
 * - scriptname: file name used for stack traces and module resolution (e.g.
 * "main.js")
 * - cleanup: whether to dispose and destroy the isolate upon exit
 * - onexit: whether to invoke `global.onExit()` before terminating
 * - startup_data: optional V8 startup snapshot blob
 */
int v8::CreateIsolate(int argc, char **argv, const char *main_src,
                      unsigned int main_len, const char *js,
                      unsigned int js_len, char *buf, int buflen, int fd,
                      uint64_t start, const char *globalobj,
                      const char *scriptname, int cleanup, int onexit,
                      void *startup_data) {
  Isolate::CreateParams create_params;
  int statusCode = 0;
  create_params.array_buffer_allocator =
      ArrayBuffer::Allocator::NewDefaultAllocator();
  if (startup_data) {
    create_params.snapshot_blob =
        reinterpret_cast<v8::StartupData *>(startup_data);
  }
  create_params.external_references = v8::get_external_references();

  Isolate *isolate = Isolate::New(create_params);
  if (!isolate) {
    delete create_params.array_buffer_allocator;
    return 1;
  }

  std::map<int, Global<Module>> module_map;
  isolate->SetData(0, &module_map);

  {
    Isolate::Scope isolate_scope(isolate);
    HandleScope handle_scope(isolate);
    isolate->SetCaptureStackTraceForUncaughtExceptions(true, 1000,
                                                       StackTrace::kDetailed);
    Local<ObjectTemplate> global = ObjectTemplate::New(isolate);
    Local<ObjectTemplate> runtime_tmpl = ObjectTemplate::New(isolate);
    v8::Init(isolate, runtime_tmpl);

    const char *runtime_name = globalobj ? globalobj : B8G_RUNTIME_NAME;
    global->Set(String::NewFromUtf8(isolate, runtime_name).ToLocalChecked(),
                runtime_tmpl);

    Local<Context> context = Context::New(isolate, nullptr, global);
    Context::Scope context_scope(context);

    isolate->SetHostImportModuleDynamicallyCallback(OnDynamicImport);

    Local<Array> arguments = Array::New(isolate);
    for (int i = 0; i < argc; i++) {
      arguments
          ->Set(context, i,
                String::NewFromUtf8(isolate, argv[i], NewStringType::kNormal,
                                   strlen(argv[i]))
                    .ToLocalChecked())
          .Check();
    }

    Local<Object> globalInstance = context->Global();
    globalInstance
        ->Set(context,
              String::NewFromUtf8Literal(isolate, "global",
                                         NewStringType::kNormal),
              globalInstance)
        .Check();
    globalInstance
        ->Set(context,
              String::NewFromUtf8Literal(isolate, "globalThis",
                                         NewStringType::kNormal),
              globalInstance)
        .Check();

    Local<Value> obj =
        globalInstance
            ->Get(context,
                  String::NewFromUtf8(isolate, runtime_name).ToLocalChecked())
            .ToLocalChecked();
    if (obj->IsObject()) {
      Local<Object> runtimeInstance = Local<Object>::Cast(obj);
      if (buf != nullptr && buflen > 0) {
        std::unique_ptr<BackingStore> backing =
            SharedArrayBuffer::NewBackingStore(
                buf, buflen, [](void *, size_t, void *) {}, nullptr);
        Local<SharedArrayBuffer> ab =
            SharedArrayBuffer::New(isolate, std::move(backing));
        runtimeInstance
            ->Set(context,
                  String::NewFromUtf8Literal(isolate, "buffer",
                                             NewStringType::kNormal),
                  ab)
            .Check();
      }
      if (start > 0) {
        runtimeInstance
            ->Set(context,
                  String::NewFromUtf8Literal(isolate, "start",
                                             NewStringType::kNormal),
                  BigInt::New(isolate, start))
            .Check();
      }
      if (fd != 0) {
        runtimeInstance
            ->Set(context,
                  String::NewFromUtf8Literal(isolate, "fd",
                                             NewStringType::kNormal),
                  Integer::New(isolate, fd))
            .Check();
      }
      runtimeInstance
          ->Set(context,
                String::NewFromUtf8Literal(isolate, "args",
                                           NewStringType::kNormal),
                arguments)
          .Check();
      if (js_len > 0 && js != nullptr) {
        runtimeInstance
            ->Set(
                context,
                String::NewFromUtf8Literal(isolate, "workerSource",
                                           NewStringType::kNormal),
                String::NewFromUtf8(isolate, js, NewStringType::kNormal, js_len)
                    .ToLocalChecked())
            .Check();
      }
    }

    TryCatch try_catch(isolate);
    const char *sname = scriptname ? scriptname : "main.js";

    if (main_src && main_len > 0) {
      ScriptOrigin origin(
          String::NewFromUtf8(isolate, sname, NewStringType::kNormal)
              .ToLocalChecked(),
          0, 0, false, -1, Local<Value>(), false, false, true);
      Local<String> source_str =
          String::NewFromUtf8(isolate, main_src, NewStringType::kNormal,
                              main_len)
              .ToLocalChecked();
      ScriptCompiler::Source source(source_str, origin);
      Local<Module> module;
      if (!ScriptCompiler::CompileModule(isolate, &source).ToLocal(&module)) {
        if (try_catch.HasCaught()) {
          PrintStackTrace(isolate, try_catch);
        } else {
          fprintf(stderr, "[v8] Failed to compile '%s' as ES module\n", sname);
          fflush(stderr);
        }
        statusCode = 1;
      } else {
        Maybe<bool> ok =
            module->InstantiateModule(context, v8::OnModuleInstantiate);
        if (ok.IsNothing() || !ok.FromJust()) {
          if (try_catch.HasCaught()) {
            PrintStackTrace(isolate, try_catch);
          } else {
            fprintf(
                stderr,
                "[v8] Failed to instantiate ES module dependencies for '%s'\n",
                sname);
            fflush(stderr);
          }
          statusCode = 1;
        } else {
          MaybeLocal<Value> result = module->Evaluate(context);
          if (module->GetStatus() == Module::kErrored) {
            Local<Value> exception = module->GetException();
            String::Utf8Value err_str(isolate, exception);
            fprintf(stderr, "[v8] Module evaluation error: %s\n", *err_str);
            fflush(stderr);
            statusCode = 1;
          } else if (result.IsEmpty() && try_catch.HasCaught()) {
            PrintStackTrace(isolate, try_catch);
            statusCode = 1;
          } else {
            if (!result.IsEmpty()) {
              Local<Value> val = result.ToLocalChecked();
              if (val->IsPromise()) {
                Local<Promise> promise = val.As<Promise>();
                if (promise->State() == Promise::kRejected) {
                  Local<Value> reason = promise->Result();
                  String::Utf8Value err_str(isolate, reason);
                  fprintf(stderr, "[v8] Module evaluation promise rejected: %s\n", *err_str);
                  fflush(stderr);
                  statusCode = 1;
                }
              }
            }
            isolate->PerformMicrotaskCheckpoint();
            if (default_platform) {
              while (v8::platform::PumpMessageLoop(default_platform.get(), isolate)) {
                isolate->PerformMicrotaskCheckpoint();
              }
            }
            if (module->GetStatus() == Module::kErrored) {
              Local<Value> exception = module->GetException();
              String::Utf8Value err_str(isolate, exception);
              fprintf(stderr, "[v8] Module post-checkpoint error: %s\n", *err_str);
              fflush(stderr);
              statusCode = 1;
            }
          }
        }
      }
    }

    if (onexit) {
      Local<Value> func =
          globalInstance
              ->Get(context, String::NewFromUtf8Literal(isolate, "onExit",
                                                        NewStringType::kNormal))
              .ToLocalChecked();
      if (func->IsFunction()) {
        Local<Function> onExitFn = Local<Function>::Cast(func);
        Local<Value> exit_args[1] = {Integer::New(isolate, statusCode)};
        MaybeLocal<Value> res =
            onExitFn->Call(context, globalInstance, 1, exit_args);
        if (!res.IsEmpty()) {
          statusCode = res.ToLocalChecked()->Uint32Value(context).ToChecked();
        }
      }
    }
  }

  if (cleanup) {
    isolate->ContextDisposedNotification();
    isolate->LowMemoryNotification();
    isolate->ClearKeptObjects();
    isolate->Dispose();
    delete create_params.array_buffer_allocator;
  }

  return statusCode;
}

int v8::CreateIsolate(int argc, char **argv, const char *main_src,
                      unsigned int main_len, uint64_t start,
                      const char *globalobj, int cleanup, int onexit,
                      void *startup_data) {
  return CreateIsolate(argc, argv, main_src, main_len, nullptr, 0, nullptr, 0,
                       0, start, globalobj, "main.js", cleanup, onexit,
                       startup_data);
}

/**
 * v8::Library:
 * Loads and initializes a native plugin library into the JavaScript runtime.
 *
 * Supported plugin formats:
 * 1) Modern Component-ABI modules: Identified by `COMPONENT_MODULE_MAGIC` header.
 *    Invokes `init_fn(&env, &mod, &g_v8_api_table)` with the pure-C ABI table.
 * 2) Legacy / direct V8 plugins: Invokes `_register(isolate, exports)`.
 *
 * Can be loaded either by registered plugin name (e.g. `lo.library("sqlite")`)
 * or by raw memory address pointer. Returns the module's instantiated
 * JavaScript exports object.
 */
void v8::Library(const FunctionCallbackInfo<Value> &args) {
  Isolate *isolate = args.GetIsolate();
  Local<Context> context = isolate->GetCurrentContext();
  Local<ObjectTemplate> exports = ObjectTemplate::New(isolate);

  v8_env_t env = {isolate, context};
  v8_module_t mod = {isolate, exports, Local<Object>(), true};

  void *ptr = nullptr;
  if (args[0]->IsString()) {
    String::Utf8Value name(isolate, args[0]);
    auto iter = modules.find(*name);
    if (iter == modules.end()) {
      std::string sname(*name);
      if (sname == "core" || sname == "core2") {
#ifdef _WIN64
        iter = modules.find("platform_windows");
#elif defined(__APPLE__) || defined(__MACH__)
        iter = modules.find("platform_mac");
#else
        iter = modules.find("platform_linux");
#endif
      }
    }
    if (iter == modules.end()) {
      return;
    } else {
      register_plugin _init = (*iter->second);
      ptr = _init();
    }
  } else {
    uint64_t start64 = 0;
    if (args[0]->IsBigInt()) {
      start64 = args[0].As<v8::BigInt>()->Uint64Value();
    } else if (args[0]->IsNumber()) {
      start64 = static_cast<uint64_t>(args[0].As<v8::Number>()->Value());
    }
    void *raw_ptr = reinterpret_cast<void *>(start64);
    if (raw_ptr) {
      // Could be direct v8_module_init pointer, descriptor, or register_plugin
      v8_module_descriptor_t *desc =
          reinterpret_cast<v8_module_descriptor_t *>(raw_ptr);
      if (desc && (desc->magic == COMPONENT_MODULE_MAGIC || desc->magic == V8_MODULE_MAGIC)) {
        ptr = raw_ptr;
      } else {
        register_plugin _init = reinterpret_cast<register_plugin>(raw_ptr);
        ptr = _init();
      }
    }
  }

  if (ptr) {
    v8_module_descriptor_t *desc =
        reinterpret_cast<v8_module_descriptor_t *>(ptr);
    if (desc && (desc->magic == COMPONENT_MODULE_MAGIC || desc->magic == V8_MODULE_MAGIC)) {
      desc->init_fn(&env, &mod, &g_v8_api_table);
    } else {
      auto _register = reinterpret_cast<InitializerCallback>(ptr);
      _register(isolate, exports);
    }
  }

  args.GetReturnValue().Set(exports->NewInstance(context).ToLocalChecked());
}

/**
 * v8::Builtin:
 * Fast O(1) builtin source code and buffer getter with per-isolate handle
 * caching.
 *
 * Why caching is essential:
 * Creating `v8::String` or `SharedArrayBuffer` handles on every import incurs
 * GC pressure and string allocation overhead. By caching persistent
 * `Global<String>` and `Global<SharedArrayBuffer>` handles directly on the
 * `builtin` struct for the active Isolate, repeated loads of core modules
 * require zero string allocations!
 */
void v8::Builtin(const FunctionCallbackInfo<Value> &args) {
  Isolate *isolate = args.GetIsolate();
  String::Utf8Value name(isolate, args[0]);
  auto iter = builtins.find(*name);
  if (iter == builtins.end()) {
    args.GetReturnValue().Set(Null(isolate));
    return;
  }
  v8::builtin *b = (iter->second);
  if (args.Length() == 1) {
    if (b->cached_isolate == isolate && !b->cached_str.IsEmpty()) {
      args.GetReturnValue().Set(b->cached_str.Get(isolate));
      return;
    }
    Local<String> str =
        String::NewFromUtf8(isolate, b->source, NewStringType::kNormal, b->size)
            .ToLocalChecked();
    if (b->cached_isolate != isolate) {
      b->cached_str.Reset();
      b->cached_ab.Reset();
      b->cached_isolate = isolate;
    }
    b->cached_str.Reset(isolate, str);
    args.GetReturnValue().Set(str);
    return;
  }
  if (b->cached_isolate == isolate && !b->cached_ab.IsEmpty()) {
    args.GetReturnValue().Set(b->cached_ab.Get(isolate));
    return;
  }
  std::unique_ptr<BackingStore> backing = SharedArrayBuffer::NewBackingStore(
      (void *)b->source, b->size, [](void *, size_t, void *) {}, nullptr);
  Local<SharedArrayBuffer> ab =
      SharedArrayBuffer::New(isolate, std::move(backing));
  if (b->cached_isolate != isolate) {
    b->cached_str.Reset();
    b->cached_ab.Reset();
    b->cached_isolate = isolate;
  }
  b->cached_ab.Reset(isolate, ab);
  args.GetReturnValue().Set(ab);
}

/**
 * v8::RunMicroTasks:
 * Forces execution of pending microtasks (Promise reaction jobs and
 * queueMicrotask callbacks). Calls `isolate->PerformMicrotaskCheckpoint()` and
 * returns the current microtask scope depth.
 */
void v8::RunMicroTasks(const FunctionCallbackInfo<Value> &args) {
  Isolate *isolate = args.GetIsolate();
  isolate->PerformMicrotaskCheckpoint();
  args.GetReturnValue().Set(
      Integer::New(isolate, v8::MicrotasksScope::GetCurrentDepth(isolate)));
}

void v8::PumpMessageLoop(const FunctionCallbackInfo<Value> &args) {
  // Can be hooked to pump default platform message loop if asynchronous tasks
  // are posted.
}

/**
 * v8::NextTick:
 * Schedules a JavaScript callback function to run on the next microtask
 * checkpoint.
 */
void v8::NextTick(const FunctionCallbackInfo<Value> &args) {
  args.GetIsolate()->EnqueueMicrotask(args[0].As<Function>());
}

/**
 * v8::RegisterCallback:
 * Registers a native FFI execution trampoline (`exec_info`) with a JavaScript
 * callback function. Stores a persistent `Global<Function>` handle on the
 * `exec_info` struct so native code can invoke JS callbacks asynchronously.
 */
void v8::RegisterCallback(const FunctionCallbackInfo<Value> &args) {
  struct exec_info *info = reinterpret_cast<struct exec_info *>(
      (uint64_t)Local<Integer>::Cast(args[0])->Value());
  Local<Function> fn = args[1].As<Function>();
  int nargs = Local<Integer>::Cast(args[2])->Value();
  Isolate *isolate = args.GetIsolate();
  info->isolate = isolate;
  info->nargs = nargs;
  info->js_fn.Reset(isolate, Global<Function>(isolate, fn));
}

// TODO: UnregisterCallback

/**
 * v8::EvaluateModule:
 * Manages the execution lifecycle of an already loaded ES module identified by
 * its identity hash.
 *
 * ES Module States handled:
 * - kErrored: Rethrows or extracts the module exception.
 * - kEvaluated / kEvaluating: Returns the module namespace object immediately.
 * - kUninstantiated: Calls `InstantiateModule` with `v8::OnModuleInstantiate`.
 * - kInstantiated: Calls `Evaluate` to run top-level module code.
 */
void v8::EvaluateModule(const FunctionCallbackInfo<Value> &args) {
  Isolate *isolate = args.GetIsolate();
  Local<Context> context = isolate->GetCurrentContext();
  int identity = Local<Integer>::Cast(args[0])->Value();

  std::map<int, Global<Module>> *module_map =
      static_cast<std::map<int, Global<Module>> *>(isolate->GetData(0));
  if (!module_map || module_map->find(identity) == module_map->end()) {
    isolate->ThrowException(Exception::Error(
        String::NewFromUtf8Literal(isolate, "Module not found in module_map")));
    return;
  }
  Local<Module> module = (*module_map)[identity].Get(isolate);
  auto status = module->GetStatus();
  if (status == v8::Module::kErrored) {
    isolate->ThrowException(module->GetException());
    return;
  }
  if (status == v8::Module::kEvaluated || status == v8::Module::kEvaluating) {
    args.GetReturnValue().Set(module->GetModuleNamespace());
    return;
  }
  TryCatch try_catch(isolate);
  if (status == v8::Module::kUninstantiated) {
    Maybe<bool> result =
        module->InstantiateModule(context, v8::OnModuleInstantiate);
    if (result.IsNothing() || !result.FromMaybe(false) ||
        module->GetStatus() < v8::Module::kInstantiated) {
      if (try_catch.HasCaught() && !try_catch.HasTerminated()) {
        try_catch.ReThrow();
      } else if (module->GetStatus() == v8::Module::kErrored) {
        isolate->ThrowException(module->GetException());
      } else {
        isolate->ThrowException(Exception::Error(String::NewFromUtf8Literal(
            isolate, "Failed to instantiate module")));
      }
      return;
    }
  }
  Local<Value> retValue;
  if (!module->Evaluate(context).ToLocal(&retValue)) {
    if (try_catch.HasCaught() && !try_catch.HasTerminated()) {
      try_catch.ReThrow();
    } else if (module->GetStatus() == v8::Module::kErrored) {
      isolate->ThrowException(module->GetException());
    }
    return;
  }
  if (try_catch.HasCaught() && !try_catch.HasTerminated()) {
    try_catch.ReThrow();
    return;
  }
  if (module->GetStatus() == v8::Module::kErrored) {
    isolate->ThrowException(module->GetException());
    return;
  }
  isolate->PerformMicrotaskCheckpoint();
  args.GetReturnValue().Set(module->GetModuleNamespace());
}

/**
 * v8::UnloadModule:
 * Removes a compiled ES module from the Isolate's module cache map by its
 * identity hash.
 */
void v8::UnloadModule(const FunctionCallbackInfo<Value> &args) {
  Isolate *isolate = args.GetIsolate();
  int identity = Local<Integer>::Cast(args[0])->Value();
  std::map<int, Global<Module>> *module_map =
      static_cast<std::map<int, Global<Module>> *>(isolate->GetData(0));
  if (module_map) {
    (*module_map).erase(identity);
  }
}

/**
 * v8::LoadModule:
 * Compiles JavaScript source text into a V8 ES Module (`v8::Module`).
 *
 * Capabilities:
 * - Compiles source into bytecode/AST using
 * `v8::ScriptCompiler::CompileModule`.
 * - Supports V8 Code Caching (`v8::ScriptCompiler::CreateCodeCache` /
 * `kConsumeCodeCache`) for lightning-fast startup by reusing serialized JIT
 * compilation artifacts.
 * - Inspects static module dependency requests (`module->GetModuleRequests()`).
 * - Caches the module in `module_map` by identity hash.
 * - Returns a descriptor object to JS containing the module's identity hash,
 * dependency list, and status.
 */
void v8::LoadModule(const FunctionCallbackInfo<Value> &args) {
  Isolate *isolate = args.GetIsolate();
  Local<Context> context = isolate->GetCurrentContext();
  // Real, confirmed crash (not hypothetical): args[0].As<String>() below is
  // an unchecked cast - V8's ::As<T>() never validates, it just
  // reinterprets the handle. builtin() returns Null for a specifier that
  // isn't embedded in this binary, and on_module_load() (main.js/runtime
  // JS) passes that straight through with no null-check of its own - the
  // resulting type-confused "string" handle doesn't fail here, it crashes
  // much later and much less legibly, deep inside V8's own scanner
  // (ScannerStream::For -> V8_Fatal), once ScriptCompiler::CompileModule
  // actually tries to read it as a string. See LO.md's crash-reporting
  // section for the debugging session that found this.
  //
  // This check must run before the TryCatch below is constructed: a
  // ThrowException() while a local TryCatch is active gets captured by
  // it, not propagated to the JS caller - confirmed directly (the
  // exception was silently swallowed, `mod` ended up `undefined` instead
  // of the caller ever seeing a catchable error, until this was moved
  // above the TryCatch's declaration).
  if (!args[0]->IsString()) {
    isolate->ThrowException(Exception::TypeError(String::NewFromUtf8Literal(
        isolate, "loadModule: source must be a string (got null/non-string - "
                 "the module was likely not found/embedded)")));
    return;
  }
  TryCatch try_catch(isolate);
  Local<String> source = args[0].As<String>();
  Local<String> path = args[1].As<String>();

  String::Utf8Value src_utf8(isolate, source);
  std::string s_str = *src_utf8 ? *src_utf8 : "";
  if (!s_str.empty()) {
    std::vector<char> stripped(s_str.length() * 2 + 1024, 0);
    int stripped_len = ts_strip_types(s_str.c_str(), s_str.length(), stripped.data(), stripped.size());
    if (stripped_len > 0) {
      source = String::NewFromUtf8(isolate, stripped.data(), NewStringType::kNormal, stripped_len).ToLocalChecked();
    }
  }

  Local<PrimitiveArray> opts =
      PrimitiveArray::New(isolate, v8::HostDefinedOptions::kLength);
  opts->Set(isolate, v8::HostDefinedOptions::kType,
            Number::New(isolate, static_cast<int>(v8::ScriptType::kModule)));
  // https://github.com/nodejs/node/blob/main/src/compile_cache.cc#L247
  // https://github.com/nodejs/node/blob/75741a19524c3cf3a9671ee227e806cf842e9a86/src/node_builtins.cc#L365
  // opts->Set(isolate, produce_data_to_cache, true);
  ScriptOrigin baseorigin = B8G_SCRIPT_ORIGIN(isolate, path, true, opts);
  bool ok = false;
  Local<Module> module;
  if (args.Length() == 2) {
    ScriptCompiler::Source base(source, baseorigin);
    ok = ScriptCompiler::CompileModule(isolate, &base).ToLocal(&module);
  } else {
    Local<Object> meta = args[2].As<Object>();
//    Local<ArrayBuffer> ab = args[2].As<ArrayBuffer>();
//    v8::ScriptCompiler::CachedData cached((const uint8_t*)ab->Data(),
//    ab->ByteLength(),
//    v8::ScriptCompiler::CachedData::BufferPolicy::BufferNotOwned);
#if B8G_V8_INTERNAL_FIELD_TAG
    v8::ScriptCompiler::CachedData *cached =
        (v8::ScriptCompiler::CachedData *)
            meta->GetAlignedPointerFromInternalField(
                1, v8::kEmbedderDataTypeTagDefault);
#else
    v8::ScriptCompiler::CachedData *cached =
        (v8::ScriptCompiler::CachedData *)
            meta->GetAlignedPointerFromInternalField(1);
#endif
    ScriptCompiler::Source base(source, baseorigin, cached);
    ScriptCompiler::CompileOptions options = ScriptCompiler::kConsumeCodeCache;
    ok =
        ScriptCompiler::CompileModule(isolate, &base, options).ToLocal(&module);
  }
  if (!ok) {
    String::Utf8Value path(args.GetIsolate(), args[1]);
    String::Utf8Value err_msg(args.GetIsolate(), try_catch.Exception());
    fprintf(stderr, "Error compiling %s: %s\n", *path, *err_msg ? *err_msg : "unknown error");
    if (try_catch.HasCaught() && !try_catch.HasTerminated()) {
      try_catch.ReThrow();
    }
    return;
  }

  Local<ObjectTemplate> tpl = ObjectTemplate::New(isolate);
  Local<Object> data = tpl->NewInstance(context).ToLocalChecked();
  if (args.Length() == 2) {
    v8::ScriptCompiler::CreateCodeCache(module->GetUnboundModuleScript());
    v8::ScriptCompiler::CachedData *cache =
        v8::ScriptCompiler::CreateCodeCache(module->GetUnboundModuleScript());
    /*
        std::unique_ptr<BackingStore> backing = ArrayBuffer::NewBackingStore(
            (void*)cache->data, cache->length, v8::BackingStore::EmptyDeleter,
       nullptr); Local<ArrayBuffer> ab = ArrayBuffer::New(isolate,
       std::move(backing));
    */
    Local<ObjectTemplate> tpl = ObjectTemplate::New(isolate);
    tpl->SetInternalFieldCount(2);
    Local<Object> d = tpl->NewInstance(context).ToLocalChecked();

#if B8G_V8_INTERNAL_FIELD_TAG
    d->SetAlignedPointerInInternalField(1, cache,
                                        v8::kEmbedderDataTypeTagDefault);
#else
    d->SetAlignedPointerInInternalField(1, cache);
#endif
    //    d->Set(context, String::NewFromUtf8(isolate, "buffer")
    //      .ToLocalChecked(), ab).Check();
    data->Set(context, String::NewFromUtf8(isolate, "cache").ToLocalChecked(),
              d)
        .Check();
  }
  Local<Array> requests = Array::New(isolate);
  Local<FixedArray> module_requests = module->GetModuleRequests();
  int length = module_requests->Length();
  for (int i = 0; i < length; ++i) {
#if B8G_V8_FIXEDARRAY_GET_NO_CONTEXT
    Local<ModuleRequest> module_request =
        module_requests->Get(i).As<ModuleRequest>();
#else
    Local<ModuleRequest> module_request =
        module_requests->Get(context, i).As<ModuleRequest>();
#endif
    requests->Set(context, i, module_request->GetSpecifier()).Check();
  }
  std::map<int, Global<Module>> *module_map =
      static_cast<std::map<int, Global<Module>> *>(isolate->GetData(0));

  if (module_map) {
    (*module_map)
        .insert(std::make_pair(module->GetIdentityHash(),
                               Global<Module>(isolate, module)));
  }
  String::Utf8Value path_utf8(isolate, path);
  if (*path_utf8) {
    g_module_names[module->GetIdentityHash()] = *path_utf8;
  }
  data->Set(context, String::NewFromUtf8(isolate, "requests").ToLocalChecked(),
            requests)
      .Check();
  data->Set(context,
            String::NewFromUtf8(isolate, "isSourceTextModule").ToLocalChecked(),
            Boolean::New(isolate, module->IsSourceTextModule()))
      .Check();
  data->Set(context, String::NewFromUtf8(isolate, "status").ToLocalChecked(),
            Integer::New(isolate, module->GetStatus()))
      .Check();
  data->Set(context, String::NewFromUtf8(isolate, "specifier").ToLocalChecked(),
            path)
      .Check();
  data->Set(context, String::NewFromUtf8(isolate, "src").ToLocalChecked(),
            source)
      .Check();
  data->Set(context, String::NewFromUtf8(isolate, "identity").ToLocalChecked(),
            Integer::New(isolate, module->GetIdentityHash()))
      .Check();
  data->Set(context, String::NewFromUtf8(isolate, "scriptId").ToLocalChecked(),
            Integer::New(isolate, module->ScriptId()))
      .Check();
  args.GetReturnValue().Set(data);
}

/**
 * v8::Builtins:
 * Returns a JavaScript array containing the names of all embedded JavaScript
 * builtins.
 */
void v8::Builtins(const FunctionCallbackInfo<Value> &args) {
  Isolate *isolate = args.GetIsolate();
  Local<Context> context = isolate->GetCurrentContext();
  Local<Array> b = Array::New(isolate);
  int i = 0;
  for (auto const &builtin : builtins) {
    if (builtin.first.rfind("lo:", 0) == 0)
      continue;
    b->Set(context, i++,
           String::NewFromUtf8(isolate, builtin.first.c_str(),
                               NewStringType::kNormal, builtin.first.length())
               .ToLocalChecked())
        .Check();
  }
  args.GetReturnValue().Set(b);
}

/**
 * v8::Libraries:
 * Returns a JavaScript array containing the names of all registered native
 * C/C++ plugins.
 */
void v8::Libraries(const FunctionCallbackInfo<Value> &args) {
  Isolate *isolate = args.GetIsolate();
  Local<Context> context = isolate->GetCurrentContext();
  Local<Array> m = Array::New(isolate);
  int i = 0;
  for (auto const &module : modules) {
    m->Set(context, i++,
           String::NewFromUtf8(isolate, module.first.c_str(),
                               NewStringType::kNormal, module.first.length())
               .ToLocalChecked())
        .Check();
  }
  args.GetReturnValue().Set(m);
}

/**
 * v8::SetModuleCallbacks:
 * Associates the JavaScript-side module resolution functions with the current
 * V8 Context. Stores:
 * - Slot 1: async resolver function (used by dynamic `import()`)
 * - Slot 2: sync resolver function (used by static `import ... from '...'`)
 * V8 contexts allow embedders to stash arbitrary data in
 * `context->SetEmbedderData(index, data)`.
 */
void v8::SetModuleCallbacks(const FunctionCallbackInfo<Value> &args) {
  Local<Context> context = args.GetIsolate()->GetCurrentContext();
  context->SetEmbedderData(1, args[0].As<Function>()); // async resolver
  context->SetEmbedderData(2, args[1].As<Function>()); // sync resolver
}

/* ============================================================================
 * Fast API Calls & Low-Level Primitives
 * ============================================================================
 * Functions below provide direct, high-speed access to OS syscalls, raw memory,
 * timers, and string conversions. Both slow (standard callback) and fast (JIT
 * CFunction) implementations are provided where applicable.
 * ============================================================================
 */

void v8::GetErrno(const FunctionCallbackInfo<Value> &args) {
  args.GetReturnValue().Set(errno);
}

int v8::fastGetErrno(void *p) { return errno; }

void v8::SetErrno(const FunctionCallbackInfo<Value> &args) {
  errno = Local<Integer>::Cast(args[0])->Value();
}

void v8::fastSetErrno(void *p, int32_t e) { errno = e; }

/**
 * v8::hrtime:
 * Monotonic high-resolution timer returning nanoseconds since an arbitrary
 * start point. Uses `QueryPerformanceCounter` on Windows and
 * `clock_gettime(CLOCK_MONOTONIC)` on POSIX.
 */
uint64_t v8::hrtime() {
#if defined(_WIN32)
  // High-resolution counter implementation on Windows
  LARGE_INTEGER counter;
  double scaled_freq;
  double result;
  if (hrtime_frequency_ == 0) {
    LARGE_INTEGER perf_frequency;
    if (QueryPerformanceFrequency(&perf_frequency)) {
      hrtime_frequency_ = perf_frequency.QuadPart;
    }
    if (hrtime_frequency_ == 0)
      return 0;
  }
  if (!QueryPerformanceCounter(&counter))
    return 0;
  scaled_freq = (double)hrtime_frequency_ / 1000000000;
  result = (double)counter.QuadPart / scaled_freq;
  return (uint64_t)result;
#else
  struct timespec t;
  if (clock_gettime(CLOCK_MONOTONIC, &t))
    return 0;
  return (t.tv_sec * (uint64_t)1e9) + t.tv_nsec;
#endif
}

void v8::HRTime(const FunctionCallbackInfo<Value> &args) {
  uint64_t *v1 = reinterpret_cast<uint64_t *>(
      (uint64_t)Local<Integer>::Cast(args[0])->Value());
  v1[0] = hrtime();
}

void v8::fastHRTime(void *p, uint64_t *p_ret) { p_ret[0] = hrtime(); }

/**
 * v8::GetAddress:
 * Unpacks the physical memory address (pointer) of a JavaScript TypedArray's
 * buffer. Writes the 64-bit raw pointer into a destination Uint32Array (as 2x
 * 32-bit integers).
 *
 * Essential for zero-copy FFI: allows JavaScript code to pass pointers to
 * native C functions.
 */
void v8::GetAddress(const FunctionCallbackInfo<Value> &args) {
  Local<TypedArray> ta = args[0].As<TypedArray>();
  uint8_t *ptr = (uint8_t *)ta->Buffer()->Data() + ta->ByteOffset();
  ((uint64_t *)args[1].As<Uint32Array>()->Buffer()->Data())[0] = (uint64_t)ptr;
}

/**
 * v8::Utf8Length & v8::fastUtf8Length:
 * Calculates the UTF-8 byte length of a string without full encoding.
 */
void v8::Utf8Length(const FunctionCallbackInfo<Value> &args) {
  Isolate *isolate = args.GetIsolate();
#if B8G_V8_STRING_WRITE_V2
  args.GetReturnValue().Set(
      Integer::New(isolate, args[0].As<String>()->Utf8LengthV2(isolate)));
#else
  args.GetReturnValue().Set(
      Integer::New(isolate, args[0].As<String>()->Utf8Length(isolate)));
#endif
}

int32_t v8::fastUtf8Length(void *p, struct FastOneByteString *const p_str) {
  return p_str->length;
}

/**
 * v8::SharedMemoryUsage:
 * Queries V8's read-only shared memory statistics across isolates.
 * Fills a BigUint64Array with: read_only_space_size, read_only_space_used_size,
 * physical_size.
 */
void v8::SharedMemoryUsage(const FunctionCallbackInfo<Value> &args) {
  v8::SharedMemoryStatistics v8_shm_stats;
  v8::V8::GetSharedMemoryStatistics(&v8_shm_stats);
  Local<BigUint64Array> array = args[0].As<BigUint64Array>();
  uint64_t *fields = static_cast<uint64_t *>(array->Buffer()->Data());
  fields[0] = v8_shm_stats.read_only_space_size();
  fields[1] = v8_shm_stats.read_only_space_used_size();
  fields[2] = v8_shm_stats.read_only_space_physical_size();
}

/**
 * v8::HeapUsage:
 * Fetches V8 garbage collector and heap statistics for the active Isolate.
 * Writes metrics into a destination BigUint64Array:
 * - total_heap_size, used_heap_size, external_memory
 * - does_zap_garbage, heap_size_limit, malloced_memory
 * - detached_contexts, native_contexts, peak_malloced_memory
 * - total_available_size, executable_heap_size, physical_size
 */
void v8::HeapUsage(const FunctionCallbackInfo<Value> &args) {
  Isolate *isolate = args.GetIsolate();
  HeapStatistics v8_heap_stats;
  isolate->GetHeapStatistics(&v8_heap_stats);
  Local<BigUint64Array> array = args[0].As<BigUint64Array>();
  uint64_t *fields = static_cast<uint64_t *>(array->Buffer()->Data());
  fields[0] = v8_heap_stats.total_heap_size();
  fields[1] = v8_heap_stats.used_heap_size();
  fields[2] = v8_heap_stats.external_memory();
  fields[3] = v8_heap_stats.does_zap_garbage();
  fields[4] = v8_heap_stats.heap_size_limit();
  fields[5] = v8_heap_stats.malloced_memory();
  fields[6] = v8_heap_stats.number_of_detached_contexts();
  fields[7] = v8_heap_stats.number_of_native_contexts();
  fields[8] = v8_heap_stats.peak_malloced_memory();
  fields[9] = v8_heap_stats.total_available_size();
  fields[10] = v8_heap_stats.total_heap_size_executable();
  fields[11] = v8_heap_stats.total_physical_size();
}

/**
 * v8::GetMeta:
 * Introspects internal V8 memory representations of strings and buffers.
 * For strings: reveals whether V8 is storing the string as Latin1 (one-byte),
 * UTF-16 (two-byte), or external memory.
 * For buffers: reveals whether they are shared, detachable, or external.
 */
void v8::GetMeta(const FunctionCallbackInfo<Value> &args) {
  Isolate *isolate = args.GetIsolate();
  Local<Context> context = isolate->GetCurrentContext();
  Local<Object> meta = args[1].As<Object>();
  if (args[0]->IsString()) {
    Local<String> str = args[0].As<String>();
    if (str->IsExternalOneByte()) {
      meta->Set(context,
                String::NewFromUtf8Literal(isolate, "isExternalOneByte",
                                           NewStringType::kInternalized),
                v8::Boolean::New(isolate, true))
          .Check();
    } else if (str->IsOneByte()) {
      meta->Set(context,
                String::NewFromUtf8Literal(isolate, "isOneByte",
                                           NewStringType::kInternalized),
                v8::Boolean::New(isolate, true))
          .Check();
    } else {
      meta->Set(context,
                String::NewFromUtf8Literal(isolate, "isTwoByte",
                                           NewStringType::kInternalized),
                v8::Boolean::New(isolate, true))
          .Check();
    }
    return;
  }
  bool isExternal = false;
  bool isDetachable = false;
  bool isShared = false;
  if (args[0]->IsArrayBuffer()) {
    Local<ArrayBuffer> buf = args[0].As<ArrayBuffer>();
    isExternal = buf->IsExternal();
    isDetachable = buf->IsDetachable();
  } else if (args[0]->IsSharedArrayBuffer()) {
    Local<SharedArrayBuffer> buf = args[0].As<SharedArrayBuffer>();
    isExternal = buf->IsExternal();
    isShared = true;
  } else if (args[0]->IsTypedArray()) {
    Local<ArrayBuffer> buf = args[0].As<TypedArray>()->Buffer();
    isExternal = buf->IsExternal();
    isDetachable = buf->IsDetachable();
  }
  meta->Set(context,
            String::NewFromUtf8Literal(isolate, "isExternal",
                                       NewStringType::kInternalized),
            v8::Boolean::New(isolate, isExternal))
      .Check();
  meta->Set(context,
            String::NewFromUtf8Literal(isolate, "isDetachable",
                                       NewStringType::kInternalized),
            v8::Boolean::New(isolate, isDetachable))
      .Check();
  meta->Set(context,
            String::NewFromUtf8Literal(isolate, "isShared",
                                       NewStringType::kInternalized),
            v8::Boolean::New(isolate, isShared))
      .Check();
}

/**
 * v8::ReadMemory & v8::fastReadMemory:
 * Directly copies bytes from a raw memory address into a destination buffer
 * using `memcpy`.
 */
void v8::ReadMemory(const FunctionCallbackInfo<Value> &args) {
  char *dest = reinterpret_cast<char *>(Local<Integer>::Cast(args[0])->Value());
  void *start = reinterpret_cast<void *>(
      (uint64_t)Local<Integer>::Cast(args[1])->Value());
  uint32_t size = Local<Integer>::Cast(args[2])->Value();
  memcpy(dest, start, size);
}

void v8::fastReadMemory(void *p, uint64_t *p_buf, void *start, uint32_t size) {
  memcpy(p_buf, start, size);
}

void v8::ReadMemoryAtOffset(const FunctionCallbackInfo<Value> &args) {
  uint32_t off = Local<Integer>::Cast(args[3])->Value();
  char *dest =
      reinterpret_cast<char *>(Local<Integer>::Cast(args[0])->Value()) + off;
  void *start = reinterpret_cast<void *>(
      (uint64_t)Local<Integer>::Cast(args[1])->Value());
  uint32_t size = Local<Integer>::Cast(args[2])->Value();
  memcpy(dest, start, size);
}

void v8::fastReadMemoryAtOffset(void *p, uint64_t *p_buf, void *start,
                                uint32_t size, uint32_t off) {
  uint8_t *ptr = (uint8_t *)p_buf + off;
  memcpy(ptr, start, size);
}

/**
 * v8::WrapMemory:
 * Wraps an arbitrary native memory address into a JavaScript `ArrayBuffer`
 * without copying data. If `free_memory != 0`, passes `v8::FreeMemory` so V8
 * calls `free(start)` when GC collects the buffer. If `free_memory == 0`,
 * passes `EmptyDeleter` leaving lifecycle management to the native caller.
 */
void v8::WrapMemory(const FunctionCallbackInfo<Value> &args) {
  Isolate *isolate = args.GetIsolate();
  uint64_t start64 = (uint64_t)Local<Number>::Cast(args[0])->Value();
  uint32_t size = (uint32_t)Local<Integer>::Cast(args[1])->Value();
  void *start = reinterpret_cast<void *>(start64);
  int32_t free_memory = 0;
  if (args.Length() > 2) {
    free_memory = (int32_t)Local<Integer>::Cast(args[2])->Value();
  }
  if (free_memory == 0) {
    std::unique_ptr<BackingStore> backing = ArrayBuffer::NewBackingStore(
        start, size, v8::BackingStore::EmptyDeleter, nullptr);
    Local<ArrayBuffer> ab = ArrayBuffer::New(isolate, std::move(backing));
    args.GetReturnValue().Set(ab);
    return;
  }
  std::unique_ptr<BackingStore> backing =
      ArrayBuffer::NewBackingStore(start, size, v8::FreeMemory, nullptr);
  Local<ArrayBuffer> ab = ArrayBuffer::New(isolate, std::move(backing));
  args.GetReturnValue().Set(ab);
}

/**
 * v8::WrapMemoryShared:
 * Wraps an arbitrary native memory address into a `SharedArrayBuffer`.
 *
 * Essential for Multi-Isolate Concurrency:
 * A SharedArrayBuffer can be shared across multiple V8 Isolates and threads!
 * All Isolates read and write the exact same underlying native memory
 * simultaneously using JS `Atomics` or native synchronization primitives.
 */
void v8::WrapMemoryShared(const FunctionCallbackInfo<Value> &args) {
  Isolate *isolate = args.GetIsolate();
  uint64_t start64 = (uint64_t)Local<Number>::Cast(args[0])->Value();
  uint32_t size = (uint32_t)Local<Integer>::Cast(args[1])->Value();
  void *start = reinterpret_cast<void *>(start64);
  int32_t free_memory = 0;
  if (args.Length() > 2) {
    free_memory = (int32_t)Local<Integer>::Cast(args[2])->Value();
  }
  if (free_memory == 0) {
    std::unique_ptr<BackingStore> backing = SharedArrayBuffer::NewBackingStore(
        start, size, v8::BackingStore::EmptyDeleter, nullptr);
    Local<SharedArrayBuffer> ab =
        SharedArrayBuffer::New(isolate, std::move(backing));
    args.GetReturnValue().Set(ab);
    return;
  }
  std::unique_ptr<BackingStore> backing =
      SharedArrayBuffer::NewBackingStore(start, size, v8::FreeMemory, nullptr);
  Local<SharedArrayBuffer> ab =
      SharedArrayBuffer::New(isolate, std::move(backing));
  args.GetReturnValue().Set(ab);
}

/**
 * v8::UnWrapMemory:
 * Detaches an ArrayBuffer (`ab->Detach()`).
 * Once detached, all JS TypedArray views on this buffer become zero-length and
 * inaccessible. Useful for transferring ownership or explicitly releasing
 * underlying memory.
 */
void v8::UnWrapMemory(const FunctionCallbackInfo<Value> &args) {
  Local<ArrayBuffer> ab = args[0].As<ArrayBuffer>();
  ab->Detach();
}

#if defined(_WIN32) && !defined(strdup)
#define strdup _strdup
#endif

static inline uint8_t fastcall_needs_unwrap(uint8_t t) {
  if (t == FastTypes::buffer) return 1;
  if (t == FastTypes::u32array) return 1;
  if (t == FastTypes::pointer) return 1;
  if (t == FastTypes::u64) return 1;
  if (t == FastTypes::i64) return 1;
  return 0;
}

static inline v8::CTypeInfo* CTypeFromFastType(uint8_t v8Type) {
  switch (v8Type) {
    case FastTypes::boolean:
      return new v8::CTypeInfo(v8::CTypeInfo::Type::kBool);
    case FastTypes::i8:
    case FastTypes::i16:
    case FastTypes::i32:
      return new v8::CTypeInfo(v8::CTypeInfo::Type::kInt32);
    case FastTypes::u8:
    case FastTypes::u16:
    case FastTypes::u32:
      return new v8::CTypeInfo(v8::CTypeInfo::Type::kUint32);
    case FastTypes::f32:
      return new v8::CTypeInfo(v8::CTypeInfo::Type::kFloat32);
    case FastTypes::f64:
      return new v8::CTypeInfo(v8::CTypeInfo::Type::kFloat64);
    case FastTypes::i64:
    case FastTypes::iSize:
      return new v8::CTypeInfo(v8::CTypeInfo::Type::kInt64);
    case FastTypes::u64:
    case FastTypes::uSize:
    case FastTypes::pointer:
    case FastTypes::function:
      return new v8::CTypeInfo(v8::CTypeInfo::Type::kUint64);
    case FastTypes::string:
      return new v8::CTypeInfo(v8::CTypeInfo::Type::kSeqOneByteString);
    case FastTypes::buffer:
    case FastTypes::u32array:
      return new v8::CTypeInfo(v8::CTypeInfo::Type::kUint64);
    case FastTypes::empty:
    default:
      return new v8::CTypeInfo(v8::CTypeInfo::Type::kVoid);
  }
}

extern "C" {
B8G_EXPORT void v8_fastcall(v8_fastcall_t *state) {
  if (!state || !state->fn)
    return;
  ((v8_fast_call_fn)state->fn)(&state->args);
}
}

void v8::FastcallSlowCallback(const FunctionCallbackInfo<Value> &args) {
  Isolate *isolate = args.GetIsolate();
  HandleScope scope(isolate);
#if B8G_V8_INTERNAL_FIELD_TAG
  v8_fastcall_t *state = (v8_fastcall_t *)args.Data()
                             .As<Object>()
                             ->GetAlignedPointerFromInternalField(
                                 1, v8::kEmbedderDataTypeTagDefault);
#else
  v8_fastcall_t *state = (v8_fastcall_t *)args.Data()
                             .As<Object>()
                             ->GetAlignedPointerFromInternalField(1);
#endif
  if (!state)
    return;

  int r = 1;
  int s = 0;
  char *temp_strs[100];
  for (int i = 0; i < state->nparam; i++) {
    switch (state->param[i]) {
    case FastTypes::string: {
      String::Utf8Value arg0(isolate, args[i]);
      temp_strs[s] = strdup(*arg0);
      state->args[r++] = (uint64_t)temp_strs[s++];
      break;
    }
    case FastTypes::u32:
      state->args[r++] = (uint32_t)Local<Integer>::Cast(args[i])->Value();
      break;
    case FastTypes::u16:
      state->args[r++] = (uint16_t)Local<Integer>::Cast(args[i])->Value();
      break;
    case FastTypes::u8:
      state->args[r++] = (uint8_t)Local<Integer>::Cast(args[i])->Value();
      break;
    case FastTypes::boolean:
      state->args[r++] = (bool)Local<Integer>::Cast(args[i])->Value();
      break;
    case FastTypes::i32:
      state->args[r++] = (int32_t)Local<Integer>::Cast(args[i])->Value();
      break;
    case FastTypes::i16:
      state->args[r++] = (int16_t)Local<Integer>::Cast(args[i])->Value();
      break;
    case FastTypes::i8:
      state->args[r++] = (int8_t)Local<Integer>::Cast(args[i])->Value();
      break;
    case FastTypes::i64:
    case FastTypes::iSize:
      state->args[r++] = (int64_t)Local<Number>::Cast(args[i])->Value();
      break;
    case FastTypes::u64:
    case FastTypes::pointer:
    case FastTypes::uSize:
      state->args[r++] = (uint64_t)Local<Number>::Cast(args[i])->Value();
      break;
    case FastTypes::buffer: {
      Local<Uint8Array> u8 = args[i].As<Uint8Array>();
      state->args[r++] =
          (uint64_t)((uint8_t *)u8->Buffer()->Data() + u8->ByteOffset());
      break;
    }
    case FastTypes::u32array: {
      Local<Uint32Array> u32 = args[i].As<Uint32Array>();
      state->args[r++] =
          (uint64_t)((uint8_t *)u32->Buffer()->Data() + u32->ByteOffset());
      break;
    }
    case FastTypes::function:
      break;
    case FastTypes::f32: {
      float src = (float)args[i].As<v8::Number>()->Value();
      float *dst = (float *)&state->args[r++];
      *dst = src;
      break;
    }
    case FastTypes::f64: {
      double src = (double)args[i].As<v8::Number>()->Value();
      double *dst = (double *)&state->args[r++];
      *dst = src;
      break;
    }
    default:
      break;
    }
  }

  v8_fastcall(state);

  for (int i = 0; i < s; i++) {
    free(temp_strs[i]);
  }

  switch (state->result) {
  case FastTypes::i32:
    args.GetReturnValue().Set((int32_t)state->args[0]);
    break;
  case FastTypes::u32:
    args.GetReturnValue().Set((uint32_t)state->args[0]);
    break;
  case FastTypes::boolean:
    args.GetReturnValue().Set((bool)state->args[0]);
    break;
  case FastTypes::f32: {
    float *dst = (float *)&state->args[0];
    args.GetReturnValue().Set(Number::New(isolate, *dst));
    break;
  }
  case FastTypes::f64: {
    double *dst = (double *)&state->args[0];
    args.GetReturnValue().Set(Number::New(isolate, *dst));
    break;
  }
  case FastTypes::i64: {
    int64_t *res = reinterpret_cast<int64_t *>(
        (uint64_t)Local<Integer>::Cast(args[args.Length() - 1])->Value());
    *res = state->args[0];
    break;
  }
  case FastTypes::buffer:
  case FastTypes::u32array:
  case FastTypes::u64:
  case FastTypes::pointer: {
    uint64_t *res = reinterpret_cast<uint64_t *>(
        (uint64_t)Local<Integer>::Cast(args[args.Length() - 1])->Value());
    *res = state->args[0];
    break;
  }
  case FastTypes::empty:
  default:
    break;
  }
}

void v8::BindFastcall(const FunctionCallbackInfo<Value> &args) {
  Isolate *isolate = args.GetIsolate();
  Local<Context> context = isolate->GetCurrentContext();
  uint64_t state_addr = 0;
  if (args[0]->IsBigInt()) {
    state_addr = args[0].As<v8::BigInt>()->Uint64Value();
  } else {
    state_addr = (uint64_t)Local<Number>::Cast(args[0])->Value();
  }
  v8_fastcall_t *state = reinterpret_cast<v8_fastcall_t *>(state_addr);

  Local<ObjectTemplate> tpl = ObjectTemplate::New(isolate);
  tpl->SetInternalFieldCount(2);
  Local<Object> data = tpl->NewInstance(context).ToLocalChecked();
#if B8G_V8_INTERNAL_FIELD_TAG
  data->SetAlignedPointerInInternalField(1, state, v8::kEmbedderDataTypeTagDefault);
#else
  data->SetAlignedPointerInInternalField(1, state);
#endif

  uint8_t unwrap = fastcall_needs_unwrap(state->result);
  int fastlen = state->nparam + 1 + unwrap;
  CTypeInfo *cargs = (CTypeInfo *)calloc(fastlen, sizeof(CTypeInfo));
  cargs[0] = CTypeInfo(CTypeInfo::Type::kV8Value);
  for (int i = 0; i < state->nparam; i++) {
    uint8_t ptype = state->param[i];
    cargs[i + 1] = *CTypeFromFastType(ptype);
  }
  CTypeInfo *rc;
  if (unwrap) {
    cargs[fastlen - 1] = *CTypeFromFastType(FastTypes::u32array);
    rc = CTypeFromFastType(FastTypes::empty);
  } else {
    rc = CTypeFromFastType(state->result);
  }

  CFunctionInfo *info = new CFunctionInfo(*rc, fastlen, cargs);
  CFunction *fastCFunc = new CFunction(state->wrapper, info);

  Local<FunctionTemplate> funcTemplate = FunctionTemplate::New(
      isolate, FastcallSlowCallback, data, Local<Signature>(), 0,
      v8::ConstructorBehavior::kThrow, v8::SideEffectType::kHasNoSideEffect,
      fastCFunc);

  Local<Function> fun = funcTemplate->GetFunction(context).ToLocalChecked();
  args.GetReturnValue().Set(fun);
}

void v8::BindSlowcall(const FunctionCallbackInfo<Value> &args) {
  Isolate *isolate = args.GetIsolate();
  Local<Context> context = isolate->GetCurrentContext();
  uint64_t state_addr = 0;
  if (args[0]->IsBigInt()) {
    state_addr = args[0].As<v8::BigInt>()->Uint64Value();
  } else {
    state_addr = (uint64_t)Local<Number>::Cast(args[0])->Value();
  }
  v8_fastcall_t *state = reinterpret_cast<v8_fastcall_t *>(state_addr);

  Local<ObjectTemplate> tpl = ObjectTemplate::New(isolate);
  tpl->SetInternalFieldCount(2);
  Local<Object> data = tpl->NewInstance(context).ToLocalChecked();
#if B8G_V8_INTERNAL_FIELD_TAG
  data->SetAlignedPointerInInternalField(1, state, v8::kEmbedderDataTypeTagDefault);
#else
  data->SetAlignedPointerInInternalField(1, state);
#endif

  Local<FunctionTemplate> funcTemplate = FunctionTemplate::New(
      isolate, FastcallSlowCallback, data, Local<Signature>(), 0,
      v8::ConstructorBehavior::kThrow, v8::SideEffectType::kHasNoSideEffect,
      nullptr);

  Local<Function> fun = funcTemplate->GetFunction(context).ToLocalChecked();
  args.GetReturnValue().Set(fun);
}


/**
 * v8::SetFlags:
 * Dynamically modifies V8 engine flags at runtime (e.g.
 * `lo.setFlags("--trace-gc")`).
 */
void v8::SetFlags(const FunctionCallbackInfo<Value> &args) {
  String::Utf8Value flags(args.GetIsolate(), args[0]);
  V8::SetFlagsFromString(*flags);
}

/**
 * v8::Utf8Encode & v8::latin1Encode:
 * Encodes a JavaScript string into a newly allocated Uint8Array containing raw
 * bytes. Handles one-byte (Latin1) and multi-byte (UTF-8) strings efficiently.
 */
void v8::Utf8Encode(const FunctionCallbackInfo<Value> &args) {
  Isolate *isolate = args.GetIsolate();
  Local<String> str = args[0].As<String>();
  if (str->IsOneByte()) {
    int size = str->Length();
    std::unique_ptr<BackingStore> backing =
        ArrayBuffer::NewBackingStore(isolate, size);
#if B8G_V8_STRING_WRITE_V2
    str->WriteOneByteV2(isolate, 0, size,
                        static_cast<uint8_t *>(backing->Data()),
                        String::WriteFlags::kNone);
#else
    str->WriteOneByte(isolate, static_cast<uint8_t *>(backing->Data()), 0, size,
                      String::NO_NULL_TERMINATION);
#endif
    Local<ArrayBuffer> ab = ArrayBuffer::New(isolate, std::move(backing));
    args.GetReturnValue().Set(Uint8Array::New(ab, 0, size));
    return;
  }
#if B8G_V8_STRING_WRITE_V2
  int size = str->Utf8LengthV2(isolate);
  std::unique_ptr<BackingStore> backing =
      ArrayBuffer::NewBackingStore(isolate, size);
  size_t written = 0;
  str->WriteUtf8V2(isolate, static_cast<char *>(backing->Data()), size,
                   String::WriteFlags::kNone, &written);
#else
  int size = str->Utf8Length(isolate);
  std::unique_ptr<BackingStore> backing =
      ArrayBuffer::NewBackingStore(isolate, size);
  str->WriteUtf8(isolate, static_cast<char *>(backing->Data()), size, nullptr,
                 String::NO_NULL_TERMINATION);
#endif
  Local<ArrayBuffer> ab = ArrayBuffer::New(isolate, std::move(backing));
  args.GetReturnValue().Set(Uint8Array::New(ab, 0, size));
}

void v8::latin1Encode(const FunctionCallbackInfo<Value> &args) {
  Isolate *isolate = args.GetIsolate();
  Local<String> str = args[0].As<String>();
  int size = str->Length();
  std::unique_ptr<BackingStore> backing =
      ArrayBuffer::NewBackingStore(isolate, size);
#if B8G_V8_STRING_WRITE_V2
  str->WriteOneByteV2(isolate, 0, size, static_cast<uint8_t *>(backing->Data()),
                      String::WriteFlags::kNone);
#else
  str->WriteOneByte(isolate, static_cast<uint8_t *>(backing->Data()), 0, size,
                    String::NO_NULL_TERMINATION);
#endif
  Local<ArrayBuffer> ab = ArrayBuffer::New(isolate, std::move(backing));
  args.GetReturnValue().Set(Uint8Array::New(ab, 0, size));
}

/**
 * v8::Utf8Decode & v8::Latin1Decode:
 * Creates a JavaScript string directly from a raw memory pointer containing
 * UTF-8 or Latin1 bytes.
 */
void v8::Utf8Decode(const FunctionCallbackInfo<Value> &args) {
  Isolate *isolate = args.GetIsolate();
  if (args.Length() == 0 || args[0].IsEmpty())
    return;
  if (args[0]->IsUint8Array()) {
    Local<Uint8Array> u8 = args[0].As<Uint8Array>();
    char *str =
        reinterpret_cast<char *>(u8->Buffer()->Data()) + u8->ByteOffset();
    int size = static_cast<int>(u8->ByteLength());
    args.GetReturnValue().Set(
        String::NewFromUtf8(isolate, str, NewStringType::kNormal, size)
            .ToLocalChecked());
    return;
  }
  int size = -1;
  if (args.Length() > 1) {
    size = Local<Integer>::Cast(args[1])->Value();
  }
  char *str = reinterpret_cast<char *>(
      (uint64_t)Local<Integer>::Cast(args[0])->Value());
  args.GetReturnValue().Set(
      String::NewFromUtf8(isolate, str, NewStringType::kNormal, size)
          .ToLocalChecked());
}

void v8::Latin1Decode(const FunctionCallbackInfo<Value> &args) {
  int size = -1;
  if (args.Length() > 1) {
    size = Local<Integer>::Cast(args[1])->Value();
  }
  uint8_t *str = reinterpret_cast<uint8_t *>(
      (uint64_t)Local<Integer>::Cast(args[0])->Value());
  args.GetReturnValue().Set(String::NewFromOneByte(args.GetIsolate(), str,
                                                   NewStringType::kNormal, size)
                                .ToLocalChecked());
}
/*
void v8::Utf8EncodeInto(const FunctionCallbackInfo<Value> &args) {
  Isolate *isolate = args.GetIsolate();
  Local<String> str = args[0].As<String>();
  if (str->IsOneByte()) {
    int size = str->Length();
    Local<Uint8Array> u8 = args[1].As<Uint8Array>();
    uint8_t* dest = (uint8_t*)u8->Buffer()->Data() + u8->ByteOffset();
    int written = str->WriteOneByte(isolate, dest, 0, size,
      String::NO_NULL_TERMINATION);
    args.GetReturnValue().Set(Integer::New(isolate, written));
    return;
  }
  int written = 0;
  int size = str->Utf8Length(isolate);
  Local<Uint8Array> u8 = args[1].As<Uint8Array>();
  char* dest = (char*)u8->Buffer()->Data() + u8->ByteOffset();
  str->WriteUtf8(isolate, dest, size, &written,
    String::NO_NULL_TERMINATION | String::REPLACE_INVALID_UTF8);
  args.GetReturnValue().Set(Integer::New(isolate, written));
}
*/
/*
void v8::Utf8EncodeInto(const FunctionCallbackInfo<Value> &args) {
  Isolate *isolate = args.GetIsolate();
  Local<String> str = args[0].As<String>();
  int chars_written = 0;
  //int size = str->Utf8Length(isolate);
  Local<Uint8Array> u8 = args[1].As<Uint8Array>();
  char* dest = (char*)u8->Buffer()->Data() + u8->ByteOffset();
  int written = str->WriteUtf8(isolate, dest, -1, &chars_written,
    String::NO_NULL_TERMINATION | String::HINT_MANY_WRITES_EXPECTED);
  args.GetReturnValue().Set(Integer::New(isolate, written));
}

int32_t v8::fastUtf8EncodeInto (void* p, struct FastOneByteString*
  const p_str, uint64_t* p_buf) {
  memcpy(p_buf, p_str->data, p_str->length);
  return p_str->length;
}
*/
/**
 * v8::Utf8EncodeInto & v8::fastUtf8EncodeInto:
 * Encodes a JavaScript string directly into a pre-allocated native memory
 * destination buffer. Avoids any intermediate heap allocations or JavaScript
 * ArrayBuffer wrappers! Returns the number of bytes written.
 */
void v8::Utf8EncodeInto(const FunctionCallbackInfo<Value> &args) {
  Isolate *isolate = args.GetIsolate();
  Local<String> str = args[0].As<String>();
  if (str->IsOneByte()) {
    uint8_t *dest =
        reinterpret_cast<uint8_t *>(Local<Integer>::Cast(args[1])->Value());
#if B8G_V8_STRING_WRITE_V2
    size_t written = str->Length();
    str->WriteOneByteV2(isolate, 0, written, dest,
                        String::WriteFlags::kNullTerminate);
#else
    int written = str->WriteOneByte(isolate, dest, 0, str->Length());
#endif
    args.GetReturnValue().Set(Integer::New(isolate, written));
    return;
  }
  char *dest = reinterpret_cast<char *>(Local<Integer>::Cast(args[1])->Value());
#if B8G_V8_STRING_WRITE_V2
  size_t written;
  str->WriteUtf8V2(isolate, dest, -1, String::WriteFlags::kNullTerminate,
                   &written);
#else
  int written = str->WriteUtf8(isolate, dest, -1, nullptr);
#endif
  args.GetReturnValue().Set(Integer::New(isolate, written));
}

int32_t v8::fastUtf8EncodeInto(void *p, struct FastOneByteString *const p_str,
                               void *p_buf) {
  memcpy(p_buf, p_str->data, p_str->length);
  return p_str->length;
}

void v8::Utf8EncodeIntoAtOffset(const FunctionCallbackInfo<Value> &args) {
  Isolate *isolate = args.GetIsolate();
  Local<String> str = args[0].As<String>();
  uint32_t off = Local<Integer>::Cast(args[2])->Value();
  char *dest =
      reinterpret_cast<char *>(Local<Integer>::Cast(args[1])->Value()) + off;
#if B8G_V8_STRING_WRITE_V2
  size_t written;
  str->WriteUtf8V2(isolate, dest, -1, String::WriteFlags::kNone, &written);
#else
  int written =
      str->WriteUtf8(isolate, dest, -1, nullptr, String::NO_NULL_TERMINATION);
#endif
  args.GetReturnValue().Set(Integer::New(isolate, written));
}

int32_t v8::fastUtf8EncodeIntoAtOffset(void *p,
                                       struct FastOneByteString *const p_str,
                                       uint64_t *p_buf, uint32_t off) {
  uint8_t *dest = (uint8_t *)p_buf + off;
  memcpy(dest, p_str->data, p_str->length);
  return p_str->length;
}

/**
 * v8::GetIsolateStartAddress:
 * Returns the function pointer to `v8_start_isolate` in a buffer.
 * Used when creating new worker threads via POSIX `pthread_create` or Windows
 * `CreateThread`.
 */
void v8::GetIsolateStartAddress(const FunctionCallbackInfo<Value> &args) {
  Local<ArrayBuffer> ab = args[0].As<Uint32Array>()->Buffer();
  ((void **)ab->Data())[0] = (void *)&v8_start_isolate;
}

void v8::Print(const FunctionCallbackInfo<Value> &args) {
  Isolate *isolate = args.GetIsolate();
  if (args[0].IsEmpty())
    return;
  String::Utf8Value str(isolate, args[0]);
  fprintf(stdout, "%s", *str);
  fflush(stdout);
}

void v8::ReadFile(const FunctionCallbackInfo<Value> &args) {
  Isolate *isolate = args.GetIsolate();
  if (args.Length() == 0 || args[0].IsEmpty() || !args[0]->IsString())
    return;
  String::Utf8Value path(isolate, args[0]);
  FILE *f = fopen(*path, "rb");
  if (!f)
    return;
  fseek(f, 0, SEEK_END);
  long size = ftell(f);
  fseek(f, 0, SEEK_SET);
  if (size < 0) {
    fclose(f);
    return;
  }
  Local<ArrayBuffer> ab = ArrayBuffer::New(isolate, static_cast<size_t>(size));
  std::shared_ptr<BackingStore> store = ab->GetBackingStore();
  size_t bytes_read = fread(store->Data(), 1, size, f);
  fclose(f);
  args.GetReturnValue().Set(Uint8Array::New(ab, 0, bytes_read));
}

void v8::SnapshotCreate(const FunctionCallbackInfo<Value> &args) {
  Isolate *isolate = args.GetIsolate();
  if (args.Length() < 2 || !args[0]->IsString() || !args[1]->IsString()) {
    isolate->ThrowException(Exception::TypeError(
        String::NewFromUtf8Literal(isolate, "createSnapshot requires (scriptSourceOrPath, outputPath)")));
    return;
  }
  String::Utf8Value script(isolate, args[0]);
  String::Utf8Value out_file(isolate, args[1]);
  v8_snapshot_options_t opt;
  memset(&opt, 0, sizeof(opt));
  opt.name = "b8g_snapshot";
  opt.entry_script_name = "entry.js";
  opt.global_obj_name = B8G_RUNTIME_NAME;
  opt.include_builtins = 1;
  opt.optimize_for_startup = 1;
  opt.format = V8_SNAPSHOT_FORMAT_LOSNAP;

  v8_snapshot_blob_t blob;
  memset(&blob, 0, sizeof(blob));
  int rc = 0;
  FILE *f = fopen(*script, "rb");
  if (f) {
    fclose(f);
    opt.entry_script_name = *script;
    rc = v8_snapshot_create_from_file(*script, &opt, &blob);
  } else {
    rc = v8_snapshot_create(*script, strlen(*script), &opt, &blob);
  }

  if (rc != 0) {
    isolate->ThrowException(Exception::Error(
        String::NewFromUtf8Literal(isolate, "Failed to create V8 startup snapshot")));
    return;
  }
  rc = v8_snapshot_save_file(&blob, *out_file);
  size_t sz = blob.size;
  uint64_t hash = blob.hash;
  v8_snapshot_free(&blob);
  if (rc != 0) {
    isolate->ThrowException(Exception::Error(
        String::NewFromUtf8Literal(isolate, "Failed to write snapshot file to disk")));
    return;
  }
  Local<Object> res = Object::New(isolate);
  res->Set(isolate->GetCurrentContext(), String::NewFromUtf8Literal(isolate, "size"), Integer::New(isolate, sz)).Check();
  res->Set(isolate->GetCurrentContext(), String::NewFromUtf8Literal(isolate, "hash"), BigInt::New(isolate, hash)).Check();
  args.GetReturnValue().Set(res);
}

/**
 * v8::RunScript:
 * Compiles and runs a classic (non-module) JavaScript script in the current
 * Context. Uses `v8::ScriptCompiler::Compile` and `script->Run(context)`.
 */
void v8::RunScript(const FunctionCallbackInfo<Value> &args) {
  Isolate *isolate = args.GetIsolate();
  Local<Context> context = isolate->GetCurrentContext();
  TryCatch try_catch(isolate);
  Local<String> source = args[0].As<String>();
  Local<String> path = args[1].As<String>();
  Local<v8::PrimitiveArray> opts = v8::PrimitiveArray::New(isolate, 1);
  opts->Set(isolate, 0, v8::Number::New(isolate, 1));
  ScriptOrigin baseorigin = B8G_SCRIPT_ORIGIN(isolate, path, false, opts);
  ScriptCompiler::Source basescript(source, baseorigin);
  Local<Script> script;
  bool ok = ScriptCompiler::Compile(context, &basescript).ToLocal(&script);
  if (!ok) {
    if (try_catch.HasCaught() && !try_catch.HasTerminated()) {
      try_catch.ReThrow();
    }
    return;
  }
  MaybeLocal<Value> result = script->Run(context);
  if (try_catch.HasCaught() && !try_catch.HasTerminated()) {
    try_catch.ReThrow();
    return;
  }
  args.GetReturnValue().Set(result.ToLocalChecked());
}

/**
 * v8::Os & v8::Arch:
 * Returns compile-time target OS ("linux", "win", "mac") and architecture
 * ("x64", "arm64").
 */
void v8::Os(const FunctionCallbackInfo<Value> &args) {
#ifdef __MACH__
  args.GetReturnValue().Set(String::NewFromOneByte(args.GetIsolate(),
                                                   (uint8_t *)"mac",
                                                   NewStringType::kInternalized)
                                .ToLocalChecked());
#elif defined(_WIN64)
  args.GetReturnValue().Set(String::NewFromOneByte(args.GetIsolate(),
                                                   (uint8_t *)"win",
                                                   NewStringType::kInternalized)
                                .ToLocalChecked());
#else
  args.GetReturnValue().Set(String::NewFromOneByte(args.GetIsolate(),
                                                   (uint8_t *)"linux",
                                                   NewStringType::kInternalized)
                                .ToLocalChecked());
#endif
}

void v8::Arch(const FunctionCallbackInfo<Value> &args) {
#ifdef __MACH__
#ifdef __x86_64__
  args.GetReturnValue().Set(String::NewFromOneByte(args.GetIsolate(),
                                                   (uint8_t *)"x64",
                                                   NewStringType::kInternalized)
                                .ToLocalChecked());
#else
  args.GetReturnValue().Set(String::NewFromOneByte(args.GetIsolate(),
                                                   (uint8_t *)"arm64",
                                                   NewStringType::kInternalized)
                                .ToLocalChecked());
#endif
#elif defined(_WIN64)
  args.GetReturnValue().Set(String::NewFromOneByte(args.GetIsolate(),
                                                   (uint8_t *)"x64",
                                                   NewStringType::kInternalized)
                                .ToLocalChecked());
#else
#ifdef __x86_64__
  args.GetReturnValue().Set(String::NewFromOneByte(args.GetIsolate(),
                                                   (uint8_t *)"x64",
                                                   NewStringType::kInternalized)
                                .ToLocalChecked());
#else
  args.GetReturnValue().Set(String::NewFromOneByte(args.GetIsolate(),
                                                   (uint8_t *)"arm64",
                                                   NewStringType::kInternalized)
                                .ToLocalChecked());
#endif
#endif
}

void v8::Exit(const FunctionCallbackInfo<Value> &args) {
  int32_t status = Local<Integer>::Cast(args[0])->Value();
  exit(status);
}

void v8::GetV8CallbackAddress(const FunctionCallbackInfo<Value> &args) {
  Local<ArrayBuffer> ab = args[0].As<Uint32Array>()->Buffer();
  ((void **)ab->Data())[0] = (void *)&v8_callback;
}

/**
 * EntropySource:
 * Provides cryptographically secure pseudorandom bytes to V8.
 *
 * Why V8 needs entropy:
 * V8 requires random seeds during startup for:
 * 1. Hash seed randomization in hash tables to prevent HashDoS attacks on JS
 * object properties.
 * 2. Math.random() seeding and crypto APIs.
 * 3. ASLR mitigation inside the V8 heap.
 *
 * We use `BCryptGenRandom` on Windows and `/dev/urandom` on POSIX.
 */
bool SystemEntropySource(unsigned char *buffer, size_t length) {
#ifdef _WIN32
  NTSTATUS status =
      BCryptGenRandom(NULL, buffer, length, BCRYPT_USE_SYSTEM_PREFERRED_RNG);
  if (status != 0)
    return false;
  return true;
#else
  if (random_fd == -1)
    random_fd = open("/dev/urandom", O_RDONLY);
  size_t bytes = read(random_fd, buffer, length);
  if (bytes != length)
    return false;
  return true;
#endif
}

/**
 * EnvironSlow:
 * Returns the raw 64-bit memory address of the C process `environ` table (array
 * of "KEY=VALUE" pointers).
 */
void EnvironSlow(const FunctionCallbackInfo<Value> &args) {
  args.GetReturnValue().Set(
      Number::New(args.GetIsolate(), reinterpret_cast<uint64_t>(environ)));
}

#if !defined(COMPONENT_BINDINGS) && !defined(LO_BINDINGS)
/**
 * v8::Setup:
 * Global, one-time process initialization of the V8 JavaScript engine.
 *
 * Steps performed:
 * 1. Linux signal masking: blocks worker threads from catching terminating
 * signals.
 * 2. Instantiates the process-wide `v8::Platform` managing background worker
 * threads for GC & JIT.
 * 3. Parses internal and command-line V8 flags (e.g. `--expose-gc`,
 * `--max-old-space-size`).
 * 4. Configures entropy source and initializes V8 and ICU (Unicode).
 */
void v8::Setup(int *argc, char **argv, const char *v8flags, int v8_threads,
               int v8flags_from_commandline) {
#if !defined _WIN32 && !defined __CYGWIN__
  // Block signals in the main thread before V8 spawns its worker thread pool.
  // Linux signal masks are per-thread and inherited at pthread_create time.
  // Blocking here ensures that background V8 threads do not intercept signals
  // intended for the app.
  sigset_t set;
  sigemptyset(&set);
  sigaddset(&set, SIGUSR1);
  sigaddset(&set, SIGHUP);
  sigaddset(&set, SIGTERM);
  sigprocmask(SIG_BLOCK, &set, nullptr);
#endif
  // Create and initialize the default V8 Platform thread pool
  default_platform = v8::platform::NewDefaultPlatform(
      v8_threads, v8::platform::IdleTaskSupport::kDisabled,
      v8::platform::InProcessStackDumping::kDisabled, nullptr);
  V8::InitializePlatform(default_platform.get());

  // Configure V8 flags
  V8::SetFlagsFromString(v8flags);
  if (v8flags_from_commandline == 1) {
    V8::SetFlagsFromCommandLine(argc, argv, true);
  }

  // Set entropy source and initialize V8 subsystems
  V8::SetEntropySource(SystemEntropySource);
  V8::Initialize();
  V8::InitializeICU();
}

#endif

/**
 * v8::Init:
 * Master registration function for the runtime.
 * Populates the `runtime` ObjectTemplate with all standard methods, Fast API
 * calls, property accessors, and submodules before instances are stamped out in
 * a Context.
 */
void v8::Init(Isolate *isolate, Local<ObjectTemplate> target) {
  Local<ObjectTemplate> version = ObjectTemplate::New(isolate);
  SET_VALUE(isolate, version, B8G_RUNTIME_NAME,
            String::NewFromUtf8Literal(isolate, VERSION));
  SET_VALUE(isolate, version, "v8",
            String::NewFromUtf8(isolate, V8::GetVersion()).ToLocalChecked());
  SET_MODULE(isolate, target, "version", version);
  SET_METHOD(isolate, target, "print", Print);
  // OK
  SET_FAST_METHOD(isolate, target, "hrtime", &pFhrtime, HRTime);
  // SET_METHOD(isolate, target, "hrtime", HRTime);
  SET_METHOD(isolate, target, "nextTick", NextTick);
  SET_METHOD(isolate, target, "runMicroTasks", RunMicroTasks);
  SET_METHOD(isolate, target, "pumpMessageLoop", PumpMessageLoop);
  SET_METHOD(isolate, target, "arch", Arch);
  SET_METHOD(isolate, target, "os", Os);
  SET_METHOD(isolate, target, "exit", Exit);
  SET_FAST_PROP(isolate, target, "errno", &pFerrnoget, GetErrno, &pFerrnoset,
                SetErrno);

  SET_METHOD(isolate, target, "builtins", Builtins);
  SET_METHOD(isolate, target, "builtin", Builtin);
  SET_METHOD(isolate, target, "libraries", Libraries);
  SET_METHOD(isolate, target, "library", Library);
  SET_METHOD(isolate, target, "setModuleCallbacks", SetModuleCallbacks);
  SET_METHOD(isolate, target, "loadModule", LoadModule);
  SET_METHOD(isolate, target, "unloadModule", UnloadModule);
  SET_METHOD(isolate, target, "evaluateModule", EvaluateModule);
  SET_METHOD(isolate, target, "isolate_start_address", GetIsolateStartAddress);

  SET_METHOD(isolate, target, "v8_callback_address", GetV8CallbackAddress);

  SET_METHOD(isolate, target, "latin1Decode", Latin1Decode);
  SET_METHOD(isolate, target, "utf8Decode", Utf8Decode);
  SET_METHOD(isolate, target, "utf8Encode", Utf8Encode);
  SET_METHOD(isolate, target, "latin1Encode", latin1Encode);
  // SET_METHOD(isolate, target, "utf8EncodeInto", Utf8EncodeInto);

  // OK
  SET_FAST_METHOD(isolate, target, "utf8Length", &pFutf8length, Utf8Length);
  SET_FAST_METHOD(isolate, target, "utf8EncodeInto", &pFutf8encodeinto,
                  Utf8EncodeInto);
  // OK
  SET_FAST_METHOD(isolate, target, "utf8EncodeIntoAtOffset",
                  &pFutf8encodeintoatoffset, Utf8EncodeIntoAtOffset);

  SET_METHOD(isolate, target, "wrapMemory", WrapMemory);
  SET_METHOD(isolate, target, "wrapMemoryShared", WrapMemoryShared);
  SET_METHOD(isolate, target, "unwrapMemory", UnWrapMemory);

  // 50% throughput
  SET_METHOD(isolate, target, "getAddress", GetAddress);
  // OK
  SET_FAST_METHOD(isolate, target, "readMemory", &pFreadmemory, ReadMemory);
  // OK
  SET_FAST_METHOD(isolate, target, "readMemoryAtOffset", &pFreadmemoryatoffset,
                  ReadMemoryAtOffset);

  SET_METHOD(isolate, target, "setFlags", SetFlags);
  SET_METHOD(isolate, target, "get_meta", GetMeta);
  SET_METHOD(isolate, target, "heap_usage", HeapUsage);
  SET_METHOD(isolate, target, "shm_usage", SharedMemoryUsage);

  SET_METHOD(isolate, target, "environ", EnvironSlow);

  SET_METHOD(isolate, target, "runScript", RunScript);
  SET_METHOD(isolate, target, "read_file", ReadFile);
  SET_METHOD(isolate, target, "readFile", ReadFile);
  SET_METHOD(isolate, target, "createSnapshot", SnapshotCreate);
  SET_METHOD(isolate, target, "snapshot", SnapshotCreate);
  SET_METHOD(isolate, target, "registerCallback", RegisterCallback);
  SET_METHOD(isolate, target, "bind_fastcall", BindFastcall);
  SET_METHOD(isolate, target, "bind_slowcall", BindSlowcall);
  SET_VALUE(isolate, target, "struct_fastcall_size",
            Integer::New(isolate, sizeof(v8_fastcall_t)));
}

/* ============================================================================
 * Core External Reference Population for Snapshots
 * ============================================================================
 */
static void ensure_core_external_references() {
  if (!g_external_references.empty())
    return;

  // 1. LO-ABI callback adapter
  g_external_references.push_back(
      reinterpret_cast<intptr_t>(v8_api_slow_callback_adapter));

  // 2. Core runtime callbacks
  g_external_references.push_back(reinterpret_cast<intptr_t>(v8::Print));
  g_external_references.push_back(reinterpret_cast<intptr_t>(v8::HRTime));
  g_external_references.push_back(reinterpret_cast<intptr_t>(v8::NextTick));
  g_external_references.push_back(
      reinterpret_cast<intptr_t>(v8::RunMicroTasks));
  g_external_references.push_back(
      reinterpret_cast<intptr_t>(v8::PumpMessageLoop));
  g_external_references.push_back(reinterpret_cast<intptr_t>(v8::Arch));
  g_external_references.push_back(reinterpret_cast<intptr_t>(v8::Os));
  g_external_references.push_back(reinterpret_cast<intptr_t>(v8::Exit));
  g_external_references.push_back(reinterpret_cast<intptr_t>(v8::GetErrno));
  g_external_references.push_back(reinterpret_cast<intptr_t>(v8::SetErrno));
  g_external_references.push_back(reinterpret_cast<intptr_t>(v8::Builtins));
  g_external_references.push_back(reinterpret_cast<intptr_t>(v8::Builtin));
  g_external_references.push_back(reinterpret_cast<intptr_t>(v8::Libraries));
  g_external_references.push_back(reinterpret_cast<intptr_t>(v8::Library));
  g_external_references.push_back(
      reinterpret_cast<intptr_t>(v8::SetModuleCallbacks));
  g_external_references.push_back(reinterpret_cast<intptr_t>(v8::LoadModule));
  g_external_references.push_back(reinterpret_cast<intptr_t>(v8::UnloadModule));
  g_external_references.push_back(
      reinterpret_cast<intptr_t>(v8::EvaluateModule));
  g_external_references.push_back(
      reinterpret_cast<intptr_t>(v8::GetIsolateStartAddress));
  g_external_references.push_back(
      reinterpret_cast<intptr_t>(v8::GetV8CallbackAddress));
  g_external_references.push_back(reinterpret_cast<intptr_t>(v8::Latin1Decode));
  g_external_references.push_back(reinterpret_cast<intptr_t>(v8::Utf8Decode));
  g_external_references.push_back(reinterpret_cast<intptr_t>(v8::Utf8Encode));
  g_external_references.push_back(reinterpret_cast<intptr_t>(v8::latin1Encode));
  g_external_references.push_back(
      reinterpret_cast<intptr_t>(v8::Utf8EncodeInto));
  g_external_references.push_back(
      reinterpret_cast<intptr_t>(v8::Utf8EncodeIntoAtOffset));
  g_external_references.push_back(reinterpret_cast<intptr_t>(v8::WrapMemory));
  g_external_references.push_back(
      reinterpret_cast<intptr_t>(v8::WrapMemoryShared));
  g_external_references.push_back(reinterpret_cast<intptr_t>(v8::UnWrapMemory));
  g_external_references.push_back(reinterpret_cast<intptr_t>(v8::GetAddress));
  g_external_references.push_back(reinterpret_cast<intptr_t>(v8::ReadMemory));
  g_external_references.push_back(
      reinterpret_cast<intptr_t>(v8::ReadMemoryAtOffset));
  g_external_references.push_back(reinterpret_cast<intptr_t>(v8::SetFlags));
  g_external_references.push_back(reinterpret_cast<intptr_t>(v8::GetMeta));
  g_external_references.push_back(reinterpret_cast<intptr_t>(v8::HeapUsage));
  g_external_references.push_back(
      reinterpret_cast<intptr_t>(v8::SharedMemoryUsage));
  g_external_references.push_back(reinterpret_cast<intptr_t>(EnvironSlow));
  g_external_references.push_back(reinterpret_cast<intptr_t>(v8::RunScript));
  g_external_references.push_back(reinterpret_cast<intptr_t>(v8::ReadFile));
  g_external_references.push_back(
      reinterpret_cast<intptr_t>(v8::SnapshotCreate));
  g_external_references.push_back(
      reinterpret_cast<intptr_t>(v8::RegisterCallback));
  g_external_references.push_back(reinterpret_cast<intptr_t>(v8::BindFastcall));
  g_external_references.push_back(reinterpret_cast<intptr_t>(v8::BindSlowcall));
  g_external_references.push_back(
      reinterpret_cast<intptr_t>(v8::FastcallSlowCallback));

  // 3. Fast API Callbacks
  g_external_references.push_back(reinterpret_cast<intptr_t>(&v8::fastHRTime));
  g_external_references.push_back(
      reinterpret_cast<intptr_t>(&v8::fastUtf8Length));
  g_external_references.push_back(
      reinterpret_cast<intptr_t>(&v8::fastUtf8EncodeInto));
  g_external_references.push_back(
      reinterpret_cast<intptr_t>(&v8::fastUtf8EncodeIntoAtOffset));
  g_external_references.push_back(
      reinterpret_cast<intptr_t>(&v8::fastReadMemory));
  g_external_references.push_back(
      reinterpret_cast<intptr_t>(&v8::fastReadMemoryAtOffset));
  g_external_references.push_back(
      reinterpret_cast<intptr_t>(&v8::fastSetErrno));
  g_external_references.push_back(
      reinterpret_cast<intptr_t>(&v8::fastGetErrno));
}

const intptr_t *v8::get_external_references() {
  std::lock_guard<std::mutex> lock(g_external_refs_mutex);
  ensure_core_external_references();
  if (g_external_references_table.empty()) {
    g_external_references_table = g_external_references;
    g_external_references_table.push_back(0); // Null terminator
  }
  return g_external_references_table.data();
}

extern "C" const intptr_t *v8_get_external_references(void) {
  return v8::get_external_references();
}

#if !defined(COMPONENT_BINDINGS) && !defined(LO_BINDINGS)
/* ============================================================================
 * C / FFI API for Embedders & Multi-Threaded Isolates
 * ============================================================================
 * The functions below expose pure C linkage (no C++ name mangling) so external
 * programs, Rust/Go/Zig embedders, or thread pool workers can configure V8,
 * spawn isolated runtimes in parallel OS threads, and trampoline callbacks.
 * ============================================================================
 */

/**
 * v8_setup:
 * Pure-C wrapper to initialize the global V8 platform and command-line flags.
 */
void v8_setup(int *argc, char **argv, const char *v8flags, int v8_threads,
              int v8flags_from_commandline) {
  v8::Setup(argc, argv, v8flags, v8_threads, v8flags_from_commandline);
}
#endif

/**
 * v8_create_isolate:
 * Pure-C entry point to instantiate an Isolate and run the main JavaScript
 * script.
 */
int v8_create_isolate(int argc, char **argv, const char *main,
                      unsigned int main_len, const char *js,
                      unsigned int js_len, char *buf, int buflen, int fd,
                      uint64_t start, const char *globalobj,
                      const char *scriptname, int cleanup, int onexit,
                      void *startup_data) {
  return v8::CreateIsolate(argc, argv, main, main_len, js, js_len, buf, buflen,
                           fd, start, globalobj, scriptname, cleanup, onexit,
                           startup_data);
}

/**
 * v8_context_size:
 * Returns `sizeof(struct isolate_context)` so callers who allocate memory
 * outside C (e.g. via JS or FFI) know the exact byte size required.
 */
int v8_context_size() { return sizeof(struct isolate_context); }

/**
 * v8_create_isolate_context:
 * Initializes an `isolate_context` structure to prepare for running an Isolate
 * in a new thread. Deep copies `argv`, `main`, and `js` buffers so the worker
 * thread owns independent memory that won't be corrupted or freed by the
 * spawning thread.
 */
void v8_create_isolate_context(int argc, char **argv, const char *main,
                               unsigned int main_len, const char *js,
                               unsigned int js_len, char *buf, int buflen,
                               int fd, uint64_t start, const char *globalobj,
                               const char *scriptname, int cleanup, int onexit,
                               void *startup_data,
                               struct isolate_context *ctx) {
  ctx->argc = argc;
  ctx->argv = (char **)calloc(argc + 1, sizeof(char *));
  if (argv != NULL) {
    for (int i = 0; i < argc; i++) {
      if (argv[i] != NULL) {
        size_t len = strnlen(argv[i], 4096);
        ctx->argv[i] = (char *)calloc(1, len + 1);
        memcpy(ctx->argv[i], argv[i], len);
        ctx->argv[i][len] = '\0';
      } else {
        ctx->argv[i] = NULL;
      }
    }
  }
  ctx->argv[argc] = NULL;

  ctx->main = (char *)calloc(1, main_len + 1);
  if (main != NULL && main_len > 0) {
    memcpy(ctx->main, main, main_len);
    ctx->main[main_len] = '\0';
  }
  ctx->main_len = main_len;

  ctx->js = (char *)calloc(1, js_len + 1);
  if (js != NULL && js_len > 0) {
    memcpy(ctx->js, js, js_len);
    ctx->js[js_len] = '\0';
  }
  ctx->js_len = js_len;

  ctx->buf = buf;
  ctx->buflen = buflen;
  ctx->fd = fd;
  ctx->start = start;

  if (globalobj != NULL) {
    size_t glen = strnlen(globalobj, 4096);
    ctx->globalobj = (char *)calloc(1, glen + 1);
    memcpy(ctx->globalobj, globalobj, glen);
    ctx->globalobj[glen] = '\0';
  } else {
    ctx->globalobj = NULL;
  }

  if (scriptname != NULL) {
    size_t slen = strnlen(scriptname, 4096);
    ctx->scriptname = (char *)calloc(1, slen + 1);
    memcpy(ctx->scriptname, scriptname, slen);
    ctx->scriptname[slen] = '\0';
  } else {
    ctx->scriptname = NULL;
  }

  ctx->cleanup = cleanup;
  ctx->onexit = onexit;
  ctx->startup_data = startup_data;
}

/**
 * v8_start_isolate:
 * Thread entry function for worker threads (compatible with `pthread_create` /
 * `CreateThread`). Unpacks the `isolate_context*` and starts the Isolate.
 */
void v8_start_isolate(void *ptr) {
  struct isolate_context *ctx = (struct isolate_context *)ptr;
  ctx->rc = v8_create_isolate(
      ctx->argc, ctx->argv, ctx->main, ctx->main_len, ctx->js, ctx->js_len,
      ctx->buf, ctx->buflen, ctx->fd, ctx->start, ctx->globalobj,
      ctx->scriptname, ctx->cleanup, ctx->onexit, ctx->startup_data);
}

/**
 * v8_destroy_isolate_context:
 * Frees all heap memory allocated by `v8_create_isolate_context` (argv, script
 * source buffers, strings).
 */
void v8_destroy_isolate_context(struct isolate_context *ctx) {
  if (!ctx)
    return;
  if (ctx->main) {
    free(ctx->main);
    ctx->main = NULL;
  }
  if (ctx->js) {
    free(ctx->js);
    ctx->js = NULL;
  }
  if (ctx->argv) {
    for (int i = 0; i < ctx->argc; i++) {
      if (ctx->argv[i])
        free(ctx->argv[i]);
    }
    free(ctx->argv);
    ctx->argv = NULL;
  }
  if (ctx->globalobj) {
    free(ctx->globalobj);
    ctx->globalobj = NULL;
  }
  if (ctx->scriptname) {
    free(ctx->scriptname);
    ctx->scriptname = NULL;
  }
}

/**
 * v8_callback:
 * Synchronous trampoline used to invoke JavaScript callback functions from
 * native C/FFI code. Ensures an active `HandleScope` exists before calling
 * `info->js_fn`.
 */
void v8_callback(exec_info *info) {
  Isolate *isolate = info->isolate;
  if (isolate == Isolate::GetCurrent()) {
    HandleScope scope(isolate);
#if B8G_V8_CALL_HAS_ISOLATE_OVERLOAD
    info->js_fn.Get(isolate)
        ->Call(isolate, isolate->GetCurrentContext(), v8::Null(isolate), 0, 0)
        .ToLocalChecked();
#else
    info->js_fn.Get(isolate)
        ->Call(isolate->GetCurrentContext(), v8::Null(isolate), 0, nullptr)
        .ToLocalChecked();
#endif
  }
}

/**
 * v8_async_callback:
 * Asynchronous trampoline callback for cross-thread notifications.
 *
 * Why this is needed:
 * V8 Isolates are NOT thread-safe; a thread cannot directly call into another
 * thread's Isolate. Instead, this function enqueues callback invocation
 * payloads into a thread-safe ring buffer (`callback_state`). The target
 * thread's event loop dequeues and runs the callbacks inside its own thread
 * context.
 */
void v8_async_callback(exec_info *info, callback_state *state) {
  uint64_t *slot = (uint64_t *)info;
  int size = sizeof(struct exec_info) + (8 * slot[3]);
  int cur = state->current.load(std::memory_order_relaxed);
  int next = (cur + 1) % state->max_contexts;
  struct exec_info *ctx = (struct exec_info *)calloc(1, size);
  memcpy((void *)ctx, (void *)info, size);
  state->contexts[cur] = ctx;
  state->current.store(next, std::memory_order_release);
}

/**
 * v8_shutdown:
 * Shuts down the runtime and disposes of V8.
 * Cleans up the process-wide platform, closes random file descriptors, and
 * clears module registries.
 */
void v8_shutdown(int cleanup) {
  // if we have the cleanup flag set, clean up memory left behind when isolate
  // exits. this flag should be set if you want to spawn multiple isolates
  // in the same process without memory leaks.
  if (cleanup) {
    V8::Dispose();
    default_platform.reset();
  }
#ifndef _WIN32
  close(random_fd);
#endif
  builtins.clear();
  modules.clear();
}

/**
 * v8_main_run:
 * High-level component runtime entrypoint for V8.
 *
 * Encapsulates:
 * 1. CLI flag inspection for version and V8 snapshots.
 * 2. Standalone snapshot creation pipeline (if --create-snapshot is specified).
 * 3. Process unbuffered I/O and monotonic high-resolution start time recording.
 * 4. Process-wide V8 engine Setup (platform thread pool, CLI flags, ICU).
 * 5. Built-in module registration hook invocation.
 * 6. V8 Startup snapshot hydration (from file or embedded payload).
 * 7. Isolate creation, ES module compilation, execution, and graceful teardown.
 */
int v8_main_run(int argc, char **argv, const v8_main_options_t *options) {
  const char *create_snapshot_path = nullptr;
  const char *load_snapshot_path = options ? options->snapshot_path : nullptr;
  const char *entry_script_path =
      options ? options->entry_script_path : nullptr;

  for (int i = 1; i < argc; ++i) {
    if (strncmp(argv[i], "--create-snapshot=", 18) == 0) {
      create_snapshot_path = argv[i] + 18;
    } else if (strcmp(argv[i], "--create-snapshot") == 0) {
      create_snapshot_path = "lo.snap";
    } else if (strncmp(argv[i], "--snapshot-create=", 18) == 0) {
      create_snapshot_path = argv[i] + 18;
    } else if (strncmp(argv[i], "--snapshot=", 11) == 0) {
      load_snapshot_path = argv[i] + 11;
    } else if (strncmp(argv[i], "--load-snapshot=", 16) == 0) {
      load_snapshot_path = argv[i] + 16;
    } else if (strncmp(argv[i], "--entry=", 8) == 0) {
      entry_script_path = argv[i] + 8;
    }
  }

  const char *main_src =
      (options && options->main_src) ? options->main_src : "";
  unsigned int main_len =
      options ? options->main_len : static_cast<unsigned int>(strlen(main_src));
  const char *index_src = options ? options->index_src : nullptr;
  unsigned int index_len = options ? options->index_len : 0;

  uint64_t starttime = v8::hrtime();

  setvbuf(stdout, nullptr, _IONBF, 0);
  setvbuf(stderr, nullptr, _IONBF, 0);

  const char *v8_flags =
      (options && options->v8flags)
          ? options->v8flags
          : "--stack-trace-limit=10 --use-strict --turbo-fast-api-calls "
            "--no-freeze-flags-after-init";
  int threads = options ? options->v8_threads : 2;
  int cli_flags = options ? options->v8flags_from_commandline : 1;

  v8::Setup(&argc, argv, v8_flags, threads, cli_flags);

  if (options && options->register_builtins_fn) {
    options->register_builtins_fn();
  }

  if (create_snapshot_path) {
    fprintf(stdout,
            "[Snapshot] Initializing V8 snapshot creation pipeline...\n");
    v8_snapshot_options_t opt;
    std::memset(&opt, 0, sizeof(opt));
    opt.name = create_snapshot_path;
    opt.entry_script_name = entry_script_path ? entry_script_path : "main.js";
    opt.global_obj_name = "lo";
    opt.include_builtins = 1;
    opt.optimize_for_startup = 1;

    v8_snapshot_blob_t blob;
    int rc = 0;
    if (entry_script_path) {
      rc = v8_snapshot_create_from_file(entry_script_path, &opt, &blob);
    } else {
      rc = v8_snapshot_create(main_src, main_len, &opt, &blob);
    }

    if (rc != 0) {
      fprintf(stderr,
              "[Snapshot] Error: Failed to create snapshot (code: %d)\n", rc);
      return 1;
    }

    rc = v8_snapshot_save_file(&blob, create_snapshot_path);
    if (rc != 0) {
      fprintf(
          stderr,
          "[Snapshot] Error: Failed to write snapshot file '%s' (code: %d)\n",
          create_snapshot_path, rc);
      v8_snapshot_free(&blob);
      return 1;
    }

    fprintf(stdout,
            "[Snapshot] Successfully saved snapshot '%s' (%zu bytes, checksum: "
            "0x%llx)\n",
            create_snapshot_path, blob.size,
            static_cast<unsigned long long>(blob.hash));
    v8_snapshot_free(&blob);
    return 0;
  }

  v8::StartupData custom_startup_data = {nullptr, 0};
  v8_snapshot_blob_t loaded_blob;
  std::memset(&loaded_blob, 0, sizeof(loaded_blob));

  if (load_snapshot_path) {
    int rc = v8_snapshot_load_file(load_snapshot_path, &loaded_blob);
    if (rc == 0 && loaded_blob.data && loaded_blob.size > 0) {
      custom_startup_data.data = loaded_blob.data;
      custom_startup_data.raw_size = static_cast<int>(loaded_blob.size);
    } else {
      fprintf(stderr,
              "[Snapshot] Warning: Failed to load snapshot '%s' (code: %d), "
              "falling back to source\n",
              load_snapshot_path, rc);
    }
  }
#if defined(B8G_EMBED_SNAPSHOT) || defined(LO_EMBED_SNAPSHOT)
  else if (_binary_snapshot_bin_end > _binary_snapshot_bin_start) {
    custom_startup_data.data = _binary_snapshot_bin_start;
    custom_startup_data.raw_size =
        static_cast<int>(_binary_snapshot_bin_end - _binary_snapshot_bin_start);
  }
#endif

  void *startup_data_ptr =
      custom_startup_data.data ? &custom_startup_data : nullptr;

  int cleanup = options ? options->cleanup_isolate : 0;
  int on_exit = options ? options->on_exit : 0;

  int status = v8::CreateIsolate(
      argc, argv, main_src, main_len, index_src, index_len, 0, 0, 0, starttime,
      B8G_RUNTIME_NAME, "main.js", cleanup, on_exit, startup_data_ptr);

  if (loaded_blob.data) {
    v8_snapshot_free(&loaded_blob);
  }

  v8_shutdown(cleanup);
  return status;
}

int v8_main(int argc, char **argv) { return v8_main_run(argc, argv, nullptr); }

int v8::RunMain(int argc, char **argv, const v8_main_options_t *options) {
  return v8_main_run(argc, argv, options);
}
