#ifndef B8G_SCHEDULER_AFFINITY_H
#define B8G_SCHEDULER_AFFINITY_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

#if defined(_WIN32) || defined(__CYGWIN__)
  #define B8G_SCHED_EXPORT __declspec(dllexport)
#else
  #define B8G_SCHED_EXPORT __attribute__((visibility("default")))
#endif

/* Hardware core query and affinity pinning */
B8G_SCHED_EXPORT uint32_t b8g_sched_get_cpu_count(void);
B8G_SCHED_EXPORT uint32_t b8g_sched_get_current_core(void);
B8G_SCHED_EXPORT int32_t  b8g_sched_set_thread_affinity(uint32_t core_id);
B8G_SCHED_EXPORT int32_t  b8g_sched_set_thread_priority(int32_t priority_level);
B8G_SCHED_EXPORT void     b8g_sched_yield(void);

#ifdef __cplusplus
}
#endif

#endif /* B8G_SCHEDULER_AFFINITY_H */

