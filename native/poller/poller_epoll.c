#include "b8g_poller.h"

#ifdef __linux__
#include <sys/epoll.h>
#include <unistd.h>
#include <stdlib.h>
#include <errno.h>

typedef struct linux_poller {
  int epfd;
  uint32_t queue_depth;
} linux_poller_t;

static inline uint32_t to_epoll_events(uint32_t events) {
  uint32_t ev = 0;
  if (events & B8G_POLL_READ) ev |= EPOLLIN;
  if (events & B8G_POLL_WRITE) ev |= EPOLLOUT;
  if (events & B8G_POLL_ERROR) ev |= EPOLLERR;
  if (events & B8G_POLL_HANGUP) ev |= EPOLLHUP;
  if (events & B8G_POLL_EDGE) ev |= EPOLLET;
  if (events & B8G_POLL_ONESHOT) ev |= EPOLLONESHOT;
  return ev;
}

static inline uint32_t from_epoll_events(uint32_t ev) {
  uint32_t events = 0;
  if (ev & EPOLLIN) events |= B8G_POLL_READ;
  if (ev & EPOLLOUT) events |= B8G_POLL_WRITE;
  if (ev & EPOLLERR) events |= B8G_POLL_ERROR;
  if (ev & EPOLLHUP) events |= B8G_POLL_HANGUP;
  return events;
}

b8g_poller_handle_t b8g_poller_create(uint32_t queue_depth) {
  int epfd = epoll_create1(EPOLL_CLOEXEC);
  if (epfd < 0) return NULL;
  linux_poller_t* p = (linux_poller_t*)malloc(sizeof(linux_poller_t));
  if (!p) {
    close(epfd);
    return NULL;
  }
  p->epfd = epfd;
  p->queue_depth = queue_depth ? queue_depth : 1024;
  return (b8g_poller_handle_t)p;
}

int32_t b8g_poller_add(b8g_poller_handle_t handle, intptr_t fd, uint32_t events, uint64_t udata) {
  if (!handle) return -1;
  linux_poller_t* p = (linux_poller_t*)handle;
  struct epoll_event ev;
  ev.events = to_epoll_events(events);
  ev.data.u64 = udata;
  return epoll_ctl(p->epfd, EPOLL_CTL_ADD, (int)fd, &ev);
}

int32_t b8g_poller_modify(b8g_poller_handle_t handle, intptr_t fd, uint32_t events, uint64_t udata) {
  if (!handle) return -1;
  linux_poller_t* p = (linux_poller_t*)handle;
  struct epoll_event ev;
  ev.events = to_epoll_events(events);
  ev.data.u64 = udata;
  return epoll_ctl(p->epfd, EPOLL_CTL_MOD, (int)fd, &ev);
}

int32_t b8g_poller_remove(b8g_poller_handle_t handle, intptr_t fd) {
  if (!handle) return -1;
  linux_poller_t* p = (linux_poller_t*)handle;
  return epoll_ctl(p->epfd, EPOLL_CTL_DEL, (int)fd, NULL);
}

int32_t b8g_poller_wait(b8g_poller_handle_t handle, b8g_event_record_t* out_events, uint32_t max_events, int32_t timeout_ms) {
  if (!handle || !out_events || max_events == 0) return -1;
  linux_poller_t* p = (linux_poller_t*)handle;

  struct epoll_event ep_events[256];
  uint32_t batch = (max_events > 256) ? 256 : max_events;
  int n = epoll_wait(p->epfd, ep_events, (int)batch, timeout_ms);
  if (n < 0) {
    if (errno == EINTR) return 0;
    return -1;
  }
  for (int i = 0; i < n; i++) {
    out_events[i].udata = ep_events[i].data.u64;
    out_events[i].fd = (uint32_t)(ep_events[i].data.u64 & 0xFFFFFFFF);
    out_events[i].events = from_epoll_events(ep_events[i].events);
    out_events[i].status = 0;
    out_events[i].flags = 0;
  }
  return n;
}

int32_t b8g_poller_post(b8g_poller_handle_t handle, uint64_t udata, uint32_t bytes) {
  // Post wake-up notification (typically paired with eventfd in pure Linux loop)
  return 0;
}

void b8g_poller_destroy(b8g_poller_handle_t handle) {
  if (!handle) return;
  linux_poller_t* p = (linux_poller_t*)handle;
  if (p->epfd >= 0) close(p->epfd);
  free(p);
}

#endif

