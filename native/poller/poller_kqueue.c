#include "b8g_poller.h"

#if defined(__APPLE__) || defined(__FreeBSD__) || defined(__OpenBSD__) || defined(__NetBSD__)
#include <sys/types.h>
#include <sys/event.h>
#include <sys/time.h>
#include <unistd.h>
#include <stdlib.h>
#include <errno.h>

typedef struct mac_poller {
  int kq;
  uint32_t queue_depth;
} mac_poller_t;

b8g_poller_handle_t b8g_poller_create(uint32_t queue_depth) {
  int kq = kqueue();
  if (kq < 0) return NULL;
  mac_poller_t* p = (mac_poller_t*)malloc(sizeof(mac_poller_t));
  if (!p) {
    close(kq);
    return NULL;
  }
  p->kq = kq;
  p->queue_depth = queue_depth ? queue_depth : 1024;
  return (b8g_poller_handle_t)p;
}

int32_t b8g_poller_add(b8g_poller_handle_t handle, intptr_t fd, uint32_t events, uint64_t udata) {
  if (!handle) return -1;
  mac_poller_t* p = (mac_poller_t*)handle;
  struct kevent64_s kev[2];
  int count = 0;

  if (events & B8G_POLL_READ) {
    EV_SET64(&kev[count], (uint64_t)fd, EVFILT_READ, EV_ADD | EV_ENABLE, 0, 0, udata, 0, 0);
    count++;
  }
  if (events & B8G_POLL_WRITE) {
    EV_SET64(&kev[count], (uint64_t)fd, EVFILT_WRITE, EV_ADD | EV_ENABLE, 0, 0, udata, 0, 0);
    count++;
  }
  if (count == 0) return 0;
  return kevent64(p->kq, kev, count, NULL, 0, 0, NULL);
}

int32_t b8g_poller_modify(b8g_poller_handle_t handle, intptr_t fd, uint32_t events, uint64_t udata) {
  return b8g_poller_add(handle, fd, events, udata);
}

int32_t b8g_poller_remove(b8g_poller_handle_t handle, intptr_t fd) {
  if (!handle) return -1;
  mac_poller_t* p = (mac_poller_t*)handle;
  struct kevent64_s kev[2];
  EV_SET64(&kev[0], (uint64_t)fd, EVFILT_READ, EV_DELETE, 0, 0, 0, 0, 0);
  EV_SET64(&kev[1], (uint64_t)fd, EVFILT_WRITE, EV_DELETE, 0, 0, 0, 0, 0);
  return kevent64(p->kq, kev, 2, NULL, 0, 0, NULL);
}

int32_t b8g_poller_wait(b8g_poller_handle_t handle, b8g_event_record_t* out_events, uint32_t max_events, int32_t timeout_ms) {
  if (!handle || !out_events || max_events == 0) return -1;
  mac_poller_t* p = (mac_poller_t*)handle;

  struct kevent64_s eventlist[256];
  uint32_t batch = (max_events > 256) ? 256 : max_events;
  struct timespec ts;
  struct timespec* pts = NULL;
  if (timeout_ms >= 0) {
    ts.tv_sec = timeout_ms / 1000;
    ts.tv_nsec = (timeout_ms % 1000) * 1000000;
    pts = &ts;
  }

  int n = kevent64(p->kq, NULL, 0, eventlist, (int)batch, 0, pts);
  if (n < 0) {
    if (errno == EINTR) return 0;
    return -1;
  }
  for (int i = 0; i < n; i++) {
    out_events[i].udata = eventlist[i].udata;
    out_events[i].fd = (uint32_t)eventlist[i].ident;
    out_events[i].events = (eventlist[i].filter == EVFILT_READ) ? B8G_POLL_READ : B8G_POLL_WRITE;
    if (eventlist[i].flags & EV_ERROR) out_events[i].events |= B8G_POLL_ERROR;
    if (eventlist[i].flags & EV_EOF) out_events[i].events |= B8G_POLL_HANGUP;
    out_events[i].status = (int32_t)eventlist[i].data;
    out_events[i].flags = 0;
  }
  return n;
}

int32_t b8g_poller_post(b8g_poller_handle_t handle, uint64_t udata, uint32_t bytes) {
  if (!handle) return -1;
  mac_poller_t* p = (mac_poller_t*)handle;
  struct kevent64_s kev;
  EV_SET64(&kev, 0, EVFILT_USER, 0, NOTE_TRIGGER, (int64_t)bytes, udata, 0, 0);
  return kevent64(p->kq, &kev, 1, NULL, 0, 0, NULL);
}

void b8g_poller_destroy(b8g_poller_handle_t handle) {
  if (!handle) return;
  mac_poller_t* p = (mac_poller_t*)handle;
  if (p->kq >= 0) close(p->kq);
  free(p);
}

#endif

