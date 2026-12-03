#include "b8g_scheduler_affinity.h"

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

uint32_t b8g_sched_get_cpu_count(void) {
  SYSTEM_INFO si;
  GetSystemInfo(&si);
  return si.dwNumberOfProcessors;
}

uint32_t b8g_sched_get_current_core(void) {
  return (uint32_t)GetCurrentProcessorNumber();
}

int32_t b8g_sched_set_thread_affinity(uint32_t core_id) {
  uint32_t max_cores = b8g_sched_get_cpu_count();
  if (core_id >= max_cores) return -1;
  DWORD_PTR mask = ((DWORD_PTR)1) << core_id;
  DWORD_PTR prev = SetThreadAffinityMask(GetCurrentThread(), mask);
  if (prev == 0) return -1;
  SetThreadIdealProcessor(GetCurrentThread(), (DWORD)core_id);
  return 0;
}

int32_t b8g_sched_set_thread_priority(int32_t priority_level) {
  // Mapping priority: -2 (lowest), -1 (below normal), 0 (normal), 1 (above normal), 2 (highest)
  int win_priority = THREAD_PRIORITY_NORMAL;
  if (priority_level <= -2) win_priority = THREAD_PRIORITY_LOWEST;
  else if (priority_level == -1) win_priority = THREAD_PRIORITY_BELOW_NORMAL;
  else if (priority_level == 1) win_priority = THREAD_PRIORITY_ABOVE_NORMAL;
  else if (priority_level >= 2) win_priority = THREAD_PRIORITY_HIGHEST;

  return SetThreadPriority(GetCurrentThread(), win_priority) ? 0 : -1;
}

void b8g_sched_yield(void) {
  SwitchToThread();
}

#elif defined(__linux__)
#define _GNU_SOURCE
#include <sched.h>
#include <unistd.h>
#include <sys/resource.h>

uint32_t b8g_sched_get_cpu_count(void) {
  long n = sysconf(_SC_NPROCESSORS_ONLN);
  return (n > 0) ? (uint32_t)n : 1;
}

uint32_t b8g_sched_get_current_core(void) {
  int c = sched_getcpu();
  return (c >= 0) ? (uint32_t)c : 0;
}

int32_t b8g_sched_set_thread_affinity(uint32_t core_id) {
  cpu_set_t cpuset;
  CPU_ZERO(&cpuset);
  CPU_SET(core_id, &cpuset);
  return sched_setaffinity(0, sizeof(cpu_set_t), &cpuset);
}

int32_t b8g_sched_set_thread_priority(int32_t priority_level) {
  // Translate to nice value: priority_level 2 -> nice -10, 0 -> 0, -2 -> 10
  int nice_val = -priority_level * 5;
  return setpriority(PRIO_PROCESS, 0, nice_val);
}

void b8g_sched_yield(void) {
  sched_yield();
}

#elif defined(__APPLE__)
#include <sys/types.h>
#include <sys/sysctl.h>
#include <mach/mach.h>
#include <mach/thread_policy.h>
#include <sched.h>
#include <unistd.h>

uint32_t b8g_sched_get_cpu_count(void) {
  int count = 1;
  size_t size = sizeof(count);
  if (sysctlbyname("hw.ncpu", &count, &size, NULL, 0) == 0 && count > 0) {
    return (uint32_t)count;
  }
  return 1;
}

uint32_t b8g_sched_get_current_core(void) {
  return 0; // Darwin kernel abstracts explicit core query
}

int32_t b8g_sched_set_thread_affinity(uint32_t core_id) {
  thread_affinity_policy_data_t policy = { (integer_t)core_id };
  kern_return_t ret = thread_policy_set(
    mach_thread_self(),
    THREAD_AFFINITY_POLICY,
    (thread_policy_t)&policy,
    THREAD_AFFINITY_POLICY_COUNT
  );
  return (ret == KERN_SUCCESS) ? 0 : -1;
}

int32_t b8g_sched_set_thread_priority(int32_t priority_level) {
  return 0;
}

void b8g_sched_yield(void) {
  sched_yield();
}

#else
uint32_t b8g_sched_get_cpu_count(void) { return 1; }
uint32_t b8g_sched_get_current_core(void) { return 0; }
int32_t  b8g_sched_set_thread_affinity(uint32_t core_id) { return 0; }
int32_t  b8g_sched_set_thread_priority(int32_t priority_level) { return 0; }
void     b8g_sched_yield(void) {}
#endif

