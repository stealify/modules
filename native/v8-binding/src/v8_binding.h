/* ============================================================================
 * v8_binding.h - Core Engine Bridge Header for B8G / AwesomeOS V8 Runtime
 * ============================================================================
 *
 * Location: packages/@awesome-os/b8g/lib/v8/v8_binding.h
 *
 * Provides C++ and pure-C declarations for:
 * 1. Process-wide V8 initialization, platform threading, and entropy setup.
 * 2. V8 Isolate and Context creation, script compilation, and ES module
 * lifecycle.
 * 3. Fast API Call declarations (CPU register passing without boxing overhead).
 * 4. LO-ABI / Component ABI bridge structures connecting native C modules.
 * 5. Embedder FFI entry points (v8_create_isolate, v8_setup, callbacks,
 * shutdown).
 * ============================================================================
 */

#ifndef B8G_V8_BINDING_H
#define B8G_V8_BINDING_H

#pragma once

#include <atomic>
#include <stdbool.h>
#include <fcntl.h>
#include <map>
#include <memory>
#include <stddef.h>
#include <stdint.h>
#include <string>
#include <unordered_map>
#include <vector>

#if defined(__has_include)
#if __has_include("include/v8.h")
#include "include/libplatform/libplatform.h"
#include "include/v8-array-buffer.h"
#include "include/v8-fast-api-calls.h"
#include "include/v8.h"
#else
#include <libplatform/libplatform.h>
#include <v8-array-buffer.h>
#include <v8-fast-api-calls.h>
#include <v8.h>
#endif
#else
#include <libplatform/libplatform.h>
#include <v8-array-buffer.h>
#include <v8-fast-api-calls.h>
#include <v8.h>
#endif

#include "v8_diagnostics.h"

#if defined(_WIN32) || defined(__CYGWIN__)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <bcrypt.h>
#ifndef NTSTATUS
typedef LONG NTSTATUS;
#endif
#ifndef BCRYPT_USE_SYSTEM_PREFERRED_RNG
#define BCRYPT_USE_SYSTEM_PREFERRED_RNG 0x00000002
#endif
#ifndef DLL_PUBLIC
#define DLL_PUBLIC __declspec(dllexport)
#endif
#ifndef B8G_EXPORT
#define B8G_EXPORT __declspec(dllexport)
#endif
#else
#ifndef DLL_PUBLIC
#define DLL_PUBLIC __attribute__((visibility("default")))
#endif
#ifndef B8G_EXPORT
#define B8G_EXPORT __attribute__((visibility("default")))
#endif
#endif

/* ============================================================================
 * V8 Version Compatibility Cutoffs & Capability Flags
 * ============================================================================
 */
#if V8_MAJOR_VERSION >= 13
#define B8G_V8_STRING_WRITE_V2 1
#else
#define B8G_V8_STRING_WRITE_V2 0
#endif
#define LO_V8_STRING_WRITE_V2 B8G_V8_STRING_WRITE_V2

#ifndef B8G_RUNTIME_NAME
#define B8G_RUNTIME_NAME "b8g"
#endif

#ifndef VERSION
#define VERSION "0.0.23-pre"
#endif

#if V8_MAJOR_VERSION >= 13
#define B8G_V8_CALL_HAS_ISOLATE_OVERLOAD 1
#else
#define B8G_V8_CALL_HAS_ISOLATE_OVERLOAD 0
#endif
#define LO_V8_CALL_HAS_ISOLATE_OVERLOAD B8G_V8_CALL_HAS_ISOLATE_OVERLOAD

#if V8_MAJOR_VERSION > 14 || (V8_MAJOR_VERSION == 14 && V8_MINOR_VERSION >= 6)
#define B8G_V8_INTERNAL_FIELD_TAG 1
#else
#define B8G_V8_INTERNAL_FIELD_TAG 0
#endif
#define LO_V8_INTERNAL_FIELD_TAG B8G_V8_INTERNAL_FIELD_TAG

#if V8_MAJOR_VERSION > 14 || (V8_MAJOR_VERSION == 14 && V8_MINOR_VERSION >= 6)
#define B8G_V8_FIXEDARRAY_GET_NO_CONTEXT 1
#else
#define B8G_V8_FIXEDARRAY_GET_NO_CONTEXT 0
#endif
#define LO_V8_FIXEDARRAY_GET_NO_CONTEXT B8G_V8_FIXEDARRAY_GET_NO_CONTEXT

#if V8_MAJOR_VERSION >= 15 ||                                                  \
    (V8_MAJOR_VERSION == 15 && V8_MINOR_VERSION >= 1) ||                       \
    (V8_MAJOR_VERSION == 14 && V8_MINOR_VERSION >= 6)
#define B8G_V8_PROMISE_REJECT_EVENT_RENAMED 1
#else
#define B8G_V8_PROMISE_REJECT_EVENT_RENAMED 0
#endif
#define LO_V8_PROMISE_REJECT_EVENT_RENAMED B8G_V8_PROMISE_REJECT_EVENT_RENAMED

#ifndef V8_PATCH_FAST_CALL_HAS_RECEIVER
#if defined(COMPONENT_BINDINGS) || defined(LO_BINDINGS) ||                     \
    defined(NODE_MODULE) || defined(NODE_GYP_MODULE_NAME)
#define V8_PATCH_FAST_CALL_HAS_RECEIVER 0
#else
#define V8_PATCH_FAST_CALL_HAS_RECEIVER 1
#endif
#endif

#ifndef B8G_V8_EXTERNAL_TAG
#if defined(COMPONENT_BINDINGS) || defined(LO_BINDINGS) ||                     \
    defined(NODE_MODULE) || defined(NODE_GYP_MODULE_NAME) ||                   \
    V8_MAJOR_VERSION < 14
#define B8G_V8_EXTERNAL_TAG 0
#else
#define B8G_V8_EXTERNAL_TAG 1
#endif
#endif
#define LO_V8_EXTERNAL_TAG B8G_V8_EXTERNAL_TAG

#if V8_MAJOR_VERSION < 12
#define B8G_SCRIPT_ORIGIN(isolate, name, is_module, opts)                       \
  v8::ScriptOrigin(isolate, name, 0, 0, false, -1, v8::Local<v8::Value>(),     \
                   false, false, is_module, opts)
#else
#define B8G_SCRIPT_ORIGIN(isolate, name, is_module, opts)                       \
  v8::ScriptOrigin(name, 0, 0, false, -1, v8::Local<v8::Value>(), false,       \
                   false, is_module, opts)
#endif
#define LO_SCRIPT_ORIGIN B8G_SCRIPT_ORIGIN

/* ============================================================================
 * Concrete Definitions for V8 Engine Structures
 * ============================================================================
 */
#ifndef V8_ENV_DEFINED
#define V8_ENV_DEFINED

namespace v8 {

struct env {
  v8::Isolate *isolate;
  v8::Local<v8::Context> context;
};

struct module {
  v8::Isolate *isolate;
  v8::Local<v8::ObjectTemplate> target_template;
  v8::Local<v8::Object> target_object;
  bool is_template;
};

struct args {
  const v8::FunctionCallbackInfo<v8::Value> *info;
};

} // namespace v8

typedef struct v8::env v8_env_t;
typedef struct v8::env v8_env;

using v8_module_t = struct v8::module;
using v8_module = struct v8::module;

typedef struct v8::args v8_args_t;
typedef struct v8::args v8_args;

typedef void (*v8_callback_fn)(v8_args_t *args);

#if __has_include("b8g-abi/b8g_abi.h")
#include "b8g-abi/b8g_abi.h"
#elif __has_include("b8g_abi.h")
#include "b8g_abi.h"
#elif __has_include("binding.h")
#include "binding.h"
#endif

#define LO_TYPE_VOID COMPONENT_TYPE_VOID
#define LO_TYPE_BOOL COMPONENT_TYPE_BOOL
#define LO_TYPE_I8 COMPONENT_TYPE_I8
#define LO_TYPE_U8 COMPONENT_TYPE_U8
#define LO_TYPE_I16 COMPONENT_TYPE_I16
#define LO_TYPE_U16 COMPONENT_TYPE_U16
#define LO_TYPE_I32 COMPONENT_TYPE_I32
#define LO_TYPE_U32 COMPONENT_TYPE_U32
#define LO_TYPE_I64 COMPONENT_TYPE_I64
#define LO_TYPE_U64 COMPONENT_TYPE_U64
#define LO_TYPE_F32 COMPONENT_TYPE_F32
#define LO_TYPE_F64 COMPONENT_TYPE_F64
#define LO_TYPE_POINTER COMPONENT_TYPE_POINTER
#define LO_TYPE_BUFFER COMPONENT_TYPE_BUFFER
#define LO_TYPE_STRING COMPONENT_TYPE_STRING
#define LO_TYPE_U32ARRAY COMPONENT_TYPE_U32ARRAY

namespace v8 { enum FastTypes : int; }
using v8::FastTypes;

#ifndef V8_TYPE_DEFINED
#define V8_TYPE_DEFINED
typedef component_type_t v8_type_t;
#endif

/* Fast API Call & Buffer Definitions for V8 Component Dispatch */
typedef struct v8_fastcall {
  void *wrapper;
  uint8_t result;
  uint8_t nparam;
  uint8_t param[30];
  uint64_t args[32];
  void *fn;
  uint8_t has_receiver;
  uint8_t empty[7];
} v8_fastcall_t;

typedef void (*v8_fast_call_fn)(void *);

#ifdef __cplusplus
extern "C" {
#endif

B8G_EXPORT void v8_fastcall(v8_fastcall_t *state);

#ifdef __cplusplus
}
#endif

typedef struct v8_fast_call_def {
  const char *name;
  void *fast_fn;
  v8_callback_fn slow_fn;
  int return_type;
  uint8_t param_count;
  const int *param_types;
  bool has_receiver;
} v8_fast_call_def_t;

typedef struct v8_buffer_info {
  void *data;
  size_t length;
} v8_buffer_info_t;

#define V8_API_VERSION 1
#ifndef COMPONENT_API_VERSION
#define COMPONENT_API_VERSION 2
#endif
#ifndef LO_API_VERSION
#define LO_API_VERSION V8_API_VERSION
#endif

typedef struct v8_api {
  uint32_t version;

  /* --- Module & Template Creation --- */
  v8_module_t *(*create_module)(v8_env_t *env, const char *name);
  void (*set_submodule)(v8_module_t *target, const char *name,
                        v8_module_t *submod);

  /* --- Method Registration --- */
  void (*set_method)(v8_module_t *mod, const char *name, v8_callback_fn fn);
  void (*set_fast_method)(v8_module_t *mod, const v8_fast_call_def_t *def);

  /* --- Property Registration --- */
  void *set_prop;
  void *set_fast_prop;

  /* --- Constants Registration --- */
  void (*set_constant_i32)(v8_module_t *mod, const char *name, int32_t val);
  void (*set_constant_u32)(v8_module_t *mod, const char *name, uint32_t val);
  void (*set_constant_i64)(v8_module_t *mod, const char *name, int64_t val);
  void (*set_constant_u64)(v8_module_t *mod, const char *name, uint64_t val);
  void (*set_constant_f64)(v8_module_t *mod, const char *name, double val);
  void (*set_constant_string)(v8_module_t *mod, const char *name,
                              const char *val);

  /* --- Slow Callback Arguments Inspection --- */
  int (*args_length)(v8_args_t *args);
  bool (*arg_bool)(v8_args_t *args, int index);
  int32_t (*arg_i32)(v8_args_t *args, int index);
  uint32_t (*arg_u32)(v8_args_t *args, int index);
  int64_t (*arg_i64)(v8_args_t *args, int index);
  uint64_t (*arg_u64)(v8_args_t *args, int index);
  double (*arg_f64)(v8_args_t *args, int index);
  void *(*arg_pointer)(v8_args_t *args, int index);
  const char *(*arg_string)(v8_args_t *args, int index, size_t *out_len);
  uint8_t *(*arg_buffer)(v8_args_t *args, int index, size_t *out_len);

  /* --- Slow Callback Return Values --- */
  void (*return_void)(v8_args_t *args);
  void (*return_bool)(v8_args_t *args, bool val);
  void (*return_i32)(v8_args_t *args, int32_t val);
  void (*return_u32)(v8_args_t *args, uint32_t val);
  void (*return_i64)(v8_args_t *args, int64_t val);
  void (*return_u64)(v8_args_t *args, uint64_t val);
  void (*return_f64)(v8_args_t *args, double val);
  void (*return_pointer)(v8_args_t *args, void *ptr);
  void (*return_string)(v8_args_t *args, const char *str, size_t len);
  void (*return_buffer)(v8_args_t *args, void *ptr, size_t len);

  /* --- Memory & Buffer Helpers --- */
  void *create_buffer;
  bool (*get_buffer_info)(v8_args_t *args, int index,
                          v8_buffer_info_t *out_info);
  void (*throw_error)(v8_args_t *args, const char *message);

  /* --- Asynchronous Work Interface --- */
  void *create_async_work;
  void *queue_async_work;
  void *cancel_async_work;
  void *delete_async_work;

  /* --- External References for V8 Snapshot Support --- */
  void (*register_external_reference)(intptr_t ref);
} v8_api_t;

typedef int (*v8_module_init_fn)(v8_env_t *env, v8_module_t *exports,
                                 const v8_api_t *api);

#define V8_MODULE_MAGIC 0x4C4F4142 /* 'LOAB' */
#ifndef COMPONENT_MODULE_MAGIC
#define COMPONENT_MODULE_MAGIC V8_MODULE_MAGIC
#endif
#ifndef LO_MODULE_MAGIC
#define LO_MODULE_MAGIC V8_MODULE_MAGIC
#endif

typedef struct v8_module_descriptor {
  uint32_t magic;
  uint32_t version;
  v8_module_init_fn init_fn;
} v8_module_descriptor_t;

#endif

struct v8_main_options_s;
typedef struct v8_main_options_s v8_main_options_t;

namespace v8 {
DLL_PUBLIC void Setup(int *argc, char **argv, const char *v8flags,
                      int v8_threads, int v8flags_from_commandline);

DLL_PUBLIC int CreateIsolate(int argc, char **argv, const char *main,
                             unsigned int main_len, const char *js,
                             unsigned int js_len, char *buf, int buflen, int fd,
                             uint64_t start, const char *globalobj,
                             const char *scriptname, int cleanup, int onexit,
                             void *startup_data);

DLL_PUBLIC int CreateIsolate(int argc, char **argv, const char *main,
                             unsigned int main_len, uint64_t start,
                             const char *globalobj, int cleanup, int onexit,
                             void *startup_data);

DLL_PUBLIC int create_isolate(int argc, char **argv, const char *main,
                              unsigned int main_len, const char *js,
                              unsigned int js_len, char *buf, int buflen,
                              int fd, uint64_t start, const char *globalobj,
                              const char *scriptname, int cleanup, int onexit,
                              void *startup_data);

DLL_PUBLIC int create_isolate(int argc, char **argv, const char *main,
                              unsigned int main_len, uint64_t start,
                              const char *globalobj, int cleanup, int onexit,
                              void *startup_data);

DLL_PUBLIC int RunMain(int argc, char **argv,
                       const v8_main_options_t *options = nullptr);

/* Fast API typed array & string representations */
struct FastApiTypedArray {
  uintptr_t length_;
  void *data;
};

struct FastApiArrayBuffer {
  void *data;
  size_t byte_length;
};

struct builtin {
  unsigned int size;
  const char *source;
  v8::Isolate *cached_isolate = nullptr;
  v8::Global<v8::String> cached_str;
  v8::Global<v8::SharedArrayBuffer> cached_ab;
};

enum HostDefinedOptions : int {
  kType = 8,
  kID = 9,
  kLength = 10,
};

typedef void *(*register_plugin)();
using InitializerCallback = void (*)(v8::Isolate *isolate,
                                     v8::Local<v8::ObjectTemplate> exports);

enum FastTypes : int {
  i8 = 1,
  i16 = 2,
  i32 = 3,
  u8 = 4,
  u16 = 5,
  u32 = 6,
  empty = 7,
  f32 = 8,
  f64 = 9,
  u64 = 10,
  i64 = 11,
  iSize = 12,
  uSize = 13,
  pointer = 14,
  buffer = 15,
  function = 16,
  u32array = 17,
  boolean = 18,
  string = 19
};

/* V8 Engine Callbacks */
size_t nearHeapLimitCallback(void *data, size_t current_heap_limit,
                             size_t initial_heap_limit);

v8::MaybeLocal<v8::Module>
OnModuleInstantiate(v8::Local<v8::Context> context,
                    v8::Local<v8::String> specifier,
                    v8::Local<v8::FixedArray> import_assertions,
                    v8::Local<v8::Module> referrer);

/* ObjectTemplate Property & Method Registration Helpers */
DLL_PUBLIC void SET_PROP(v8::Isolate *isolate,
                         v8::Local<v8::ObjectTemplate> recv, const char *name,
                         v8::FunctionCallback getter,
                         v8::FunctionCallback setter);
DLL_PUBLIC void SET_METHOD(v8::Isolate *isolate,
                           v8::Local<v8::ObjectTemplate> recv, const char *name,
                           v8::FunctionCallback callback);
DLL_PUBLIC void SET_MODULE(v8::Isolate *isolate,
                           v8::Local<v8::ObjectTemplate> recv, const char *name,
                           v8::Local<v8::ObjectTemplate> module);
DLL_PUBLIC void SET_VALUE(v8::Isolate *isolate,
                          v8::Local<v8::ObjectTemplate> recv, const char *name,
                          v8::Local<v8::Value> value);
DLL_PUBLIC void SET_FAST_METHOD(v8::Isolate *isolate,
                                v8::Local<v8::ObjectTemplate> exports,
                                const char *name, v8::CFunction *fastCFunc,
                                v8::FunctionCallback slowFunc);
DLL_PUBLIC void SET_FAST_PROP(v8::Isolate *isolate,
                              v8::Local<v8::ObjectTemplate> exports,
                              const char *name, v8::CFunction *fastGetter,
                              v8::FunctionCallback slowGetter,
                              v8::CFunction *fastSetter,
                              v8::FunctionCallback slowSetter);

/* Transparent Fast API Call Wrapper */
class FastCallInfo : public v8::CFunctionInfo {
public:
  enum class HasReceiver : uint8_t {
    kYes = 0,
    kNo = 1,
  };

  FastCallInfo(const v8::CTypeInfo &return_info, unsigned int arg_count,
               const v8::CTypeInfo *arg_info,
               v8::CFunctionInfo::Int64Representation repr =
                   v8::CFunctionInfo::Int64Representation::kNumber,
               HasReceiver has_receiver = HasReceiver::kYes)
#if V8_PATCH_FAST_CALL_HAS_RECEIVER
      : v8::CFunctionInfo(return_info, arg_count, arg_info, repr,
                          has_receiver == HasReceiver::kYes
                              ? v8::CFunctionInfo::HasReceiver::kYes
                              : v8::CFunctionInfo::HasReceiver::kNo){}
#else
      : v8::CFunctionInfo(return_info, arg_count, arg_info, repr) {
    (void)has_receiver;
  }
#endif
};

/* Core Engine Functions */
DLL_PUBLIC uint64_t hrtime();
DLL_PUBLIC void builtins_add(const char *name, const char *source,
                             unsigned int size);
DLL_PUBLIC void modules_add(const char *name, register_plugin plugin_handler);
DLL_PUBLIC void register_external_reference(intptr_t ref);
DLL_PUBLIC const intptr_t *get_external_references();

void PrintStackTrace(v8::Isolate *isolate, const v8::TryCatch &try_catch);
void PromiseRejectHandler(v8::PromiseRejectMessage message);
void FreeMemory(void *buf, size_t length, void *data);

/* Builtin JavaScript Callback Methods */
void Print(const v8::FunctionCallbackInfo<v8::Value> &args);
void Builtin(const v8::FunctionCallbackInfo<v8::Value> &args);
void Builtins(const v8::FunctionCallbackInfo<v8::Value> &args);
void Library(const v8::FunctionCallbackInfo<v8::Value> &args);
void Libraries(const v8::FunctionCallbackInfo<v8::Value> &args);
void LoadModule(const v8::FunctionCallbackInfo<v8::Value> &args);
void UnloadModule(const v8::FunctionCallbackInfo<v8::Value> &args);
void EvaluateModule(const v8::FunctionCallbackInfo<v8::Value> &args);
void SetModuleCallbacks(const v8::FunctionCallbackInfo<v8::Value> &args);
void NextTick(const v8::FunctionCallbackInfo<v8::Value> &args);
void RegisterCallback(const v8::FunctionCallbackInfo<v8::Value> &args);
void RunMicroTasks(const v8::FunctionCallbackInfo<v8::Value> &args);
void PumpMessageLoop(const v8::FunctionCallbackInfo<v8::Value> &args);
void Latin1Decode(const v8::FunctionCallbackInfo<v8::Value> &args);
void Utf8Decode(const v8::FunctionCallbackInfo<v8::Value> &args);
void Utf8Encode(const v8::FunctionCallbackInfo<v8::Value> &args);
void latin1Encode(const v8::FunctionCallbackInfo<v8::Value> &args);
void RunScript(const v8::FunctionCallbackInfo<v8::Value> &args);
void ReadFile(const v8::FunctionCallbackInfo<v8::Value> &args);
void SnapshotCreate(const v8::FunctionCallbackInfo<v8::Value> &args);
void SetFlags(const v8::FunctionCallbackInfo<v8::Value> &args);
void Arch(const v8::FunctionCallbackInfo<v8::Value> &args);
void Os(const v8::FunctionCallbackInfo<v8::Value> &args);
void Exit(const v8::FunctionCallbackInfo<v8::Value> &args);
void WrapMemory(const v8::FunctionCallbackInfo<v8::Value> &args);
void WrapMemoryShared(const v8::FunctionCallbackInfo<v8::Value> &args);
void UnWrapMemory(const v8::FunctionCallbackInfo<v8::Value> &args);
void BindFastcall(const v8::FunctionCallbackInfo<v8::Value> &args);
void BindSlowcall(const v8::FunctionCallbackInfo<v8::Value> &args);
void FastcallSlowCallback(const v8::FunctionCallbackInfo<v8::Value> &args);

void GetMeta(const v8::FunctionCallbackInfo<v8::Value> &args);
void HeapUsage(const v8::FunctionCallbackInfo<v8::Value> &args);
void SharedMemoryUsage(const v8::FunctionCallbackInfo<v8::Value> &args);
void GetIsolateStartAddress(const v8::FunctionCallbackInfo<v8::Value> &args);

/* Fast API Methods */
void GetAddress(const v8::FunctionCallbackInfo<v8::Value> &args);
void fastGetAddress(void *p, uint64_t *p_buf, uint64_t *p_ret);

void Utf8EncodeInto(const v8::FunctionCallbackInfo<v8::Value> &args);
int32_t fastUtf8EncodeInto(void *p, struct FastOneByteString *const p_str,
                           void *p_buf);

void Utf8EncodeIntoAtOffset(const v8::FunctionCallbackInfo<v8::Value> &args);
int32_t fastUtf8EncodeIntoAtOffset(void *p,
                                   struct FastOneByteString *const p_str,
                                   uint64_t *p_buf, uint32_t off);

void Utf8Length(const v8::FunctionCallbackInfo<v8::Value> &args);
int32_t fastUtf8Length(void *p, struct FastOneByteString *const p_ret);

void HRTime(const v8::FunctionCallbackInfo<v8::Value> &args);
void fastHRTime(void *p, uint64_t *p_ret);

void ReadMemory(const v8::FunctionCallbackInfo<v8::Value> &args);
void fastReadMemory(void *p, uint64_t *p_buf, void *start, uint32_t size);

void ReadMemoryAtOffset(const v8::FunctionCallbackInfo<v8::Value> &args);
void fastReadMemoryAtOffset(void *p, uint64_t *p_buf, void *start,
                            uint32_t size, uint32_t off);

/* Fast API Properties */
void GetErrno(const v8::FunctionCallbackInfo<v8::Value> &args);
int fastGetErrno(void *p);
void SetErrno(const v8::FunctionCallbackInfo<v8::Value> &args);
void fastSetErrno(void *p, int32_t e);

void GetV8CallbackAddress(const v8::FunctionCallbackInfo<v8::Value> &args);

/* Master Runtime Initialization */
void Init(v8::Isolate *isolate, v8::Local<v8::ObjectTemplate> target);

} // namespace v8


#ifdef __cplusplus
extern "C" {
#endif

/* Embedder Context & Isolate Management Structure */
struct isolate_context {
  uint64_t start;
  int rc;
  int argc;
  int fd;
  int buflen;
  int cleanup;
  int onexit;
  unsigned int main_len;
  unsigned int js_len;
  char **argv;
  char *main;
  char *js;
  char *buf;
  char *globalobj;
  char *scriptname;
  void *startup_data;
  void *isolate;
};

typedef void (*v8_register_builtins_fn)();

typedef struct v8_main_options_s {
  const char *main_src;
  unsigned int main_len;
  const char *index_src;
  unsigned int index_len;
  const char *v8flags;
  int v8_threads;
  int v8flags_from_commandline;
  int cleanup_isolate;
  int on_exit;
  const char *entry_script_path;
  const char *snapshot_path;
  v8_register_builtins_fn register_builtins_fn;
} v8_main_options_t;

DLL_PUBLIC int v8_main(int argc, char **argv);
DLL_PUBLIC int v8_main_run(int argc, char **argv,
                           const v8_main_options_t *options);

DLL_PUBLIC int v8_create_isolate(int argc, char **argv, const char *main,
                                 unsigned int main_len, const char *js,
                                 unsigned int js_len, char *buf, int buflen,
                                 int fd, uint64_t start, const char *globalobj,
                                 const char *scriptname, int cleanup,
                                 int onexit, void *startup_data);

DLL_PUBLIC int v8_context_size();

DLL_PUBLIC void v8_create_isolate_context(
    int argc, char **argv, const char *main, unsigned int main_len,
    const char *js, unsigned int js_len, char *buf, int buflen, int fd,
    uint64_t start, const char *globalobj, const char *scriptname, int cleanup,
    int onexit, void *startup_data, struct isolate_context *ctx);

DLL_PUBLIC void v8_start_isolate(void *ptr);
DLL_PUBLIC void v8_destroy_isolate_context(struct isolate_context *ctx);

DLL_PUBLIC void v8_setup(int *argc, char **argv, const char *v8flags,
                         int v8_threads, int v8flags_from_commandline);
DLL_PUBLIC void v8_shutdown(int cleanup);
DLL_PUBLIC void v8_register_external_reference(intptr_t ref);
DLL_PUBLIC const intptr_t *v8_get_external_references(void);

#ifdef __cplusplus
struct exec_info {
  v8::Global<v8::Function> js_fn;
  v8::Isolate *isolate;
  uint64_t rv;
  int nargs;
};

struct callback_state {
  std::atomic<int> current{0};
  int max_contexts = 0;
  exec_info **contexts;
};

DLL_PUBLIC void v8_callback(exec_info *info);
DLL_PUBLIC void v8_async_callback(exec_info *info, callback_state *state);
#endif

#ifdef __cplusplus
}
#endif

#endif /* B8G_V8_BINDING_H */
