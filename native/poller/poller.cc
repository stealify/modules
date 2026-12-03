// [Auto-generated bindings by awesome-os-component]




#include <b8g_poller.h>






#include "binding.h"

static const component_api_t* g_component = nullptr;


#ifdef __linux__

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif


static void createSlow(component_args_t* args) {
  uint32_t v0 = static_cast<uint32_t>(g_component->arg_u32(args, 0));
  void* rc = b8g_poller_create(v0);
  g_component->return_pointer(args, (void*)(rc));
}

static void createFast(void* p, uint32_t p0, uint64_t* p_ret) {
  uint32_t v0 = p0;
  void* r = b8g_poller_create(v0);

  p_ret[0] = (uint64_t)r;
}
static const component_type_t create_params[2] = {
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t create_def = {
  "create",
  reinterpret_cast<void*>(&createFast),
  createSlow,
  COMPONENT_TYPE_VOID,
  2,
  create_params,
  true
};

static void addSlow(component_args_t* args) {
  void* v0 = reinterpret_cast<void*>(g_component->arg_pointer(args, 0));
  void* v1 = reinterpret_cast<void*>(g_component->arg_pointer(args, 1));
  uint32_t v2 = static_cast<uint32_t>(g_component->arg_u32(args, 2));
  uint64_t v3 = static_cast<uint64_t>(g_component->arg_u64(args, 3));
  int32_t rc = b8g_poller_add(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t addFast(void* p, uint64_t* p0, uint64_t* p1, uint32_t p2, uint64_t p3) {
  void* v0 = reinterpret_cast<void*>(p0);
  void* v1 = reinterpret_cast<void*>(p1);
  uint32_t v2 = p2;
  uint64_t v3 = p3;
  return b8g_poller_add(v0, v1, v2, v3);
}
static const component_type_t add_params[4] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_U64
};
static const component_fast_call_def_t add_def = {
  "add",
  reinterpret_cast<void*>(&addFast),
  addSlow,
  COMPONENT_TYPE_I32,
  4,
  add_params,
  true
};

static void modifySlow(component_args_t* args) {
  void* v0 = reinterpret_cast<void*>(g_component->arg_pointer(args, 0));
  void* v1 = reinterpret_cast<void*>(g_component->arg_pointer(args, 1));
  uint32_t v2 = static_cast<uint32_t>(g_component->arg_u32(args, 2));
  uint64_t v3 = static_cast<uint64_t>(g_component->arg_u64(args, 3));
  int32_t rc = b8g_poller_modify(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t modifyFast(void* p, uint64_t* p0, uint64_t* p1, uint32_t p2, uint64_t p3) {
  void* v0 = reinterpret_cast<void*>(p0);
  void* v1 = reinterpret_cast<void*>(p1);
  uint32_t v2 = p2;
  uint64_t v3 = p3;
  return b8g_poller_modify(v0, v1, v2, v3);
}
static const component_type_t modify_params[4] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_U64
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

static void removeSlow(component_args_t* args) {
  void* v0 = reinterpret_cast<void*>(g_component->arg_pointer(args, 0));
  void* v1 = reinterpret_cast<void*>(g_component->arg_pointer(args, 1));
  int32_t rc = b8g_poller_remove(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t removeFast(void* p, uint64_t* p0, uint64_t* p1) {
  void* v0 = reinterpret_cast<void*>(p0);
  void* v1 = reinterpret_cast<void*>(p1);
  return b8g_poller_remove(v0, v1);
}
static const component_type_t remove_params[2] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t remove_def = {
  "remove",
  reinterpret_cast<void*>(&removeFast),
  removeSlow,
  COMPONENT_TYPE_I32,
  2,
  remove_params,
  true
};

static void waitSlow(component_args_t* args) {
  void* v0 = reinterpret_cast<void*>(g_component->arg_pointer(args, 0));
  b8g_event_record_t* v1 = reinterpret_cast<b8g_event_record_t*>(g_component->arg_pointer(args, 1));
  uint32_t v2 = static_cast<uint32_t>(g_component->arg_u32(args, 2));
  int32_t v3 = static_cast<int32_t>(g_component->arg_i32(args, 3));
  int32_t rc = b8g_poller_wait(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t waitFast(void* p, uint64_t* p0, uint64_t* p1, uint32_t p2, int32_t p3) {
  void* v0 = reinterpret_cast<void*>(p0);
  b8g_event_record_t* v1 = reinterpret_cast<b8g_event_record_t*>(p1);
  uint32_t v2 = p2;
  int32_t v3 = p3;
  return b8g_poller_wait(v0, v1, v2, v3);
}
static const component_type_t wait_params[4] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_BUFFER,
  COMPONENT_TYPE_U32,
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

static void postSlow(component_args_t* args) {
  void* v0 = reinterpret_cast<void*>(g_component->arg_pointer(args, 0));
  uint64_t v1 = static_cast<uint64_t>(g_component->arg_u64(args, 1));
  uint32_t v2 = static_cast<uint32_t>(g_component->arg_u32(args, 2));
  int32_t rc = b8g_poller_post(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t postFast(void* p, uint64_t* p0, uint64_t p1, uint32_t p2) {
  void* v0 = reinterpret_cast<void*>(p0);
  uint64_t v1 = p1;
  uint32_t v2 = p2;
  return b8g_poller_post(v0, v1, v2);
}
static const component_type_t post_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U64,
  COMPONENT_TYPE_U32
};
static const component_fast_call_def_t post_def = {
  "post",
  reinterpret_cast<void*>(&postFast),
  postSlow,
  COMPONENT_TYPE_I32,
  3,
  post_params,
  true
};

static void destroySlow(component_args_t* args) {
  void* v0 = reinterpret_cast<void*>(g_component->arg_pointer(args, 0));
  b8g_poller_destroy(v0);
  g_component->return_void(args);
}

static void destroyFast(void* p, uint64_t* p0) {
  void* v0 = reinterpret_cast<void*>(p0);
  b8g_poller_destroy(v0);
}
static const component_type_t destroy_params[1] = {
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t destroy_def = {
  "destroy",
  reinterpret_cast<void*>(&destroyFast),
  destroySlow,
  COMPONENT_TYPE_VOID,
  1,
  destroy_params,
  true
};

#ifdef __linux__

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif


static int init_poller(component_env_t* env, component_module_t* target, const component_api_t* component) {
  g_component = component;
  component_module_t* mod = component->create_module(env, "poller");
  component->set_fast_method(mod, &create_def);
  component->set_fast_method(mod, &add_def);
  component->set_fast_method(mod, &modify_def);
  component->set_fast_method(mod, &remove_def);
  component->set_fast_method(mod, &wait_def);
  component->set_fast_method(mod, &post_def);
  component->set_fast_method(mod, &destroy_def);

#ifdef __linux__

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif
  component->set_constant_i64(mod, "B8G_POLL_NONE", static_cast<int64_t>(0));
  component->set_constant_i64(mod, "B8G_POLL_READ", static_cast<int64_t>(1));
  component->set_constant_i64(mod, "B8G_POLL_WRITE", static_cast<int64_t>(2));
  component->set_constant_i64(mod, "B8G_POLL_ERROR", static_cast<int64_t>(4));
  component->set_constant_i64(mod, "B8G_POLL_HANGUP", static_cast<int64_t>(8));
  component->set_constant_i64(mod, "B8G_POLL_EDGE", static_cast<int64_t>(16));
  component->set_constant_i64(mod, "B8G_POLL_ONESHOT", static_cast<int64_t>(32));
  component->set_constant_i64(mod, "B8G_EVENT_RECORD_SIZE", static_cast<int64_t>(24));

#ifdef __linux__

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
  component->set_submodule(target, "poller", mod);

  return 0;
}

COMPONENT_MODULE(poller, init_poller)


