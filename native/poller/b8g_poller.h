#ifndef B8G_POLLER_H
#define B8G_POLLER_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

#if defined(_WIN32) || defined(__CYGWIN__)
  #define B8G_POLLER_EXPORT __declspec(dllexport)
#else
  #define B8G_POLLER_EXPORT __attribute__((visibility("default")))
#endif

typedef void* b8g_poller_handle_t;

/* Event interest and trigger flags */
typedef enum b8g_poll_event {
  B8G_POLL_NONE     = 0,
  B8G_POLL_READ     = 1 << 0,
  B8G_POLL_WRITE    = 1 << 1,
  B8G_POLL_ERROR    = 1 << 2,
  B8G_POLL_HANGUP   = 1 << 3,
  B8G_POLL_EDGE     = 1 << 4,
  B8G_POLL_ONESHOT  = 1 << 5
} b8g_poll_event_t;

/* Compact 24-byte event notification record */
#pragma pack(push, 8)
typedef struct b8g_event_record {
  uint64_t udata;       /* User tag or pointer */
  uint32_t fd;          /* Handle / file descriptor */
  uint32_t events;      /* b8g_poll_event_t bitmask */
  int32_t  status;      /* Error code or byte count */
  uint32_t flags;       /* Internal / OS specific flags */
} b8g_event_record_t;
#pragma pack(pop)

/* Core Poller Functions */
B8G_POLLER_EXPORT b8g_poller_handle_t b8g_poller_create(uint32_t queue_depth);
B8G_POLLER_EXPORT int32_t b8g_poller_add(b8g_poller_handle_t p, intptr_t fd, uint32_t events, uint64_t udata);
B8G_POLLER_EXPORT int32_t b8g_poller_modify(b8g_poller_handle_t p, intptr_t fd, uint32_t events, uint64_t udata);
B8G_POLLER_EXPORT int32_t b8g_poller_remove(b8g_poller_handle_t p, intptr_t fd);
B8G_POLLER_EXPORT int32_t b8g_poller_wait(b8g_poller_handle_t p, b8g_event_record_t* out_events, uint32_t max_events, int32_t timeout_ms);
B8G_POLLER_EXPORT int32_t b8g_poller_post(b8g_poller_handle_t p, uint64_t udata, uint32_t bytes);
B8G_POLLER_EXPORT void    b8g_poller_destroy(b8g_poller_handle_t p);

#ifdef __cplusplus
}
#endif

#endif /* B8G_POLLER_H */

