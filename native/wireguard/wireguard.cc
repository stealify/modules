// [Auto-generated bindings by awesome-os-component]










#include "binding.h"

static const component_api_t* g_component = nullptr;


#ifdef __cplusplus
extern "C"
    {
#endif
#include <wireguard.h>
#ifdef __cplusplus
    }
#endif

#ifdef __linux__

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif


static void setSlow(component_args_t* args) {
  wg_device* v0 = reinterpret_cast<wg_device*>(g_component->arg_pointer(args, 0));
  int32_t rc = wg_set_device(v0);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t setFast(void* p, uint64_t* p0) {
  wg_device* v0 = reinterpret_cast<wg_device*>(p0);
  return wg_set_device(v0);
}
static const component_type_t set_params[1] = {
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t set_def = {
  "set",
  reinterpret_cast<void*>(&setFast),
  setSlow,
  COMPONENT_TYPE_I32,
  1,
  set_params,
  true
};

static void getSlow(component_args_t* args) {
  wg_device** v0 = reinterpret_cast<wg_device**>(g_component->arg_pointer(args, 0));
  size_t v1_len = 0;
  const char* v1 = g_component->arg_string(args, 1, &v1_len);
  int32_t rc = wg_get_device(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t getFast(void* p, uint64_t* p0, component_fast_string* const p1) {
  wg_device** v0 = reinterpret_cast<wg_device**>(p0);
  component_fast_string* const v1 = p1;
  return wg_get_device(v0, v1->data);
}
static const component_type_t get_params[2] = {
  COMPONENT_TYPE_U32ARRAY,
  COMPONENT_TYPE_STRING
};
static const component_fast_call_def_t get_def = {
  "get",
  reinterpret_cast<void*>(&getFast),
  getSlow,
  COMPONENT_TYPE_I32,
  2,
  get_params,
  true
};

static void addSlow(component_args_t* args) {
  size_t v0_len = 0;
  const char* v0 = g_component->arg_string(args, 0, &v0_len);
  int32_t rc = wg_add_device(v0);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t addFast(void* p, component_fast_string* const p0) {
  component_fast_string* const v0 = p0;
  return wg_add_device(v0->data);
}
static const component_type_t add_params[1] = {
  COMPONENT_TYPE_STRING
};
static const component_fast_call_def_t add_def = {
  "add",
  reinterpret_cast<void*>(&addFast),
  addSlow,
  COMPONENT_TYPE_I32,
  1,
  add_params,
  true
};

static void deleteSlow(component_args_t* args) {
  size_t v0_len = 0;
  const char* v0 = g_component->arg_string(args, 0, &v0_len);
  int32_t rc = wg_del_device(v0);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t deleteFast(void* p, component_fast_string* const p0) {
  component_fast_string* const v0 = p0;
  return wg_del_device(v0->data);
}
static const component_type_t delete_params[1] = {
  COMPONENT_TYPE_STRING
};
static const component_fast_call_def_t delete_def = {
  "delete",
  reinterpret_cast<void*>(&deleteFast),
  deleteSlow,
  COMPONENT_TYPE_I32,
  1,
  delete_params,
  true
};

static void freeSlow(component_args_t* args) {
  wg_device* v0 = reinterpret_cast<wg_device*>(g_component->arg_pointer(args, 0));
  wg_free_device(v0);
  g_component->return_void(args);
}

static void freeFast(void* p, uint64_t* p0) {
  wg_device* v0 = reinterpret_cast<wg_device*>(p0);
  wg_free_device(v0);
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

static void listSlow(component_args_t* args) {

  const char* rc = wg_list_device_names();
  g_component->return_pointer(args, (void*)(rc));
}

static void listFast(void* p, uint64_t* p_ret) {

  const char* r = wg_list_device_names();

  p_ret[0] = (uint64_t)r;
}
static const component_type_t list_params[1] = {
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t list_def = {
  "list",
  reinterpret_cast<void*>(&listFast),
  listSlow,
  COMPONENT_TYPE_VOID,
  1,
  list_params,
  true
};

static void keytobase64Slow(component_args_t* args) {
  wg_key_b64_string* v0 = reinterpret_cast<wg_key_b64_string*>(g_component->arg_pointer(args, 0));
  const wg_key* v1 = reinterpret_cast<const wg_key*>(g_component->arg_pointer(args, 1));
  wg_key_to_base64(*v0, *v1);
  g_component->return_void(args);
}

static void keytobase64Fast(void* p, uint64_t* p0, uint64_t* p1) {
  wg_key_b64_string* v0 = reinterpret_cast<wg_key_b64_string*>(p0);
  const wg_key* v1 = reinterpret_cast<const wg_key*>(p1);
  wg_key_to_base64(*v0, *v1);
}
static const component_type_t keytobase64_params[2] = {
  COMPONENT_TYPE_BUFFER,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t keytobase64_def = {
  "keytobase64",
  reinterpret_cast<void*>(&keytobase64Fast),
  keytobase64Slow,
  COMPONENT_TYPE_VOID,
  2,
  keytobase64_params,
  true
};

static void keyfrombase64Slow(component_args_t* args) {
  wg_key* v0 = reinterpret_cast<wg_key*>(g_component->arg_pointer(args, 0));
  const wg_key_b64_string* v1 = reinterpret_cast<const wg_key_b64_string*>(g_component->arg_pointer(args, 1));
  int32_t rc = wg_key_from_base64(*v0, *v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t keyfrombase64Fast(void* p, uint64_t* p0, uint64_t* p1) {
  wg_key* v0 = reinterpret_cast<wg_key*>(p0);
  const wg_key_b64_string* v1 = reinterpret_cast<const wg_key_b64_string*>(p1);
  return wg_key_from_base64(*v0, *v1);
}
static const component_type_t keyfrombase64_params[2] = {
  COMPONENT_TYPE_BUFFER,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t keyfrombase64_def = {
  "keyfrombase64",
  reinterpret_cast<void*>(&keyfrombase64Fast),
  keyfrombase64Slow,
  COMPONENT_TYPE_I32,
  2,
  keyfrombase64_params,
  true
};

static void genpubKeySlow(component_args_t* args) {
  wg_key* v0 = reinterpret_cast<wg_key*>(g_component->arg_pointer(args, 0));
  const wg_key* v1 = reinterpret_cast<const wg_key*>(g_component->arg_pointer(args, 1));
  wg_generate_public_key(*v0, *v1);
  g_component->return_void(args);
}

static void genpubKeyFast(void* p, uint64_t* p0, uint64_t* p1) {
  wg_key* v0 = reinterpret_cast<wg_key*>(p0);
  const wg_key* v1 = reinterpret_cast<const wg_key*>(p1);
  wg_generate_public_key(*v0, *v1);
}
static const component_type_t genpubKey_params[2] = {
  COMPONENT_TYPE_BUFFER,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t genpubKey_def = {
  "genpubKey",
  reinterpret_cast<void*>(&genpubKeyFast),
  genpubKeySlow,
  COMPONENT_TYPE_VOID,
  2,
  genpubKey_params,
  true
};

static void genprivKeySlow(component_args_t* args) {
  wg_key* v0 = reinterpret_cast<wg_key*>(g_component->arg_pointer(args, 0));
  wg_generate_private_key(*v0);
  g_component->return_void(args);
}

static void genprivKeyFast(void* p, uint64_t* p0) {
  wg_key* v0 = reinterpret_cast<wg_key*>(p0);
  wg_generate_private_key(*v0);
}
static const component_type_t genprivKey_params[1] = {
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t genprivKey_def = {
  "genprivKey",
  reinterpret_cast<void*>(&genprivKeyFast),
  genprivKeySlow,
  COMPONENT_TYPE_VOID,
  1,
  genprivKey_params,
  true
};

static void genpresharedKeySlow(component_args_t* args) {
  wg_key* v0 = reinterpret_cast<wg_key*>(g_component->arg_pointer(args, 0));
  wg_generate_preshared_key(*v0);
  g_component->return_void(args);
}

static void genpresharedKeyFast(void* p, uint64_t* p0) {
  wg_key* v0 = reinterpret_cast<wg_key*>(p0);
  wg_generate_preshared_key(*v0);
}
static const component_type_t genpresharedKey_params[1] = {
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t genpresharedKey_def = {
  "genpresharedKey",
  reinterpret_cast<void*>(&genpresharedKeyFast),
  genpresharedKeySlow,
  COMPONENT_TYPE_VOID,
  1,
  genpresharedKey_params,
  true
};

#ifdef __linux__

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif


static int init_wireguard(component_env_t* env, component_module_t* target, const component_api_t* component) {
  g_component = component;
  component_module_t* mod = component->create_module(env, "wireguard");
  component->set_fast_method(mod, &set_def);
  component->set_fast_method(mod, &get_def);
  component->set_fast_method(mod, &add_def);
  component->set_fast_method(mod, &delete_def);
  component->set_fast_method(mod, &free_def);
  component->set_fast_method(mod, &list_def);
  component->set_fast_method(mod, &keytobase64_def);
  component->set_fast_method(mod, &keyfrombase64_def);
  component->set_fast_method(mod, &genpubKey_def);
  component->set_fast_method(mod, &genprivKey_def);
  component->set_fast_method(mod, &genpresharedKey_def);

#ifdef __linux__

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif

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
  component->set_submodule(target, "wireguard", mod);

  return 0;
}

COMPONENT_MODULE(wireguard, init_wireguard)


