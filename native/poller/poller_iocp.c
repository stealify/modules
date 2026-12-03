#include "b8g_poller.h"

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdlib.h>

typedef struct win_poller {
  HANDLE iocp;
  uint32_t queue_depth;
} win_poller_t;

b8g_poller_handle_t b8g_poller_create(uint32_t queue_depth) {
  HANDLE h = CreateIoCompletionPort(INVALID_HANDLE_VALUE, NULL, 0, 0);
  if (!h) return NULL;
  win_poller_t* p = (win_poller_t*)malloc(sizeof(win_poller_t));
  if (!p) {
    CloseHandle(h);
    return NULL;
  }
  p->iocp = h;
  p->queue_depth = queue_depth ? queue_depth : 1024;
  return (b8g_poller_handle_t)p;
}

int32_t b8g_poller_add(b8g_poller_handle_t handle, intptr_t fd, uint32_t events, uint64_t udata) {
  if (!handle) return -1;
  win_poller_t* p = (win_poller_t*)handle;
  HANDLE res = CreateIoCompletionPort((HANDLE)fd, p->iocp, (ULONG_PTR)udata, 0);
  return (res != NULL) ? 0 : -1;
}

int32_t b8g_poller_modify(b8g_poller_handle_t handle, intptr_t fd, uint32_t events, uint64_t udata) {
  // IOCP associations are immutable per handle; udata update handled by caller keying
  return 0;
}

int32_t b8g_poller_remove(b8g_poller_handle_t handle, intptr_t fd) {
  // IOCP auto-removes on handle close
  return 0;
}

int32_t b8g_poller_wait(b8g_poller_handle_t handle, b8g_event_record_t* out_events, uint32_t max_events, int32_t timeout_ms) {
  if (!handle || !out_events || max_events == 0) return -1;
  win_poller_t* p = (win_poller_t*)handle;

  DWORD ms = (timeout_ms < 0) ? INFINITE : (DWORD)timeout_ms;

  if (max_events > 1) {
    OVERLAPPED_ENTRY entries[256];
    ULONG fetch_count = (max_events > 256) ? 256 : max_events;
    ULONG removed = 0;
    BOOL ok = GetQueuedCompletionStatusEx(p->iocp, entries, fetch_count, &removed, ms, FALSE);
    if (!ok) {
      DWORD err = GetLastError();
      if (err == WAIT_TIMEOUT) return 0;
      return -1;
    }
    for (ULONG i = 0; i < removed; i++) {
      out_events[i].udata = (uint64_t)entries[i].lpCompletionKey;
      out_events[i].fd = (uint32_t)(uintptr_t)entries[i].lpOverlapped;
      out_events[i].events = B8G_POLL_READ | B8G_POLL_WRITE;
      out_events[i].status = (int32_t)entries[i].dwNumberOfBytesTransferred;
      out_events[i].flags = 0;
    }
    return (int32_t)removed;
  } else {
    DWORD bytes = 0;
    ULONG_PTR key = 0;
    LPOVERLAPPED ov = NULL;
    BOOL ok = GetQueuedCompletionStatus(p->iocp, &bytes, &key, &ov, ms);
    if (!ok) {
      DWORD err = GetLastError();
      if (err == WAIT_TIMEOUT) return 0;
      if (!ov) return -1;
    }
    out_events[0].udata = (uint64_t)key;
    out_events[0].fd = (uint32_t)(uintptr_t)ov;
    out_events[0].events = B8G_POLL_READ | B8G_POLL_WRITE;
    out_events[0].status = (int32_t)bytes;
    out_events[0].flags = 0;
    return 1;
  }
}

int32_t b8g_poller_post(b8g_poller_handle_t handle, uint64_t udata, uint32_t bytes) {
  if (!handle) return -1;
  win_poller_t* p = (win_poller_t*)handle;
  BOOL ok = PostQueuedCompletionStatus(p->iocp, (DWORD)bytes, (ULONG_PTR)udata, NULL);
  return ok ? 0 : -1;
}

void b8g_poller_destroy(b8g_poller_handle_t handle) {
  if (!handle) return;
  win_poller_t* p = (win_poller_t*)handle;
  if (p->iocp) CloseHandle(p->iocp);
  free(p);
}

#endif

