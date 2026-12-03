// [Auto-generated bindings by awesome-os-component]




#include <snapshot.h>






#include "binding.h"

static const component_api_t* g_component = nullptr;


#ifdef __linux__

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif


static void createSlow(component_args_t* args) {
  size_t v0_len = 0;
  const char* v0 = g_component->arg_string(args, 0, &v0_len);
  uint32_t v1 = static_cast<uint32_t>(g_component->arg_u32(args, 1));
  const lo_snapshot_options_t* v2 = reinterpret_cast<const lo_snapshot_options_t*>(g_component->arg_pointer(args, 2));
  lo_snapshot_blob_t* v3 = reinterpret_cast<lo_snapshot_blob_t*>(g_component->arg_pointer(args, 3));
  int32_t rc = lo_snapshot_create(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t createFast(void* p, component_fast_string* const p0, uint32_t p1, uint64_t* p2, uint64_t* p3) {
  component_fast_string* const v0 = p0;
  uint32_t v1 = p1;
  const lo_snapshot_options_t* v2 = reinterpret_cast<const lo_snapshot_options_t*>(p2);
  lo_snapshot_blob_t* v3 = reinterpret_cast<lo_snapshot_blob_t*>(p3);
  return lo_snapshot_create(v0->data, v1, v2, v3);
}
static const component_type_t create_params[4] = {
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t create_def = {
  "create",
  reinterpret_cast<void*>(&createFast),
  createSlow,
  COMPONENT_TYPE_I32,
  4,
  create_params,
  true
};

static void create_from_fileSlow(component_args_t* args) {
  size_t v0_len = 0;
  const char* v0 = g_component->arg_string(args, 0, &v0_len);
  const lo_snapshot_options_t* v1 = reinterpret_cast<const lo_snapshot_options_t*>(g_component->arg_pointer(args, 1));
  lo_snapshot_blob_t* v2 = reinterpret_cast<lo_snapshot_blob_t*>(g_component->arg_pointer(args, 2));
  int32_t rc = lo_snapshot_create_from_file(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t create_from_fileFast(void* p, component_fast_string* const p0, uint64_t* p1, uint64_t* p2) {
  component_fast_string* const v0 = p0;
  const lo_snapshot_options_t* v1 = reinterpret_cast<const lo_snapshot_options_t*>(p1);
  lo_snapshot_blob_t* v2 = reinterpret_cast<lo_snapshot_blob_t*>(p2);
  return lo_snapshot_create_from_file(v0->data, v1, v2);
}
static const component_type_t create_from_file_params[3] = {
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t create_from_file_def = {
  "create_from_file",
  reinterpret_cast<void*>(&create_from_fileFast),
  create_from_fileSlow,
  COMPONENT_TYPE_I32,
  3,
  create_from_file_params,
  true
};

static void capture_hotSlow(component_args_t* args) {
  size_t v0_len = 0;
  const char* v0 = g_component->arg_string(args, 0, &v0_len);
  const void* v1 = reinterpret_cast<const void*>(g_component->arg_pointer(args, 1));
  lo_snapshot_blob_t* v2 = reinterpret_cast<lo_snapshot_blob_t*>(g_component->arg_pointer(args, 2));
  int32_t rc = lo_snapshot_capture_hot(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t capture_hotFast(void* p, component_fast_string* const p0, uint64_t* p1, uint64_t* p2) {
  component_fast_string* const v0 = p0;
  const void* v1 = reinterpret_cast<const void*>(p1);
  lo_snapshot_blob_t* v2 = reinterpret_cast<lo_snapshot_blob_t*>(p2);
  return lo_snapshot_capture_hot(v0->data, v1, v2);
}
static const component_type_t capture_hot_params[3] = {
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t capture_hot_def = {
  "capture_hot",
  reinterpret_cast<void*>(&capture_hotFast),
  capture_hotSlow,
  COMPONENT_TYPE_I32,
  3,
  capture_hot_params,
  true
};

static void save_fileSlow(component_args_t* args) {
  const lo_snapshot_blob_t* v0 = reinterpret_cast<const lo_snapshot_blob_t*>(g_component->arg_pointer(args, 0));
  size_t v1_len = 0;
  const char* v1 = g_component->arg_string(args, 1, &v1_len);
  int32_t rc = lo_snapshot_save_file(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t save_fileFast(void* p, uint64_t* p0, component_fast_string* const p1) {
  const lo_snapshot_blob_t* v0 = reinterpret_cast<const lo_snapshot_blob_t*>(p0);
  component_fast_string* const v1 = p1;
  return lo_snapshot_save_file(v0, v1->data);
}
static const component_type_t save_file_params[2] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_STRING
};
static const component_fast_call_def_t save_file_def = {
  "save_file",
  reinterpret_cast<void*>(&save_fileFast),
  save_fileSlow,
  COMPONENT_TYPE_I32,
  2,
  save_file_params,
  true
};

static void load_fileSlow(component_args_t* args) {
  size_t v0_len = 0;
  const char* v0 = g_component->arg_string(args, 0, &v0_len);
  lo_snapshot_blob_t* v1 = reinterpret_cast<lo_snapshot_blob_t*>(g_component->arg_pointer(args, 1));
  int32_t rc = lo_snapshot_load_file(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t load_fileFast(void* p, component_fast_string* const p0, uint64_t* p1) {
  component_fast_string* const v0 = p0;
  lo_snapshot_blob_t* v1 = reinterpret_cast<lo_snapshot_blob_t*>(p1);
  return lo_snapshot_load_file(v0->data, v1);
}
static const component_type_t load_file_params[2] = {
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t load_file_def = {
  "load_file",
  reinterpret_cast<void*>(&load_fileFast),
  load_fileSlow,
  COMPONENT_TYPE_I32,
  2,
  load_file_params,
  true
};

static void freeSlow(component_args_t* args) {
  lo_snapshot_blob_t* v0 = reinterpret_cast<lo_snapshot_blob_t*>(g_component->arg_pointer(args, 0));
  lo_snapshot_free(v0);
  g_component->return_void(args);
}

static void freeFast(void* p, uint64_t* p0) {
  lo_snapshot_blob_t* v0 = reinterpret_cast<lo_snapshot_blob_t*>(p0);
  lo_snapshot_free(v0);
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

static void is_validSlow(component_args_t* args) {
  const lo_snapshot_blob_t* v0 = reinterpret_cast<const lo_snapshot_blob_t*>(g_component->arg_pointer(args, 0));
  int32_t rc = lo_snapshot_is_valid(v0);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t is_validFast(void* p, uint64_t* p0) {
  const lo_snapshot_blob_t* v0 = reinterpret_cast<const lo_snapshot_blob_t*>(p0);
  return lo_snapshot_is_valid(v0);
}
static const component_type_t is_valid_params[1] = {
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t is_valid_def = {
  "is_valid",
  reinterpret_cast<void*>(&is_validFast),
  is_validSlow,
  COMPONENT_TYPE_I32,
  1,
  is_valid_params,
  true
};

static void hashSlow(component_args_t* args) {
  const void* v0 = reinterpret_cast<const void*>(g_component->arg_pointer(args, 0));
  uint32_t v1 = static_cast<uint32_t>(g_component->arg_u32(args, 1));
  uint64_t rc = lo_snapshot_hash(v0, v1);
  g_component->return_u64(args, static_cast<uint64_t>(rc));
}

static void hashFast(void* p, uint64_t* p0, uint32_t p1, uint64_t* p_ret) {
  const void* v0 = reinterpret_cast<const void*>(p0);
  uint32_t v1 = p1;
  uint64_t r = lo_snapshot_hash(v0, v1);

  p_ret[0] = (uint64_t)r;
}
static const component_type_t hash_params[3] = {
  COMPONENT_TYPE_BUFFER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t hash_def = {
  "hash",
  reinterpret_cast<void*>(&hashFast),
  hashSlow,
  COMPONENT_TYPE_VOID,
  3,
  hash_params,
  true
};

#ifdef __linux__

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif


static int init_snapshot(component_env_t* env, component_module_t* target, const component_api_t* component) {
  g_component = component;
  component_module_t* mod = component->create_module(env, "snapshot");
  component->set_fast_method(mod, &create_def);
  component->set_fast_method(mod, &create_from_file_def);
  component->set_fast_method(mod, &capture_hot_def);
  component->set_fast_method(mod, &save_file_def);
  component->set_fast_method(mod, &load_file_def);
  component->set_fast_method(mod, &free_def);
  component->set_fast_method(mod, &is_valid_def);
  component->set_fast_method(mod, &hash_def);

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
  component->set_submodule(target, "snapshot", mod);

  return 0;
}

COMPONENT_MODULE(snapshot, init_snapshot)


