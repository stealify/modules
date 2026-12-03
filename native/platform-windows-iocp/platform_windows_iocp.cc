// [Auto-generated bindings by awesome-os-component]




#include <windows.h>






#include "binding.h"

static const component_api_t* g_component = nullptr;


#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static inline void* win_iocp_create(uint32_t concurrency) {
  HANDLE h = CreateIoCompletionPort(INVALID_HANDLE_VALUE, NULL, 0, (DWORD)concurrency);
  if (!h) return (void*)(uintptr_t)0;
  return (void*)h;
}

static inline bool win_iocp_associate(void* iocp_handle, void* file_handle, uint64_t completion_key) {
  HANDLE h = CreateIoCompletionPort((HANDLE)file_handle, (HANDLE)iocp_handle, (ULONG_PTR)completion_key, 0);
  return h != NULL;
}

static inline bool win_iocp_post(void* iocp_handle, uint32_t bytes, uint64_t completion_key, void* overlapped) {
  return PostQueuedCompletionStatus((HANDLE)iocp_handle, (DWORD)bytes, (ULONG_PTR)completion_key, (LPOVERLAPPED)overlapped) != 0;
}

static inline int32_t win_iocp_get(void* iocp_handle, uint32_t timeout_ms, uint64_t* out_tuple) {
  DWORD bytes = 0;
  ULONG_PTR key = 0;
  LPOVERLAPPED ov = NULL;
  BOOL ok = GetQueuedCompletionStatus((HANDLE)iocp_handle, &bytes, &key, &ov, (DWORD)timeout_ms);
  if (out_tuple) {
    out_tuple[0] = (uint64_t)bytes;
    out_tuple[1] = (uint64_t)key;
    out_tuple[2] = (uint64_t)(uintptr_t)ov;
  }
  if (!ok) {
    if (!ov) return -1;
    return 0;
  }
  return 1;
}

static inline int32_t win_iocp_get_ex(void* iocp_handle, void* entries, uint32_t max_entries, uint32_t* out_count, uint32_t timeout_ms, bool alertable) {
  ULONG removed = 0;
  BOOL ok = GetQueuedCompletionStatusEx(
    (HANDLE)iocp_handle,
    (LPOVERLAPPED_ENTRY)entries,
    (ULONG)max_entries,
    &removed,
    (DWORD)timeout_ms,
    (BOOL)alertable
  );
  if (out_count) *out_count = (uint32_t)removed;
  return ok ? (int32_t)removed : -1;
}

#ifdef __linux__

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif


static void iocpCreateSlow(component_args_t* args) {
  uint32_t v0 = static_cast<uint32_t>(g_component->arg_u32(args, 0));
  void* rc = win_iocp_create(v0);
  g_component->return_pointer(args, (void*)(rc));
}

static void iocpCreateFast(void* p, uint32_t p0, uint64_t* p_ret) {
  uint32_t v0 = p0;
  void* r = win_iocp_create(v0);

  p_ret[0] = (uint64_t)r;
}
static const component_type_t iocpCreate_params[2] = {
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t iocpCreate_def = {
  "iocpCreate",
  reinterpret_cast<void*>(&iocpCreateFast),
  iocpCreateSlow,
  COMPONENT_TYPE_VOID,
  2,
  iocpCreate_params,
  true
};

static void iocpAssociateSlow(component_args_t* args) {
  HANDLE v0 = reinterpret_cast<HANDLE>(g_component->arg_pointer(args, 0));
  HANDLE v1 = reinterpret_cast<HANDLE>(g_component->arg_pointer(args, 1));
  uint64_t v2 = static_cast<uint64_t>(g_component->arg_u64(args, 2));
  uint8_t rc = win_iocp_associate(v0, v1, v2);
  g_component->return_bool(args, static_cast<bool>(rc));
}

static uint8_t iocpAssociateFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t p2) {
  HANDLE v0 = reinterpret_cast<HANDLE>(p0);
  HANDLE v1 = reinterpret_cast<HANDLE>(p1);
  uint64_t v2 = p2;
  return win_iocp_associate(v0, v1, v2);
}
static const component_type_t iocpAssociate_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U64
};
static const component_fast_call_def_t iocpAssociate_def = {
  "iocpAssociate",
  reinterpret_cast<void*>(&iocpAssociateFast),
  iocpAssociateSlow,
  COMPONENT_TYPE_BOOL,
  3,
  iocpAssociate_params,
  true
};

static void iocpPostSlow(component_args_t* args) {
  HANDLE v0 = reinterpret_cast<HANDLE>(g_component->arg_pointer(args, 0));
  uint32_t v1 = static_cast<uint32_t>(g_component->arg_u32(args, 1));
  uint64_t v2 = static_cast<uint64_t>(g_component->arg_u64(args, 2));
  void* v3 = reinterpret_cast<void*>(g_component->arg_pointer(args, 3));
  uint8_t rc = win_iocp_post(v0, v1, v2, v3);
  g_component->return_bool(args, static_cast<bool>(rc));
}

static uint8_t iocpPostFast(void* p, uint64_t* p0, uint32_t p1, uint64_t p2, uint64_t* p3) {
  HANDLE v0 = reinterpret_cast<HANDLE>(p0);
  uint32_t v1 = p1;
  uint64_t v2 = p2;
  void* v3 = reinterpret_cast<void*>(p3);
  return win_iocp_post(v0, v1, v2, v3);
}
static const component_type_t iocpPost_params[4] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_U64,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t iocpPost_def = {
  "iocpPost",
  reinterpret_cast<void*>(&iocpPostFast),
  iocpPostSlow,
  COMPONENT_TYPE_BOOL,
  4,
  iocpPost_params,
  true
};

static void iocpGetSlow(component_args_t* args) {
  HANDLE v0 = reinterpret_cast<HANDLE>(g_component->arg_pointer(args, 0));
  uint32_t v1 = static_cast<uint32_t>(g_component->arg_u32(args, 1));
  uint64_t* v2 = reinterpret_cast<uint64_t*>(g_component->arg_pointer(args, 2));
  int32_t rc = win_iocp_get(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t iocpGetFast(void* p, uint64_t* p0, uint32_t p1, uint64_t* p2) {
  HANDLE v0 = reinterpret_cast<HANDLE>(p0);
  uint32_t v1 = p1;
  uint64_t* v2 = reinterpret_cast<uint64_t*>(p2);
  return win_iocp_get(v0, v1, v2);
}
static const component_type_t iocpGet_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t iocpGet_def = {
  "iocpGet",
  reinterpret_cast<void*>(&iocpGetFast),
  iocpGetSlow,
  COMPONENT_TYPE_I32,
  3,
  iocpGet_params,
  true
};

static void iocpGetExSlow(component_args_t* args) {
  HANDLE v0 = reinterpret_cast<HANDLE>(g_component->arg_pointer(args, 0));
  void* v1 = reinterpret_cast<void*>(g_component->arg_pointer(args, 1));
  uint32_t v2 = static_cast<uint32_t>(g_component->arg_u32(args, 2));
  uint32_t* v3 = reinterpret_cast<uint32_t*>(g_component->arg_pointer(args, 3));
  uint32_t v4 = static_cast<uint32_t>(g_component->arg_u32(args, 4));
  bool v5 = g_component->arg_bool(args, 5);
  int32_t rc = win_iocp_get_ex(v0, v1, v2, v3, v4, v5);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t iocpGetExFast(void* p, uint64_t* p0, uint64_t* p1, uint32_t p2, uint64_t* p3, uint32_t p4, uint8_t p5) {
  HANDLE v0 = reinterpret_cast<HANDLE>(p0);
  void* v1 = reinterpret_cast<void*>(p1);
  uint32_t v2 = p2;
  uint32_t* v3 = reinterpret_cast<uint32_t*>(p3);
  uint32_t v4 = p4;
  uint8_t v5 = p5;
  return win_iocp_get_ex(v0, v1, v2, v3, v4, v5);
}
static const component_type_t iocpGetEx_params[6] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_BOOL
};
static const component_fast_call_def_t iocpGetEx_def = {
  "iocpGetEx",
  reinterpret_cast<void*>(&iocpGetExFast),
  iocpGetExSlow,
  COMPONENT_TYPE_I32,
  6,
  iocpGetEx_params,
  true
};

#ifdef __linux__

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif


static int init_platform_windows_iocp(component_env_t* env, component_module_t* target, const component_api_t* component) {
  g_component = component;
  component_module_t* mod = component->create_module(env, "platform_windows_iocp");
  component->set_fast_method(mod, &iocpCreate_def);
  component->set_fast_method(mod, &iocpAssociate_def);
  component->set_fast_method(mod, &iocpPost_def);
  component->set_fast_method(mod, &iocpGet_def);
  component->set_fast_method(mod, &iocpGetEx_def);

#ifdef __linux__

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif
  component->set_constant_i64(mod, "INFINITE", static_cast<int64_t>(4294967295));
  component->set_constant_i64(mod, "WAIT_OBJECT_0", static_cast<int64_t>(0));
  component->set_constant_i64(mod, "WAIT_TIMEOUT", static_cast<int64_t>(258));
  component->set_constant_i64(mod, "WAIT_FAILED", static_cast<int64_t>(4294967295));
  component->set_constant_i64(mod, "INVALID_HANDLE_VALUE", static_cast<int64_t>(-1));

#ifdef __linux__

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif



#ifdef __MACH__

#endif
#ifdef __linux__

#endif
#ifdef _WIN64

#endif
  component->set_submodule(target, "platform_windows_iocp", mod);

  return 0;
}

COMPONENT_MODULE(platform_windows_iocp, init_platform_windows_iocp)


