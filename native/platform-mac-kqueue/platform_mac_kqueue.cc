// [Auto-generated bindings by awesome-os-component]




#include <sys/event.h>

#include <sys/types.h>

#include <sys/time.h>






#include "binding.h"

static const component_api_t* g_component = nullptr;


#ifdef __linux__

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif


static void kqueueSlow(component_args_t* args) {

  int32_t rc = kqueue();
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t kqueueFast(void* p) {

  return kqueue();
}
static const component_fast_call_def_t kqueue_def = {
  "kqueue",
  reinterpret_cast<void*>(&kqueueFast),
  kqueueSlow,
  COMPONENT_TYPE_I32,
  0,
  nullptr,
  true
};

static void keventSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  const struct kevent * v1 = reinterpret_cast<const struct kevent *>(g_component->arg_pointer(args, 1));
  int32_t v2 = static_cast<int32_t>(g_component->arg_i32(args, 2));
  struct kevent * v3 = reinterpret_cast<struct kevent *>(g_component->arg_pointer(args, 3));
  int32_t v4 = static_cast<int32_t>(g_component->arg_i32(args, 4));
  const struct timespec * v5 = reinterpret_cast<const struct timespec *>(g_component->arg_pointer(args, 5));
  int32_t rc = kevent(v0, v1, v2, v3, v4, v5);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t keventFast(void* p, int32_t p0, uint64_t* p1, int32_t p2, uint64_t* p3, int32_t p4, uint64_t* p5) {
  int32_t v0 = p0;
  const struct kevent * v1 = reinterpret_cast<const struct kevent *>(p1);
  int32_t v2 = p2;
  struct kevent * v3 = reinterpret_cast<struct kevent *>(p3);
  int32_t v4 = p4;
  const struct timespec * v5 = reinterpret_cast<const struct timespec *>(p5);
  return kevent(v0, v1, v2, v3, v4, v5);
}
static const component_type_t kevent_params[6] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t kevent_def = {
  "kevent",
  reinterpret_cast<void*>(&keventFast),
  keventSlow,
  COMPONENT_TYPE_I32,
  6,
  kevent_params,
  true
};

static void kevent64Slow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  const struct kevent64_s * v1 = reinterpret_cast<const struct kevent64_s *>(g_component->arg_pointer(args, 1));
  int32_t v2 = static_cast<int32_t>(g_component->arg_i32(args, 2));
  struct kevent64_s * v3 = reinterpret_cast<struct kevent64_s *>(g_component->arg_pointer(args, 3));
  int32_t v4 = static_cast<int32_t>(g_component->arg_i32(args, 4));
  uint32_t v5 = static_cast<uint32_t>(g_component->arg_u32(args, 5));
  const struct timespec * v6 = reinterpret_cast<const struct timespec *>(g_component->arg_pointer(args, 6));
  int32_t rc = kevent64(v0, v1, v2, v3, v4, v5, v6);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t kevent64Fast(void* p, int32_t p0, uint64_t* p1, int32_t p2, uint64_t* p3, int32_t p4, uint32_t p5, uint64_t* p6) {
  int32_t v0 = p0;
  const struct kevent64_s * v1 = reinterpret_cast<const struct kevent64_s *>(p1);
  int32_t v2 = p2;
  struct kevent64_s * v3 = reinterpret_cast<struct kevent64_s *>(p3);
  int32_t v4 = p4;
  uint32_t v5 = p5;
  const struct timespec * v6 = reinterpret_cast<const struct timespec *>(p6);
  return kevent64(v0, v1, v2, v3, v4, v5, v6);
}
static const component_type_t kevent64_params[7] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t kevent64_def = {
  "kevent64",
  reinterpret_cast<void*>(&kevent64Fast),
  kevent64Slow,
  COMPONENT_TYPE_I32,
  7,
  kevent64_params,
  true
};

#ifdef __linux__

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif


static int init_platform_mac_kqueue(component_env_t* env, component_module_t* target, const component_api_t* component) {
  g_component = component;
  component_module_t* mod = component->create_module(env, "platform_mac_kqueue");
  component->set_fast_method(mod, &kqueue_def);
  component->set_fast_method(mod, &kevent_def);
  component->set_fast_method(mod, &kevent64_def);

#ifdef __linux__

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif
  component->set_constant_i32(mod, "EVFILT_READ", (int32_t)(EVFILT_READ));
  component->set_constant_i32(mod, "EVFILT_EXCEPT", (int32_t)(EVFILT_EXCEPT));
  component->set_constant_i32(mod, "EVFILT_WRITE", (int32_t)(EVFILT_WRITE));
  component->set_constant_i32(mod, "EVFILT_VNODE", (int32_t)(EVFILT_VNODE));
  component->set_constant_i32(mod, "EVFILT_PROC", (int32_t)(EVFILT_PROC));
  component->set_constant_i32(mod, "EVFILT_SIGNAL", (int32_t)(EVFILT_SIGNAL));
  component->set_constant_i32(mod, "EVFILT_MACHPORT", (int32_t)(EVFILT_MACHPORT));
  component->set_constant_i32(mod, "EVFILT_TIMER", (int32_t)(EVFILT_TIMER));
  component->set_constant_i32(mod, "EV_ADD", (int32_t)(EV_ADD));
  component->set_constant_i32(mod, "EV_ENABLE", (int32_t)(EV_ENABLE));
  component->set_constant_i32(mod, "EV_DISABLE", (int32_t)(EV_DISABLE));
  component->set_constant_i32(mod, "EV_DELETE", (int32_t)(EV_DELETE));
  component->set_constant_i32(mod, "EV_RECEIPT", (int32_t)(EV_RECEIPT));
  component->set_constant_i32(mod, "EV_ONESHOT", (int32_t)(EV_ONESHOT));
  component->set_constant_i32(mod, "EV_CLEAR", (int32_t)(EV_CLEAR));
  component->set_constant_i32(mod, "EV_EOF", (int32_t)(EV_EOF));
  component->set_constant_i32(mod, "EV_OOBAND", (int32_t)(EV_OOBAND));
  component->set_constant_i32(mod, "EV_ERROR", (int32_t)(EV_ERROR));
  component->set_constant_i32(mod, "KEVENT_FLAG_IMMEDIATE", (int32_t)(KEVENT_FLAG_IMMEDIATE));
  component->set_constant_i32(mod, "KEVENT_FLAG_ERROR_EVENTS", (int32_t)(KEVENT_FLAG_ERROR_EVENTS));
  component->set_constant_i32(mod, "NOTE_DELETE", (int32_t)(NOTE_DELETE));
  component->set_constant_i32(mod, "NOTE_WRITE", (int32_t)(NOTE_WRITE));
  component->set_constant_i32(mod, "NOTE_EXTEND", (int32_t)(NOTE_EXTEND));
  component->set_constant_i32(mod, "NOTE_ATTRIB", (int32_t)(NOTE_ATTRIB));
  component->set_constant_i32(mod, "NOTE_LINK", (int32_t)(NOTE_LINK));
  component->set_constant_i32(mod, "NOTE_RENAME", (int32_t)(NOTE_RENAME));
  component->set_constant_i32(mod, "NOTE_REVOKE", (int32_t)(NOTE_REVOKE));
  component->set_constant_i32(mod, "NOTE_FUNLOCK", (int32_t)(NOTE_FUNLOCK));
  component->set_constant_i32(mod, "NOTE_LEASE_DOWNGRADE", (int32_t)(NOTE_LEASE_DOWNGRADE));
  component->set_constant_i32(mod, "NOTE_LEASE_RELEASE", (int32_t)(NOTE_LEASE_RELEASE));
  component->set_constant_i32(mod, "NOTE_EXIT", (int32_t)(NOTE_EXIT));
  component->set_constant_i32(mod, "NOTE_EXITSTATUS", (int32_t)(NOTE_EXITSTATUS));
  component->set_constant_i32(mod, "NOTE_FORK", (int32_t)(NOTE_FORK));
  component->set_constant_i32(mod, "NOTE_EXEC", (int32_t)(NOTE_EXEC));
  component->set_constant_i32(mod, "NOTE_SIGNAL", (int32_t)(NOTE_SIGNAL));
  component->set_constant_i32(mod, "NOTE_SECONDS", (int32_t)(NOTE_SECONDS));
  component->set_constant_i32(mod, "NOTE_USECONDS", (int32_t)(NOTE_USECONDS));
  component->set_constant_i32(mod, "NOTE_NSECONDS", (int32_t)(NOTE_NSECONDS));
  component->set_constant_i32(mod, "NOTE_MACHTIME", (int32_t)(NOTE_MACHTIME));
  component->set_constant_i32(mod, "NOTE_CRITICAL", (int32_t)(NOTE_CRITICAL));
  component->set_constant_i32(mod, "NOTE_BACKGROUND", (int32_t)(NOTE_BACKGROUND));
  component->set_constant_i32(mod, "NOTE_LEEWAY", (int32_t)(NOTE_LEEWAY));
  component->set_constant_i32(mod, "NOTE_ABSOLUTE", (int32_t)(NOTE_ABSOLUTE));
  component->set_constant_i32(mod, "NOTE_OOB", (int32_t)(NOTE_OOB));
  component->set_constant_i32(mod, "NOTE_LOWAT", (int32_t)(NOTE_LOWAT));

#ifdef __linux__

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif



#ifdef __MACH__
  component->set_constant_u32(mod, "struct_struct kevent_size", static_cast<uint32_t>(sizeof(struct kevent)));
  component->set_constant_u32(mod, "struct_kevent64_s_size", static_cast<uint32_t>(sizeof(kevent64_s)));
  component->set_constant_u32(mod, "struct_time_t_size", static_cast<uint32_t>(sizeof(time_t)));
  component->set_constant_u32(mod, "struct_timespec_size", static_cast<uint32_t>(sizeof(timespec)));

#endif
#ifdef __linux__
  component->set_constant_u32(mod, "struct_struct kevent_size", static_cast<uint32_t>(sizeof(struct kevent)));
  component->set_constant_u32(mod, "struct_kevent64_s_size", static_cast<uint32_t>(sizeof(kevent64_s)));
  component->set_constant_u32(mod, "struct_time_t_size", static_cast<uint32_t>(sizeof(time_t)));
  component->set_constant_u32(mod, "struct_timespec_size", static_cast<uint32_t>(sizeof(timespec)));

#endif
#ifdef _WIN64
  component->set_constant_u32(mod, "struct_struct kevent_size", static_cast<uint32_t>(sizeof(struct kevent)));
  component->set_constant_u32(mod, "struct_kevent64_s_size", static_cast<uint32_t>(sizeof(kevent64_s)));
  component->set_constant_u32(mod, "struct_time_t_size", static_cast<uint32_t>(sizeof(time_t)));
  component->set_constant_u32(mod, "struct_timespec_size", static_cast<uint32_t>(sizeof(timespec)));

#endif
  component->set_submodule(target, "platform_mac_kqueue", mod);

  return 0;
}

COMPONENT_MODULE(platform_mac_kqueue, init_platform_mac_kqueue)


