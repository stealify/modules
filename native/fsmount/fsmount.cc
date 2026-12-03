// [Auto-generated bindings by awesome-os-component]




#include <sys/mount.h>






#include "binding.h"

static const component_api_t* g_component = nullptr;


#ifdef __linux__

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif


static void mountSlow(component_args_t* args) {
  size_t v0_len = 0;
  const char* v0 = g_component->arg_string(args, 0, &v0_len);
  size_t v1_len = 0;
  const char* v1 = g_component->arg_string(args, 1, &v1_len);
  size_t v2_len = 0;
  const char* v2 = g_component->arg_string(args, 2, &v2_len);
  uint32_t v3 = static_cast<uint32_t>(g_component->arg_u32(args, 3));
  void* v4 = reinterpret_cast<void*>(g_component->arg_pointer(args, 4));
  int32_t rc = mount(v0, v1, v2, v3, v4);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t mountFast(void* p, component_fast_string* const p0, component_fast_string* const p1, component_fast_string* const p2, uint32_t p3, uint64_t* p4) {
  component_fast_string* const v0 = p0;
  component_fast_string* const v1 = p1;
  component_fast_string* const v2 = p2;
  uint32_t v3 = p3;
  void* v4 = reinterpret_cast<void*>(p4);
  return mount(v0->data, v1->data, v2->data, v3, v4);
}
static const component_type_t mount_params[5] = {
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t mount_def = {
  "mount",
  reinterpret_cast<void*>(&mountFast),
  mountSlow,
  COMPONENT_TYPE_I32,
  5,
  mount_params,
  true
};

static void umountSlow(component_args_t* args) {
  size_t v0_len = 0;
  const char* v0 = g_component->arg_string(args, 0, &v0_len);
  int32_t rc = umount(v0);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t umountFast(void* p, component_fast_string* const p0) {
  component_fast_string* const v0 = p0;
  return umount(v0->data);
}
static const component_type_t umount_params[1] = {
  COMPONENT_TYPE_STRING
};
static const component_fast_call_def_t umount_def = {
  "umount",
  reinterpret_cast<void*>(&umountFast),
  umountSlow,
  COMPONENT_TYPE_I32,
  1,
  umount_params,
  true
};

static void umount2Slow(component_args_t* args) {
  size_t v0_len = 0;
  const char* v0 = g_component->arg_string(args, 0, &v0_len);
  int32_t v1 = static_cast<int32_t>(g_component->arg_i32(args, 1));
  int32_t rc = umount2(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t umount2Fast(void* p, component_fast_string* const p0, int32_t p1) {
  component_fast_string* const v0 = p0;
  int32_t v1 = p1;
  return umount2(v0->data, v1);
}
static const component_type_t umount2_params[2] = {
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t umount2_def = {
  "umount2",
  reinterpret_cast<void*>(&umount2Fast),
  umount2Slow,
  COMPONENT_TYPE_I32,
  2,
  umount2_params,
  true
};

#ifdef __linux__

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif


static int init_fsmount(component_env_t* env, component_module_t* target, const component_api_t* component) {
  g_component = component;
  component_module_t* mod = component->create_module(env, "fsmount");
  component->set_fast_method(mod, &mount_def);
  component->set_fast_method(mod, &umount_def);
  component->set_fast_method(mod, &umount2_def);

#ifdef __linux__

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif
  component->set_constant_i32(mod, "MNT_FORCE", (int32_t)(MNT_FORCE));
  component->set_constant_i32(mod, "MNT_DETACH", (int32_t)(MNT_DETACH));
  component->set_constant_i32(mod, "MNT_EXPIRE", (int32_t)(MNT_EXPIRE));
  component->set_constant_i32(mod, "UMOUNT_NOFOLLOW", (int32_t)(UMOUNT_NOFOLLOW));
  component->set_constant_u32(mod, "MS_DIRSYNC", (uint32_t)(MS_DIRSYNC));
  component->set_constant_u32(mod, "MS_LAZYTIME", (uint32_t)(MS_LAZYTIME));
  component->set_constant_u32(mod, "MS_MANDLOCK", (uint32_t)(MS_MANDLOCK));
  component->set_constant_u32(mod, "MS_NOATIME", (uint32_t)(MS_NOATIME));
  component->set_constant_u32(mod, "MS_NODEV", (uint32_t)(MS_NODEV));
  component->set_constant_u32(mod, "MS_NODIRATIME", (uint32_t)(MS_NODIRATIME));
  component->set_constant_u32(mod, "MS_NOEXEC", (uint32_t)(MS_NOEXEC));
  component->set_constant_u32(mod, "MS_NOSUID", (uint32_t)(MS_NOSUID));
  component->set_constant_u32(mod, "MS_RDONLY", (uint32_t)(MS_RDONLY));
  component->set_constant_u32(mod, "MS_REC", (uint32_t)(MS_REC));
  component->set_constant_u32(mod, "MS_RELATIME", (uint32_t)(MS_RELATIME));
  component->set_constant_u32(mod, "MS_SILENT", (uint32_t)(MS_SILENT));
  component->set_constant_u32(mod, "MS_STRICTATIME", (uint32_t)(MS_STRICTATIME));
  component->set_constant_u32(mod, "MS_SYNCHRONOUS", (uint32_t)(MS_SYNCHRONOUS));
  component->set_constant_u32(mod, "MS_NOSYMFOLLOW", (uint32_t)(MS_NOSYMFOLLOW));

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
  component->set_submodule(target, "fsmount", mod);

  return 0;
}

COMPONENT_MODULE(fsmount, init_fsmount)


