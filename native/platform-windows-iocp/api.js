// lib/platform-windows-iocp/api.js - Native Windows I/O Completion Port (IOCP) Binding Specification

const preamble = `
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
`

const api = {
  iocpCreate: {
    parameters: ['u32'],
    result: 'pointer',
    name: 'win_iocp_create'
  },
  iocpAssociate: {
    parameters: ['pointer', 'pointer', 'u64'],
    pointers: ['HANDLE', 'HANDLE'],
    result: 'bool',
    name: 'win_iocp_associate'
  },
  iocpPost: {
    parameters: ['pointer', 'u32', 'u64', 'pointer'],
    pointers: ['HANDLE', , , 'void*'],
    result: 'bool',
    name: 'win_iocp_post'
  },
  iocpGet: {
    parameters: ['pointer', 'u32', 'pointer'],
    pointers: ['HANDLE', , 'uint64_t*'],
    result: 'i32',
    name: 'win_iocp_get'
  },
  iocpGetEx: {
    parameters: ['pointer', 'pointer', 'u32', 'pointer', 'u32', 'bool'],
    pointers: ['HANDLE', 'void*', , 'uint32_t*'],
    result: 'i32',
    name: 'win_iocp_get_ex'
  }
}

const constants = {
  INFINITE: 0xFFFFFFFF,
  WAIT_OBJECT_0: 0,
  WAIT_TIMEOUT: 258,
  WAIT_FAILED: 0xFFFFFFFF,
  INVALID_HANDLE_VALUE: -1
}

const name = 'platform_windows_iocp'
const includes = ['windows.h']

export { api, constants, includes, name, preamble }
export default { api, constants, includes, name, preamble }

