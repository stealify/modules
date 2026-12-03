// [Auto-generated bindings by awesome-os-component]




#include <sys/epoll.h>

#include <unistd.h>

#include <sys/prctl.h>

#include <errno.h>






#include "binding.h"

static const component_api_t* g_component = nullptr;


#ifdef __linux__
#ifndef __GLIBC__
#include <sys/syscall.h>

static int epoll_pwait2(int epfd, struct epoll_event *events, int maxevents,
    const struct timespec *timeout, const sigset_t *sigmask) {
  return syscall(SYS_epoll_pwait2, epfd, events, maxevents, timeout, sigmask, sizeof(sigset_t));
}
#endif
#endif

#ifdef __linux__

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif


static void createSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  int32_t rc = epoll_create1(v0);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t createFast(void* p, int32_t p0) {
  int32_t v0 = p0;
  return epoll_create1(v0);
}
static const component_type_t create_params[1] = {
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t create_def = {
  "create",
  reinterpret_cast<void*>(&createFast),
  createSlow,
  COMPONENT_TYPE_I32,
  1,
  create_params,
  true
};

static void modifySlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  int32_t v1 = static_cast<int32_t>(g_component->arg_i32(args, 1));
  int32_t v2 = static_cast<int32_t>(g_component->arg_i32(args, 2));
  struct epoll_event * v3 = reinterpret_cast<struct epoll_event *>(g_component->arg_pointer(args, 3));
  int32_t rc = epoll_ctl(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t modifyFast(void* p, int32_t p0, int32_t p1, int32_t p2, uint64_t* p3) {
  int32_t v0 = p0;
  int32_t v1 = p1;
  int32_t v2 = p2;
  struct epoll_event * v3 = reinterpret_cast<struct epoll_event *>(p3);
  return epoll_ctl(v0, v1, v2, v3);
}
static const component_type_t modify_params[4] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t modify_def = {
  "modify",
  reinterpret_cast<void*>(&modifyFast),
  modifySlow,
  COMPONENT_TYPE_I32,
  4,
  modify_params,
  true
};

static void waitSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  struct epoll_event * v1 = reinterpret_cast<struct epoll_event *>(g_component->arg_pointer(args, 1));
  int32_t v2 = static_cast<int32_t>(g_component->arg_i32(args, 2));
  int32_t v3 = static_cast<int32_t>(g_component->arg_i32(args, 3));
  int32_t rc = epoll_wait(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t waitFast(void* p, int32_t p0, uint64_t* p1, int32_t p2, int32_t p3) {
  int32_t v0 = p0;
  struct epoll_event * v1 = reinterpret_cast<struct epoll_event *>(p1);
  int32_t v2 = p2;
  int32_t v3 = p3;
  return epoll_wait(v0, v1, v2, v3);
}
static const component_type_t wait_params[4] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_BUFFER,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t wait_def = {
  "wait",
  reinterpret_cast<void*>(&waitFast),
  waitSlow,
  COMPONENT_TYPE_I32,
  4,
  wait_params,
  true
};

static void pwaitSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  struct epoll_event * v1 = reinterpret_cast<struct epoll_event *>(g_component->arg_pointer(args, 1));
  int32_t v2 = static_cast<int32_t>(g_component->arg_i32(args, 2));
  int32_t v3 = static_cast<int32_t>(g_component->arg_i32(args, 3));
  const sigset_t* v4 = reinterpret_cast<const sigset_t*>(g_component->arg_pointer(args, 4));
  int32_t rc = epoll_pwait(v0, v1, v2, v3, v4);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t pwaitFast(void* p, int32_t p0, uint64_t* p1, int32_t p2, int32_t p3, uint64_t* p4) {
  int32_t v0 = p0;
  struct epoll_event * v1 = reinterpret_cast<struct epoll_event *>(p1);
  int32_t v2 = p2;
  int32_t v3 = p3;
  const sigset_t* v4 = reinterpret_cast<const sigset_t*>(p4);
  return epoll_pwait(v0, v1, v2, v3, v4);
}
static const component_type_t pwait_params[5] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_BUFFER,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t pwait_def = {
  "pwait",
  reinterpret_cast<void*>(&pwaitFast),
  pwaitSlow,
  COMPONENT_TYPE_I32,
  5,
  pwait_params,
  true
};

static void pwait2Slow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  struct epoll_event * v1 = reinterpret_cast<struct epoll_event *>(g_component->arg_pointer(args, 1));
  int32_t v2 = static_cast<int32_t>(g_component->arg_i32(args, 2));
  const struct timespec * v3 = reinterpret_cast<const struct timespec *>(g_component->arg_pointer(args, 3));
  const sigset_t* v4 = reinterpret_cast<const sigset_t*>(g_component->arg_pointer(args, 4));
  int32_t rc = epoll_pwait2(v0, v1, v2, v3, v4);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t pwait2Fast(void* p, int32_t p0, uint64_t* p1, int32_t p2, uint64_t* p3, uint64_t* p4) {
  int32_t v0 = p0;
  struct epoll_event * v1 = reinterpret_cast<struct epoll_event *>(p1);
  int32_t v2 = p2;
  const struct timespec * v3 = reinterpret_cast<const struct timespec *>(p3);
  const sigset_t* v4 = reinterpret_cast<const sigset_t*>(p4);
  return epoll_pwait2(v0, v1, v2, v3, v4);
}
static const component_type_t pwait2_params[5] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t pwait2_def = {
  "pwait2",
  reinterpret_cast<void*>(&pwait2Fast),
  pwait2Slow,
  COMPONENT_TYPE_I32,
  5,
  pwait2_params,
  true
};

static void closeSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  int32_t rc = close(v0);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t closeFast(void* p, int32_t p0) {
  int32_t v0 = p0;
  return close(v0);
}
static const component_type_t close_params[1] = {
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t close_def = {
  "close",
  reinterpret_cast<void*>(&closeFast),
  closeSlow,
  COMPONENT_TYPE_I32,
  1,
  close_params,
  true
};

static void prctlSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  uint32_t v1 = static_cast<uint32_t>(g_component->arg_u32(args, 1));
  int32_t rc = prctl(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t prctlFast(void* p, int32_t p0, uint32_t p1) {
  int32_t v0 = p0;
  uint32_t v1 = p1;
  return prctl(v0, v1);
}
static const component_type_t prctl_params[2] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_U32
};
static const component_fast_call_def_t prctl_def = {
  "prctl",
  reinterpret_cast<void*>(&prctlFast),
  prctlSlow,
  COMPONENT_TYPE_I32,
  2,
  prctl_params,
  true
};

#ifdef __linux__

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif


static int init_platform_linux_epoll(component_env_t* env, component_module_t* target, const component_api_t* component) {
  g_component = component;
  component_module_t* mod = component->create_module(env, "platform_linux_epoll");
  component->set_fast_method(mod, &create_def);
  component->set_fast_method(mod, &modify_def);
  component->set_fast_method(mod, &wait_def);
  component->set_fast_method(mod, &pwait_def);
  component->set_fast_method(mod, &pwait2_def);
  component->set_fast_method(mod, &close_def);
  component->set_fast_method(mod, &prctl_def);

#ifdef __linux__

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif
  component->set_constant_i32(mod, "EPOLLIN", (int32_t)(EPOLLIN));
  component->set_constant_i32(mod, "EPOLLOUT", (int32_t)(EPOLLOUT));
  component->set_constant_i32(mod, "EPOLLERR", (int32_t)(EPOLLERR));
  component->set_constant_i32(mod, "EPOLLHUP", (int32_t)(EPOLLHUP));
  component->set_constant_i32(mod, "EPOLL_CLOEXEC", (int32_t)(EPOLL_CLOEXEC));
  component->set_constant_i32(mod, "EPOLLEXCLUSIVE", (int32_t)(EPOLLEXCLUSIVE));
  component->set_constant_i32(mod, "EPOLLWAKEUP", (int32_t)(EPOLLWAKEUP));
  component->set_constant_i32(mod, "EPOLLONESHOT", (int32_t)(EPOLLONESHOT));
  component->set_constant_i32(mod, "EPOLLET", (int32_t)(EPOLLET));
  component->set_constant_i32(mod, "EPOLL_CTL_ADD", (int32_t)(EPOLL_CTL_ADD));
  component->set_constant_i32(mod, "EPOLL_CTL_DEL", (int32_t)(EPOLL_CTL_DEL));
  component->set_constant_i32(mod, "EPOLL_CTL_MOD", (int32_t)(EPOLL_CTL_MOD));
  component->set_constant_i32(mod, "EAGAIN", (int32_t)(EAGAIN));
  component->set_constant_i32(mod, "PR_SET_TIMERSLACK", (int32_t)(PR_SET_TIMERSLACK));

#ifdef __linux__

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif



#ifdef __MACH__
  component->set_constant_u32(mod, "struct_epoll_event_size", static_cast<uint32_t>(sizeof(epoll_event)));

#endif
#ifdef __linux__
  component->set_constant_u32(mod, "struct_epoll_event_size", static_cast<uint32_t>(sizeof(epoll_event)));

#endif
#ifdef _WIN64
  component->set_constant_u32(mod, "struct_epoll_event_size", static_cast<uint32_t>(sizeof(epoll_event)));

#endif
  component->set_submodule(target, "platform_linux_epoll", mod);

  return 0;
}

COMPONENT_MODULE(platform_linux_epoll, init_platform_linux_epoll)


