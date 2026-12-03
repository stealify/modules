// [Auto-generated bindings by awesome-os-component]




#include <sys/times.h>

#include <sys/resource.h>

#include <unistd.h>

#include <sys/wait.h>

#include <signal.h>

#include <sys/mman.h>

#include <stdlib.h>

#include <string.h>


#ifdef __linux__
#include <sys/eventfd.h>
#include <sys/timerfd.h>
#include <sys/sysinfo.h>
#include <linux/userfaultfd.h>
#endif



#include "binding.h"

static const component_api_t* g_component = nullptr;


#ifdef __linux__

#ifdef __cplusplus
extern "C"
    {
#endif
    extern
    int __xpg_strerror_r(int errcode,char* buffer,size_t length);
    #define strerror_r __xpg_strerror_r
#ifdef __cplusplus
    }
#endif

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif


static void mmapSlow(component_args_t* args) {
  void* v0 = reinterpret_cast<void*>(g_component->arg_pointer(args, 0));
  uint32_t v1 = static_cast<uint32_t>(g_component->arg_u32(args, 1));
  int32_t v2 = static_cast<int32_t>(g_component->arg_i32(args, 2));
  int32_t v3 = static_cast<int32_t>(g_component->arg_i32(args, 3));
  int32_t v4 = static_cast<int32_t>(g_component->arg_i32(args, 4));
  uint32_t v5 = static_cast<uint32_t>(g_component->arg_u32(args, 5));
  void* rc = mmap(v0, v1, v2, v3, v4, v5);
  g_component->return_pointer(args, (void*)(rc));
}

static void mmapFast(void* p, uint64_t* p0, uint32_t p1, int32_t p2, int32_t p3, int32_t p4, uint32_t p5, uint64_t* p_ret) {
  void* v0 = reinterpret_cast<void*>(p0);
  uint32_t v1 = p1;
  int32_t v2 = p2;
  int32_t v3 = p3;
  int32_t v4 = p4;
  uint32_t v5 = p5;
  void* r = mmap(v0, v1, v2, v3, v4, v5);

  p_ret[0] = (uint64_t)r;
}
static const component_type_t mmap_params[7] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t mmap_def = {
  "mmap",
  reinterpret_cast<void*>(&mmapFast),
  mmapSlow,
  COMPONENT_TYPE_VOID,
  7,
  mmap_params,
  true
};

static void munmapSlow(component_args_t* args) {
  void* v0 = reinterpret_cast<void*>(g_component->arg_pointer(args, 0));
  uint32_t v1 = static_cast<uint32_t>(g_component->arg_u32(args, 1));
  int32_t rc = munmap(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t munmapFast(void* p, uint64_t* p0, uint32_t p1) {
  void* v0 = reinterpret_cast<void*>(p0);
  uint32_t v1 = p1;
  return munmap(v0, v1);
}
static const component_type_t munmap_params[2] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32
};
static const component_fast_call_def_t munmap_def = {
  "munmap",
  reinterpret_cast<void*>(&munmapFast),
  munmapSlow,
  COMPONENT_TYPE_I32,
  2,
  munmap_params,
  true
};

static void getcwdSlow(component_args_t* args) {
  char* v0 = reinterpret_cast<char*>(g_component->arg_pointer(args, 0));
  int32_t v1 = static_cast<int32_t>(g_component->arg_i32(args, 1));
  char* rc = getcwd(v0, v1);
  g_component->return_pointer(args, (void*)(rc));
}

static void getcwdFast(void* p, uint64_t* p0, int32_t p1, uint64_t* p_ret) {
  char* v0 = reinterpret_cast<char*>(p0);
  int32_t v1 = p1;
  char* r = getcwd(v0, v1);

  p_ret[0] = (uint64_t)r;
}
static const component_type_t getcwd_params[3] = {
  COMPONENT_TYPE_BUFFER,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t getcwd_def = {
  "getcwd",
  reinterpret_cast<void*>(&getcwdFast),
  getcwdSlow,
  COMPONENT_TYPE_VOID,
  3,
  getcwd_params,
  true
};

static void mprotectSlow(component_args_t* args) {
  void* v0 = reinterpret_cast<void*>(g_component->arg_pointer(args, 0));
  uint32_t v1 = static_cast<uint32_t>(g_component->arg_u32(args, 1));
  int32_t v2 = static_cast<int32_t>(g_component->arg_i32(args, 2));
  int32_t rc = mprotect(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t mprotectFast(void* p, uint64_t* p0, uint32_t p1, int32_t p2) {
  void* v0 = reinterpret_cast<void*>(p0);
  uint32_t v1 = p1;
  int32_t v2 = p2;
  return mprotect(v0, v1, v2);
}
static const component_type_t mprotect_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t mprotect_def = {
  "mprotect",
  reinterpret_cast<void*>(&mprotectFast),
  mprotectSlow,
  COMPONENT_TYPE_I32,
  3,
  mprotect_params,
  true
};

static void memcpySlow(component_args_t* args) {
  void* v0 = reinterpret_cast<void*>(g_component->arg_pointer(args, 0));
  void* v1 = reinterpret_cast<void*>(g_component->arg_pointer(args, 1));
  uint32_t v2 = static_cast<uint32_t>(g_component->arg_u32(args, 2));
  void* rc = memcpy(v0, v1, v2);
  g_component->return_pointer(args, (void*)(rc));
}

static void memcpyFast(void* p, uint64_t* p0, uint64_t* p1, uint32_t p2, uint64_t* p_ret) {
  void* v0 = reinterpret_cast<void*>(p0);
  void* v1 = reinterpret_cast<void*>(p1);
  uint32_t v2 = p2;
  void* r = memcpy(v0, v1, v2);

  p_ret[0] = (uint64_t)r;
}
static const component_type_t memcpy_params[4] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t memcpy_def = {
  "memcpy",
  reinterpret_cast<void*>(&memcpyFast),
  memcpySlow,
  COMPONENT_TYPE_VOID,
  4,
  memcpy_params,
  true
};

static void memmoveSlow(component_args_t* args) {
  void* v0 = reinterpret_cast<void*>(g_component->arg_pointer(args, 0));
  void* v1 = reinterpret_cast<void*>(g_component->arg_pointer(args, 1));
  uint32_t v2 = static_cast<uint32_t>(g_component->arg_u32(args, 2));
  void* rc = memmove(v0, v1, v2);
  g_component->return_pointer(args, (void*)(rc));
}

static void memmoveFast(void* p, uint64_t* p0, uint64_t* p1, uint32_t p2, uint64_t* p_ret) {
  void* v0 = reinterpret_cast<void*>(p0);
  void* v1 = reinterpret_cast<void*>(p1);
  uint32_t v2 = p2;
  void* r = memmove(v0, v1, v2);

  p_ret[0] = (uint64_t)r;
}
static const component_type_t memmove_params[4] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t memmove_def = {
  "memmove",
  reinterpret_cast<void*>(&memmoveFast),
  memmoveSlow,
  COMPONENT_TYPE_VOID,
  4,
  memmove_params,
  true
};

static void exitSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  exit(v0);
  g_component->return_void(args);
}

static void exitFast(void* p, int32_t p0) {
  int32_t v0 = p0;
  exit(v0);
}
static const component_type_t exit_params[1] = {
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t exit_def = {
  "exit",
  reinterpret_cast<void*>(&exitFast),
  exitSlow,
  COMPONENT_TYPE_VOID,
  1,
  exit_params,
  true
};

static void usleepSlow(component_args_t* args) {
  uint32_t v0 = static_cast<uint32_t>(g_component->arg_u32(args, 0));
  int32_t rc = usleep(v0);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t usleepFast(void* p, uint32_t p0) {
  uint32_t v0 = p0;
  return usleep(v0);
}
static const component_type_t usleep_params[1] = {
  COMPONENT_TYPE_U32
};
static const component_fast_call_def_t usleep_def = {
  "usleep",
  reinterpret_cast<void*>(&usleepFast),
  usleepSlow,
  COMPONENT_TYPE_I32,
  1,
  usleep_params,
  true
};

static void getpidSlow(component_args_t* args) {

  int32_t rc = getpid();
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t getpidFast(void* p) {

  return getpid();
}
static const component_fast_call_def_t getpid_def = {
  "getpid",
  reinterpret_cast<void*>(&getpidFast),
  getpidSlow,
  COMPONENT_TYPE_I32,
  0,
  nullptr,
  true
};

static void getrusageSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  struct rusage* v1 = reinterpret_cast<struct rusage*>(g_component->arg_pointer(args, 1));
  int32_t rc = getrusage(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t getrusageFast(void* p, int32_t p0, uint64_t* p1) {
  int32_t v0 = p0;
  struct rusage* v1 = reinterpret_cast<struct rusage*>(p1);
  return getrusage(v0, v1);
}
static const component_type_t getrusage_params[2] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t getrusage_def = {
  "getrusage",
  reinterpret_cast<void*>(&getrusageFast),
  getrusageSlow,
  COMPONENT_TYPE_I32,
  2,
  getrusage_params,
  true
};

static void sleepSlow(component_args_t* args) {
  uint32_t v0 = static_cast<uint32_t>(g_component->arg_u32(args, 0));
  uint32_t rc = sleep(v0);
  g_component->return_u32(args, static_cast<uint32_t>(rc));
}

static uint32_t sleepFast(void* p, uint32_t p0) {
  uint32_t v0 = p0;
  return sleep(v0);
}
static const component_type_t sleep_params[1] = {
  COMPONENT_TYPE_U32
};
static const component_fast_call_def_t sleep_def = {
  "sleep",
  reinterpret_cast<void*>(&sleepFast),
  sleepSlow,
  COMPONENT_TYPE_U32,
  1,
  sleep_params,
  true
};

static void forkSlow(component_args_t* args) {

  int32_t rc = fork();
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t forkFast(void* p) {

  return fork();
}
static const component_fast_call_def_t fork_def = {
  "fork",
  reinterpret_cast<void*>(&forkFast),
  forkSlow,
  COMPONENT_TYPE_I32,
  0,
  nullptr,
  true
};

static void killSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  int32_t v1 = static_cast<int32_t>(g_component->arg_i32(args, 1));
  int32_t rc = kill(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t killFast(void* p, int32_t p0, int32_t p1) {
  int32_t v0 = p0;
  int32_t v1 = p1;
  return kill(v0, v1);
}
static const component_type_t kill_params[2] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t kill_def = {
  "kill",
  reinterpret_cast<void*>(&killFast),
  killSlow,
  COMPONENT_TYPE_I32,
  2,
  kill_params,
  true
};

static void waitpidSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  int* v1 = reinterpret_cast<int*>(g_component->arg_pointer(args, 1));
  int32_t v2 = static_cast<int32_t>(g_component->arg_i32(args, 2));
  int32_t rc = waitpid(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t waitpidFast(void* p, int32_t p0, uint64_t* p1, int32_t p2) {
  int32_t v0 = p0;
  int* v1 = reinterpret_cast<int*>(p1);
  int32_t v2 = p2;
  return waitpid(v0, v1, v2);
}
static const component_type_t waitpid_params[3] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_BUFFER,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t waitpid_def = {
  "waitpid",
  reinterpret_cast<void*>(&waitpidFast),
  waitpidSlow,
  COMPONENT_TYPE_I32,
  3,
  waitpid_params,
  true
};

static void execvpSlow(component_args_t* args) {
  size_t v0_len = 0;
  const char* v0 = g_component->arg_string(args, 0, &v0_len);
  char* const* v1 = reinterpret_cast<char* const*>(g_component->arg_pointer(args, 1));
  int32_t rc = execvp(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t execvpFast(void* p, component_fast_string* const p0, uint64_t* p1) {
  component_fast_string* const v0 = p0;
  char* const* v1 = reinterpret_cast<char* const*>(p1);
  return execvp(v0->data, v1);
}
static const component_type_t execvp_params[2] = {
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t execvp_def = {
  "execvp",
  reinterpret_cast<void*>(&execvpFast),
  execvpSlow,
  COMPONENT_TYPE_I32,
  2,
  execvp_params,
  true
};

static void readlinkSlow(component_args_t* args) {
  size_t v0_len = 0;
  const char* v0 = g_component->arg_string(args, 0, &v0_len);
  char* v1 = reinterpret_cast<char*>(g_component->arg_pointer(args, 1));
  uint32_t v2 = static_cast<uint32_t>(g_component->arg_u32(args, 2));
  uint32_t rc = readlink(v0, v1, v2);
  g_component->return_u32(args, static_cast<uint32_t>(rc));
}

static uint32_t readlinkFast(void* p, component_fast_string* const p0, uint64_t* p1, uint32_t p2) {
  component_fast_string* const v0 = p0;
  char* v1 = reinterpret_cast<char*>(p1);
  uint32_t v2 = p2;
  return readlink(v0->data, v1, v2);
}
static const component_type_t readlink_params[3] = {
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_BUFFER,
  COMPONENT_TYPE_U32
};
static const component_fast_call_def_t readlink_def = {
  "readlink",
  reinterpret_cast<void*>(&readlinkFast),
  readlinkSlow,
  COMPONENT_TYPE_U32,
  3,
  readlink_params,
  true
};

static void sysconfSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  uint32_t rc = sysconf(v0);
  g_component->return_u32(args, static_cast<uint32_t>(rc));
}

static uint32_t sysconfFast(void* p, int32_t p0) {
  int32_t v0 = p0;
  return sysconf(v0);
}
static const component_type_t sysconf_params[1] = {
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t sysconf_def = {
  "sysconf",
  reinterpret_cast<void*>(&sysconfFast),
  sysconfSlow,
  COMPONENT_TYPE_U32,
  1,
  sysconf_params,
  true
};

static void getrlimitSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  struct rlimit* v1 = reinterpret_cast<struct rlimit*>(g_component->arg_pointer(args, 1));
  int32_t rc = getrlimit(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t getrlimitFast(void* p, int32_t p0, uint64_t* p1) {
  int32_t v0 = p0;
  struct rlimit* v1 = reinterpret_cast<struct rlimit*>(p1);
  return getrlimit(v0, v1);
}
static const component_type_t getrlimit_params[2] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_U32ARRAY
};
static const component_fast_call_def_t getrlimit_def = {
  "getrlimit",
  reinterpret_cast<void*>(&getrlimitFast),
  getrlimitSlow,
  COMPONENT_TYPE_I32,
  2,
  getrlimit_params,
  true
};

static void setrlimitSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  const struct rlimit* v1 = reinterpret_cast<const struct rlimit*>(g_component->arg_pointer(args, 1));
  int32_t rc = setrlimit(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t setrlimitFast(void* p, int32_t p0, uint64_t* p1) {
  int32_t v0 = p0;
  const struct rlimit* v1 = reinterpret_cast<const struct rlimit*>(p1);
  return setrlimit(v0, v1);
}
static const component_type_t setrlimit_params[2] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_U32ARRAY
};
static const component_fast_call_def_t setrlimit_def = {
  "setrlimit",
  reinterpret_cast<void*>(&setrlimitFast),
  setrlimitSlow,
  COMPONENT_TYPE_I32,
  2,
  setrlimit_params,
  true
};

static void strerror_rSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  char* v1 = reinterpret_cast<char*>(g_component->arg_pointer(args, 1));
  uint32_t v2 = static_cast<uint32_t>(g_component->arg_u32(args, 2));
  int32_t rc = strerror_r(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t strerror_rFast(void* p, int32_t p0, uint64_t* p1, uint32_t p2) {
  int32_t v0 = p0;
  char* v1 = reinterpret_cast<char*>(p1);
  uint32_t v2 = p2;
  return strerror_r(v0, v1, v2);
}
static const component_type_t strerror_r_params[3] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_BUFFER,
  COMPONENT_TYPE_U32
};
static const component_fast_call_def_t strerror_r_def = {
  "strerror_r",
  reinterpret_cast<void*>(&strerror_rFast),
  strerror_rSlow,
  COMPONENT_TYPE_I32,
  3,
  strerror_r_params,
  true
};

static void timesSlow(component_args_t* args) {
  struct tms* v0 = reinterpret_cast<struct tms*>(g_component->arg_pointer(args, 0));
  int32_t rc = times(v0);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t timesFast(void* p, uint64_t* p0) {
  struct tms* v0 = reinterpret_cast<struct tms*>(p0);
  return times(v0);
}
static const component_type_t times_params[1] = {
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t times_def = {
  "times",
  reinterpret_cast<void*>(&timesFast),
  timesSlow,
  COMPONENT_TYPE_I32,
  1,
  times_params,
  true
};

static void getenvSlow(component_args_t* args) {
  size_t v0_len = 0;
  const char* v0 = g_component->arg_string(args, 0, &v0_len);
  char* rc = getenv(v0);
  g_component->return_pointer(args, (void*)(rc));
}

static void getenvFast(void* p, component_fast_string* const p0, uint64_t* p_ret) {
  component_fast_string* const v0 = p0;
  char* r = getenv(v0->data);

  p_ret[0] = (uint64_t)r;
}
static const component_type_t getenv_params[2] = {
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t getenv_def = {
  "getenv",
  reinterpret_cast<void*>(&getenvFast),
  getenvSlow,
  COMPONENT_TYPE_VOID,
  2,
  getenv_params,
  true
};

static void callocSlow(component_args_t* args) {
  uint32_t v0 = static_cast<uint32_t>(g_component->arg_u32(args, 0));
  uint32_t v1 = static_cast<uint32_t>(g_component->arg_u32(args, 1));
  void* rc = calloc(v0, v1);
  g_component->return_pointer(args, (void*)(rc));
}

static void callocFast(void* p, uint32_t p0, uint32_t p1, uint64_t* p_ret) {
  uint32_t v0 = p0;
  uint32_t v1 = p1;
  void* r = calloc(v0, v1);

  p_ret[0] = (uint64_t)r;
}
static const component_type_t calloc_params[3] = {
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t calloc_def = {
  "calloc",
  reinterpret_cast<void*>(&callocFast),
  callocSlow,
  COMPONENT_TYPE_VOID,
  3,
  calloc_params,
  true
};

static void freeSlow(component_args_t* args) {
  void* v0 = reinterpret_cast<void*>(g_component->arg_pointer(args, 0));
  free(v0);
  g_component->return_void(args);
}

static void freeFast(void* p, uint64_t* p0) {
  void* v0 = reinterpret_cast<void*>(p0);
  free(v0);
}
static const component_type_t free_params[1] = {
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t free_def = {
  "free",
  reinterpret_cast<void*>(&freeFast),
  freeSlow,
  COMPONENT_TYPE_VOID,
  1,
  free_params,
  true
};

#ifdef __linux__

static void sysinfoSlow(component_args_t* args) {
  struct sysinfo* v0 = reinterpret_cast<struct sysinfo*>(g_component->arg_pointer(args, 0));
  uint32_t rc = sysinfo(v0);
  g_component->return_u32(args, static_cast<uint32_t>(rc));
}

static uint32_t sysinfoFast(void* p, uint64_t* p0) {
  struct sysinfo* v0 = reinterpret_cast<struct sysinfo*>(p0);
  return sysinfo(v0);
}
static const component_type_t sysinfo_params[1] = {
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t sysinfo_def = {
  "sysinfo",
  reinterpret_cast<void*>(&sysinfoFast),
  sysinfoSlow,
  COMPONENT_TYPE_U32,
  1,
  sysinfo_params,
  true
};

static void get_avphys_pagesSlow(component_args_t* args) {

  uint32_t rc = get_avphys_pages();
  g_component->return_u32(args, static_cast<uint32_t>(rc));
}

static uint32_t get_avphys_pagesFast(void* p) {

  return get_avphys_pages();
}
static const component_fast_call_def_t get_avphys_pages_def = {
  "get_avphys_pages",
  reinterpret_cast<void*>(&get_avphys_pagesFast),
  get_avphys_pagesSlow,
  COMPONENT_TYPE_U32,
  0,
  nullptr,
  true
};

static void signalSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  sighandler_t v1 = reinterpret_cast<sighandler_t>(g_component->arg_pointer(args, 1));
  sighandler_t rc = signal(v0, v1);
  g_component->return_pointer(args, (void*)(rc));
}

static void signalFast(void* p, int32_t p0, uint64_t* p1, uint64_t* p_ret) {
  int32_t v0 = p0;
  sighandler_t v1 = reinterpret_cast<sighandler_t>(p1);
  sighandler_t r = signal(v0, v1);

  p_ret[0] = (uint64_t)r;
}
static const component_type_t signal_params[3] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t signal_def = {
  "signal",
  reinterpret_cast<void*>(&signalFast),
  signalSlow,
  COMPONENT_TYPE_VOID,
  3,
  signal_params,
  true
};

static void memfd_createSlow(component_args_t* args) {
  size_t v0_len = 0;
  const char* v0 = g_component->arg_string(args, 0, &v0_len);
  uint32_t v1 = static_cast<uint32_t>(g_component->arg_u32(args, 1));
  int32_t rc = memfd_create(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t memfd_createFast(void* p, component_fast_string* const p0, uint32_t p1) {
  component_fast_string* const v0 = p0;
  uint32_t v1 = p1;
  return memfd_create(v0->data, v1);
}
static const component_type_t memfd_create_params[2] = {
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_U32
};
static const component_fast_call_def_t memfd_create_def = {
  "memfd_create",
  reinterpret_cast<void*>(&memfd_createFast),
  memfd_createSlow,
  COMPONENT_TYPE_I32,
  2,
  memfd_create_params,
  true
};

static void pidfd_openSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  int32_t v1 = static_cast<int32_t>(g_component->arg_i32(args, 1));
  uint32_t v2 = static_cast<uint32_t>(g_component->arg_u32(args, 2));
  int32_t rc = syscall(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t pidfd_openFast(void* p, int32_t p0, int32_t p1, uint32_t p2) {
  int32_t v0 = p0;
  int32_t v1 = p1;
  uint32_t v2 = p2;
  return syscall(v0, v1, v2);
}
static const component_type_t pidfd_open_params[3] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_U32
};
static const component_fast_call_def_t pidfd_open_def = {
  "pidfd_open",
  reinterpret_cast<void*>(&pidfd_openFast),
  pidfd_openSlow,
  COMPONENT_TYPE_I32,
  3,
  pidfd_open_params,
  true
};

static void gettidSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  int32_t rc = syscall(v0);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t gettidFast(void* p, int32_t p0) {
  int32_t v0 = p0;
  return syscall(v0);
}
static const component_type_t gettid_params[1] = {
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t gettid_def = {
  "gettid",
  reinterpret_cast<void*>(&gettidFast),
  gettidSlow,
  COMPONENT_TYPE_I32,
  1,
  gettid_params,
  true
};

static void timerfd_createSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  int32_t v1 = static_cast<int32_t>(g_component->arg_i32(args, 1));
  int32_t rc = timerfd_create(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t timerfd_createFast(void* p, int32_t p0, int32_t p1) {
  int32_t v0 = p0;
  int32_t v1 = p1;
  return timerfd_create(v0, v1);
}
static const component_type_t timerfd_create_params[2] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t timerfd_create_def = {
  "timerfd_create",
  reinterpret_cast<void*>(&timerfd_createFast),
  timerfd_createSlow,
  COMPONENT_TYPE_I32,
  2,
  timerfd_create_params,
  true
};

static void timerfd_settimeSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  int32_t v1 = static_cast<int32_t>(g_component->arg_i32(args, 1));
  const struct itimerspec* v2 = reinterpret_cast<const struct itimerspec*>(g_component->arg_pointer(args, 2));
  struct itimerspec* v3 = reinterpret_cast<struct itimerspec*>(g_component->arg_pointer(args, 3));
  int32_t rc = timerfd_settime(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t timerfd_settimeFast(void* p, int32_t p0, int32_t p1, uint64_t* p2, uint64_t* p3) {
  int32_t v0 = p0;
  int32_t v1 = p1;
  const struct itimerspec* v2 = reinterpret_cast<const struct itimerspec*>(p2);
  struct itimerspec* v3 = reinterpret_cast<struct itimerspec*>(p3);
  return timerfd_settime(v0, v1, v2, v3);
}
static const component_type_t timerfd_settime_params[4] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_BUFFER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t timerfd_settime_def = {
  "timerfd_settime",
  reinterpret_cast<void*>(&timerfd_settimeFast),
  timerfd_settimeSlow,
  COMPONENT_TYPE_I32,
  4,
  timerfd_settime_params,
  true
};

static void eventfdSlow(component_args_t* args) {
  uint32_t v0 = static_cast<uint32_t>(g_component->arg_u32(args, 0));
  int32_t v1 = static_cast<int32_t>(g_component->arg_i32(args, 1));
  int32_t rc = eventfd(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t eventfdFast(void* p, uint32_t p0, int32_t p1) {
  uint32_t v0 = p0;
  int32_t v1 = p1;
  return eventfd(v0, v1);
}
static const component_type_t eventfd_params[2] = {
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t eventfd_def = {
  "eventfd",
  reinterpret_cast<void*>(&eventfdFast),
  eventfdSlow,
  COMPONENT_TYPE_I32,
  2,
  eventfd_params,
  true
};

static void clock_gettimeSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  timespec* v1 = reinterpret_cast<timespec*>(g_component->arg_pointer(args, 1));
  int32_t rc = clock_gettime(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t clock_gettimeFast(void* p, int32_t p0, uint64_t* p1) {
  int32_t v0 = p0;
  timespec* v1 = reinterpret_cast<timespec*>(p1);
  return clock_gettime(v0, v1);
}
static const component_type_t clock_gettime_params[2] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t clock_gettime_def = {
  "clock_gettime",
  reinterpret_cast<void*>(&clock_gettimeFast),
  clock_gettimeSlow,
  COMPONENT_TYPE_I32,
  2,
  clock_gettime_params,
  true
};

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif


static int init_system(component_env_t* env, component_module_t* target, const component_api_t* component) {
  g_component = component;
  component_module_t* mod = component->create_module(env, "system");
  component->set_fast_method(mod, &mmap_def);
  component->set_fast_method(mod, &munmap_def);
  component->set_fast_method(mod, &getcwd_def);
  component->set_fast_method(mod, &mprotect_def);
  component->set_fast_method(mod, &memcpy_def);
  component->set_fast_method(mod, &memmove_def);
  component->set_fast_method(mod, &exit_def);
  component->set_fast_method(mod, &usleep_def);
  component->set_fast_method(mod, &getpid_def);
  component->set_fast_method(mod, &getrusage_def);
  component->set_fast_method(mod, &sleep_def);
  component->set_fast_method(mod, &fork_def);
  component->set_fast_method(mod, &kill_def);
  component->set_fast_method(mod, &waitpid_def);
  component->set_fast_method(mod, &execvp_def);
  component->set_fast_method(mod, &readlink_def);
  component->set_fast_method(mod, &sysconf_def);
  component->set_fast_method(mod, &getrlimit_def);
  component->set_fast_method(mod, &setrlimit_def);
  component->set_fast_method(mod, &strerror_r_def);
  component->set_fast_method(mod, &times_def);
  component->set_fast_method(mod, &getenv_def);
  component->set_fast_method(mod, &calloc_def);
  component->set_fast_method(mod, &free_def);

#ifdef __linux__
  component->set_fast_method(mod, &sysinfo_def);
  component->set_fast_method(mod, &get_avphys_pages_def);
  component->set_fast_method(mod, &signal_def);
  component->set_fast_method(mod, &memfd_create_def);
  component->set_fast_method(mod, &pidfd_open_def);
  component->set_fast_method(mod, &gettid_def);
  component->set_fast_method(mod, &timerfd_create_def);
  component->set_fast_method(mod, &timerfd_settime_def);
  component->set_fast_method(mod, &eventfd_def);
  component->set_fast_method(mod, &clock_gettime_def);

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif
  component->set_constant_i32(mod, "_SC_CLK_TCK", (int32_t)(_SC_CLK_TCK));
  component->set_constant_i32(mod, "_SC_NPROCESSORS_ONLN", (int32_t)(_SC_NPROCESSORS_ONLN));
  component->set_constant_i32(mod, "CLOCK_MONOTONIC", (int32_t)(CLOCK_MONOTONIC));
  component->set_constant_i32(mod, "CLOCK_MONOTONIC_RAW", (int32_t)(CLOCK_MONOTONIC_RAW));
  component->set_constant_i32(mod, "CLOCK_REALTIME", (int32_t)(CLOCK_REALTIME));

#ifdef __linux__
  component->set_constant_i32(mod, "EFD_NONBLOCK", (int32_t)(EFD_NONBLOCK));
  component->set_constant_i32(mod, "EFD_CLOEXEC", (int32_t)(EFD_CLOEXEC));
  component->set_constant_i32(mod, "EFD_SEMAPHORE", (int32_t)(EFD_SEMAPHORE));
  component->set_constant_i32(mod, "CLOCK_MONOTONIC_COARSE", (int32_t)(CLOCK_MONOTONIC_COARSE));
  component->set_constant_i32(mod, "CLOCK_BOOTTIME", (int32_t)(CLOCK_BOOTTIME));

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
  component->set_submodule(target, "system", mod);

  return 0;
}

COMPONENT_MODULE(system, init_system)


