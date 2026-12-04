// [Auto-generated bindings by awesome-os-component]




#include <v8_snapshot.h>

#include <v8_diagnostics.h>

#include <v8_binding.h>






#if __has_include("b8g_abi.h")
#include "b8g_abi.h"
#elif __has_include("b8g-abi/b8g_abi.h")
#include "b8g-abi/b8g_abi.h"
#else
#include "binding.h"
#endif

static const component_api_t* g_component = nullptr;


#ifdef __linux__

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif


static void get_heap_statisticsSlow(component_args_t* args) {
  v8_heap_statistics_t* v0 = reinterpret_cast<v8_heap_statistics_t*>(g_component->arg_pointer(args, 0));
  int32_t rc = v8_get_heap_statistics(v0);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t get_heap_statisticsFast(void* p, uint64_t* p0) {
  v8_heap_statistics_t* v0 = reinterpret_cast<v8_heap_statistics_t*>(p0);
  return v8_get_heap_statistics(v0);
}
static const component_type_t get_heap_statistics_params[1] = {
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t get_heap_statistics_def = {
  "get_heap_statistics",
  reinterpret_cast<void*>(&get_heap_statisticsFast),
  get_heap_statisticsSlow,
  COMPONENT_TYPE_I32,
  1,
  get_heap_statistics_params,
  true
};

static void get_heap_space_statisticsSlow(component_args_t* args) {
  v8_heap_space_statistics_t* v0 = reinterpret_cast<v8_heap_space_statistics_t*>(g_component->arg_pointer(args, 0));
  int32_t v1 = static_cast<int32_t>(g_component->arg_i32(args, 1));
  int32_t rc = v8_get_heap_space_statistics(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t get_heap_space_statisticsFast(void* p, uint64_t* p0, int32_t p1) {
  v8_heap_space_statistics_t* v0 = reinterpret_cast<v8_heap_space_statistics_t*>(p0);
  int32_t v1 = p1;
  return v8_get_heap_space_statistics(v0, v1);
}
static const component_type_t get_heap_space_statistics_params[2] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t get_heap_space_statistics_def = {
  "get_heap_space_statistics",
  reinterpret_cast<void*>(&get_heap_space_statisticsFast),
  get_heap_space_statisticsSlow,
  COMPONENT_TYPE_I32,
  2,
  get_heap_space_statistics_params,
  true
};

static void write_heap_snapshotSlow(component_args_t* args) {
  size_t v0_len = 0;
  const char* v0 = g_component->arg_string(args, 0, &v0_len);
  int32_t rc = v8_write_heap_snapshot(v0);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t write_heap_snapshotFast(void* p, component_fast_string* const p0) {
  component_fast_string* const v0 = p0;
  return v8_write_heap_snapshot(v0->data);
}
static const component_type_t write_heap_snapshot_params[1] = {
  COMPONENT_TYPE_STRING
};
static const component_fast_call_def_t write_heap_snapshot_def = {
  "write_heap_snapshot",
  reinterpret_cast<void*>(&write_heap_snapshotFast),
  write_heap_snapshotSlow,
  COMPONENT_TYPE_I32,
  1,
  write_heap_snapshot_params,
  true
};

static void set_flags_from_stringSlow(component_args_t* args) {
  size_t v0_len = 0;
  const char* v0 = g_component->arg_string(args, 0, &v0_len);
  v8_set_flags_from_string(v0);
  g_component->return_void(args);
}

static void set_flags_from_stringFast(void* p, component_fast_string* const p0) {
  component_fast_string* const v0 = p0;
  v8_set_flags_from_string(v0->data);
}
static const component_type_t set_flags_from_string_params[1] = {
  COMPONENT_TYPE_STRING
};
static const component_fast_call_def_t set_flags_from_string_def = {
  "set_flags_from_string",
  reinterpret_cast<void*>(&set_flags_from_stringFast),
  set_flags_from_stringSlow,
  COMPONENT_TYPE_VOID,
  1,
  set_flags_from_string_params,
  true
};

static void cached_data_version_tagSlow(component_args_t* args) {

  uint32_t rc = v8_cached_data_version_tag();
  g_component->return_u32(args, static_cast<uint32_t>(rc));
}

static uint32_t cached_data_version_tagFast(void* p) {

  return v8_cached_data_version_tag();
}
static const component_fast_call_def_t cached_data_version_tag_def = {
  "cached_data_version_tag",
  reinterpret_cast<void*>(&cached_data_version_tagFast),
  cached_data_version_tagSlow,
  COMPONENT_TYPE_U32,
  0,
  nullptr,
  true
};

static void request_garbage_collectionSlow(component_args_t* args) {

  v8_request_garbage_collection();
  g_component->return_void(args);
}

static void request_garbage_collectionFast(void* p) {

  v8_request_garbage_collection();
}
static const component_fast_call_def_t request_garbage_collection_def = {
  "request_garbage_collection",
  reinterpret_cast<void*>(&request_garbage_collectionFast),
  request_garbage_collectionSlow,
  COMPONENT_TYPE_VOID,
  0,
  nullptr,
  true
};

static void fastcallSlow(component_args_t* args) {
  v8_fastcall_t* v0 = reinterpret_cast<v8_fastcall_t*>(g_component->arg_pointer(args, 0));
  v8_fastcall(v0);
  g_component->return_void(args);
}

static void fastcallFast(void* p, uint64_t* p0) {
  v8_fastcall_t* v0 = reinterpret_cast<v8_fastcall_t*>(p0);
  v8_fastcall(v0);
}
static const component_type_t fastcall_params[1] = {
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t fastcall_def = {
  "fastcall",
  reinterpret_cast<void*>(&fastcallFast),
  fastcallSlow,
  COMPONENT_TYPE_VOID,
  1,
  fastcall_params,
  true
};

static void createSlow(component_args_t* args) {
  size_t v0_len = 0;
  const char* v0 = g_component->arg_string(args, 0, &v0_len);
  uint32_t v1 = static_cast<uint32_t>(g_component->arg_u32(args, 1));
  const v8_snapshot_options_t* v2 = reinterpret_cast<const v8_snapshot_options_t*>(g_component->arg_pointer(args, 2));
  v8_snapshot_blob_t* v3 = reinterpret_cast<v8_snapshot_blob_t*>(g_component->arg_pointer(args, 3));
  int32_t rc = v8_snapshot_create(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t createFast(void* p, component_fast_string* const p0, uint32_t p1, uint64_t* p2, uint64_t* p3) {
  component_fast_string* const v0 = p0;
  uint32_t v1 = p1;
  const v8_snapshot_options_t* v2 = reinterpret_cast<const v8_snapshot_options_t*>(p2);
  v8_snapshot_blob_t* v3 = reinterpret_cast<v8_snapshot_blob_t*>(p3);
  return v8_snapshot_create(v0->data, v1, v2, v3);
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
  const v8_snapshot_options_t* v1 = reinterpret_cast<const v8_snapshot_options_t*>(g_component->arg_pointer(args, 1));
  v8_snapshot_blob_t* v2 = reinterpret_cast<v8_snapshot_blob_t*>(g_component->arg_pointer(args, 2));
  int32_t rc = v8_snapshot_create_from_file(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t create_from_fileFast(void* p, component_fast_string* const p0, uint64_t* p1, uint64_t* p2) {
  component_fast_string* const v0 = p0;
  const v8_snapshot_options_t* v1 = reinterpret_cast<const v8_snapshot_options_t*>(p1);
  v8_snapshot_blob_t* v2 = reinterpret_cast<v8_snapshot_blob_t*>(p2);
  return v8_snapshot_create_from_file(v0->data, v1, v2);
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
  v8_snapshot_blob_t* v2 = reinterpret_cast<v8_snapshot_blob_t*>(g_component->arg_pointer(args, 2));
  int32_t rc = v8_snapshot_capture_hot(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t capture_hotFast(void* p, component_fast_string* const p0, uint64_t* p1, uint64_t* p2) {
  component_fast_string* const v0 = p0;
  const void* v1 = reinterpret_cast<const void*>(p1);
  v8_snapshot_blob_t* v2 = reinterpret_cast<v8_snapshot_blob_t*>(p2);
  return v8_snapshot_capture_hot(v0->data, v1, v2);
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

static void branchSlow(component_args_t* args) {
  const v8_snapshot_blob_t* v0 = reinterpret_cast<const v8_snapshot_blob_t*>(g_component->arg_pointer(args, 0));
  size_t v1_len = 0;
  const char* v1 = g_component->arg_string(args, 1, &v1_len);
  uint32_t v2 = static_cast<uint32_t>(g_component->arg_u32(args, 2));
  const v8_snapshot_options_t* v3 = reinterpret_cast<const v8_snapshot_options_t*>(g_component->arg_pointer(args, 3));
  v8_snapshot_blob_t* v4 = reinterpret_cast<v8_snapshot_blob_t*>(g_component->arg_pointer(args, 4));
  int32_t rc = v8_snapshot_branch(v0, v1, v2, v3, v4);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t branchFast(void* p, uint64_t* p0, component_fast_string* const p1, uint32_t p2, uint64_t* p3, uint64_t* p4) {
  const v8_snapshot_blob_t* v0 = reinterpret_cast<const v8_snapshot_blob_t*>(p0);
  component_fast_string* const v1 = p1;
  uint32_t v2 = p2;
  const v8_snapshot_options_t* v3 = reinterpret_cast<const v8_snapshot_options_t*>(p3);
  v8_snapshot_blob_t* v4 = reinterpret_cast<v8_snapshot_blob_t*>(p4);
  return v8_snapshot_branch(v0, v1->data, v2, v3, v4);
}
static const component_type_t branch_params[5] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t branch_def = {
  "branch",
  reinterpret_cast<void*>(&branchFast),
  branchSlow,
  COMPONENT_TYPE_I32,
  5,
  branch_params,
  true
};

static void save_fileSlow(component_args_t* args) {
  const v8_snapshot_blob_t* v0 = reinterpret_cast<const v8_snapshot_blob_t*>(g_component->arg_pointer(args, 0));
  size_t v1_len = 0;
  const char* v1 = g_component->arg_string(args, 1, &v1_len);
  int32_t rc = v8_snapshot_save_file(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t save_fileFast(void* p, uint64_t* p0, component_fast_string* const p1) {
  const v8_snapshot_blob_t* v0 = reinterpret_cast<const v8_snapshot_blob_t*>(p0);
  component_fast_string* const v1 = p1;
  return v8_snapshot_save_file(v0, v1->data);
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
  v8_snapshot_blob_t* v1 = reinterpret_cast<v8_snapshot_blob_t*>(g_component->arg_pointer(args, 1));
  int32_t rc = v8_snapshot_load_file(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t load_fileFast(void* p, component_fast_string* const p0, uint64_t* p1) {
  component_fast_string* const v0 = p0;
  v8_snapshot_blob_t* v1 = reinterpret_cast<v8_snapshot_blob_t*>(p1);
  return v8_snapshot_load_file(v0->data, v1);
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
  v8_snapshot_blob_t* v0 = reinterpret_cast<v8_snapshot_blob_t*>(g_component->arg_pointer(args, 0));
  v8_snapshot_free(v0);
  g_component->return_void(args);
}

static void freeFast(void* p, uint64_t* p0) {
  v8_snapshot_blob_t* v0 = reinterpret_cast<v8_snapshot_blob_t*>(p0);
  v8_snapshot_free(v0);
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
  const v8_snapshot_blob_t* v0 = reinterpret_cast<const v8_snapshot_blob_t*>(g_component->arg_pointer(args, 0));
  int32_t rc = v8_snapshot_is_valid(v0);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t is_validFast(void* p, uint64_t* p0) {
  const v8_snapshot_blob_t* v0 = reinterpret_cast<const v8_snapshot_blob_t*>(p0);
  return v8_snapshot_is_valid(v0);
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
  uint64_t rc = v8_snapshot_hash(v0, v1);
  g_component->return_u64(args, static_cast<uint64_t>(rc));
}

static void hashFast(void* p, uint64_t* p0, uint32_t p1, uint64_t* p_ret) {
  const void* v0 = reinterpret_cast<const void*>(p0);
  uint32_t v1 = p1;
  uint64_t r = v8_snapshot_hash(v0, v1);

  p_ret[0] = (uint64_t)(uintptr_t)r;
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

static void get_external_referencesSlow(component_args_t* args) {

  const void* rc = v8_get_external_references();
  g_component->return_pointer(args, (void*)(uintptr_t)(rc));
}

static void get_external_referencesFast(void* p, uint64_t* p_ret) {

  const void* r = v8_get_external_references();

  p_ret[0] = (uint64_t)(uintptr_t)r;
}
static const component_type_t get_external_references_params[1] = {
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t get_external_references_def = {
  "get_external_references",
  reinterpret_cast<void*>(&get_external_referencesFast),
  get_external_referencesSlow,
  COMPONENT_TYPE_VOID,
  1,
  get_external_references_params,
  true
};

static void register_external_referenceSlow(component_args_t* args) {
  intptr_t v0 = reinterpret_cast<intptr_t>(g_component->arg_pointer(args, 0));
  v8_register_external_reference(v0);
  g_component->return_void(args);
}

static void register_external_referenceFast(void* p, uint64_t* p0) {
  intptr_t v0 = reinterpret_cast<intptr_t>(p0);
  v8_register_external_reference(v0);
}
static const component_type_t register_external_reference_params[1] = {
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t register_external_reference_def = {
  "register_external_reference",
  reinterpret_cast<void*>(&register_external_referenceFast),
  register_external_referenceSlow,
  COMPONENT_TYPE_VOID,
  1,
  register_external_reference_params,
  true
};

static void create_isolateSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  char** v1 = reinterpret_cast<char**>(g_component->arg_pointer(args, 1));
  size_t v2_len = 0;
  const char* v2 = g_component->arg_string(args, 2, &v2_len);
  uint32_t v3 = static_cast<uint32_t>(g_component->arg_u32(args, 3));
  size_t v4_len = 0;
  const char* v4 = g_component->arg_string(args, 4, &v4_len);
  uint32_t v5 = static_cast<uint32_t>(g_component->arg_u32(args, 5));
  char* v6 = reinterpret_cast<char*>(g_component->arg_pointer(args, 6));
  int32_t v7 = static_cast<int32_t>(g_component->arg_i32(args, 7));
  int32_t v8 = static_cast<int32_t>(g_component->arg_i32(args, 8));
  uint64_t v9 = static_cast<uint64_t>(g_component->arg_u64(args, 9));
  size_t v10_len = 0;
  const char* v10 = g_component->arg_string(args, 10, &v10_len);
  size_t v11_len = 0;
  const char* v11 = g_component->arg_string(args, 11, &v11_len);
  int32_t v12 = static_cast<int32_t>(g_component->arg_i32(args, 12));
  int32_t v13 = static_cast<int32_t>(g_component->arg_i32(args, 13));
  void* v14 = reinterpret_cast<void*>(g_component->arg_pointer(args, 14));
  int32_t rc = v8_create_isolate(v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11, v12, v13, v14);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t create_isolateFast(void* p, int32_t p0, uint64_t* p1, component_fast_string* const p2, uint32_t p3, component_fast_string* const p4, uint32_t p5, uint64_t* p6, int32_t p7, int32_t p8, uint64_t p9, component_fast_string* const p10, component_fast_string* const p11, int32_t p12, int32_t p13, uint64_t* p14) {
  int32_t v0 = p0;
  char** v1 = reinterpret_cast<char**>(p1);
  component_fast_string* const v2 = p2;
  uint32_t v3 = p3;
  component_fast_string* const v4 = p4;
  uint32_t v5 = p5;
  char* v6 = reinterpret_cast<char*>(p6);
  int32_t v7 = p7;
  int32_t v8 = p8;
  uint64_t v9 = p9;
  component_fast_string* const v10 = p10;
  component_fast_string* const v11 = p11;
  int32_t v12 = p12;
  int32_t v13 = p13;
  void* v14 = reinterpret_cast<void*>(p14);
  return v8_create_isolate(v0, v1, v2->data, v3, v4->data, v5, v6, v7, v8, v9, v10->data, v11->data, v12, v13, v14);
}
static const component_type_t create_isolate_params[15] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_U64,
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t create_isolate_def = {
  "create_isolate",
  reinterpret_cast<void*>(&create_isolateFast),
  create_isolateSlow,
  COMPONENT_TYPE_I32,
  15,
  create_isolate_params,
  true
};

static void context_sizeSlow(component_args_t* args) {

  int32_t rc = v8_context_size();
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t context_sizeFast(void* p) {

  return v8_context_size();
}
static const component_fast_call_def_t context_size_def = {
  "context_size",
  reinterpret_cast<void*>(&context_sizeFast),
  context_sizeSlow,
  COMPONENT_TYPE_I32,
  0,
  nullptr,
  true
};

static void create_isolate_contextSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  char** v1 = reinterpret_cast<char**>(g_component->arg_pointer(args, 1));
  size_t v2_len = 0;
  const char* v2 = g_component->arg_string(args, 2, &v2_len);
  uint32_t v3 = static_cast<uint32_t>(g_component->arg_u32(args, 3));
  size_t v4_len = 0;
  const char* v4 = g_component->arg_string(args, 4, &v4_len);
  uint32_t v5 = static_cast<uint32_t>(g_component->arg_u32(args, 5));
  char* v6 = reinterpret_cast<char*>(g_component->arg_pointer(args, 6));
  int32_t v7 = static_cast<int32_t>(g_component->arg_i32(args, 7));
  int32_t v8 = static_cast<int32_t>(g_component->arg_i32(args, 8));
  uint64_t v9 = static_cast<uint64_t>(g_component->arg_u64(args, 9));
  size_t v10_len = 0;
  const char* v10 = g_component->arg_string(args, 10, &v10_len);
  size_t v11_len = 0;
  const char* v11 = g_component->arg_string(args, 11, &v11_len);
  int32_t v12 = static_cast<int32_t>(g_component->arg_i32(args, 12));
  int32_t v13 = static_cast<int32_t>(g_component->arg_i32(args, 13));
  void* v14 = reinterpret_cast<void*>(g_component->arg_pointer(args, 14));
  struct isolate_context* v15 = reinterpret_cast<struct isolate_context*>(g_component->arg_pointer(args, 15));
  v8_create_isolate_context(v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11, v12, v13, v14, v15);
  g_component->return_void(args);
}

static void create_isolate_contextFast(void* p, int32_t p0, uint64_t* p1, component_fast_string* const p2, uint32_t p3, component_fast_string* const p4, uint32_t p5, uint64_t* p6, int32_t p7, int32_t p8, uint64_t p9, component_fast_string* const p10, component_fast_string* const p11, int32_t p12, int32_t p13, uint64_t* p14, uint64_t* p15) {
  int32_t v0 = p0;
  char** v1 = reinterpret_cast<char**>(p1);
  component_fast_string* const v2 = p2;
  uint32_t v3 = p3;
  component_fast_string* const v4 = p4;
  uint32_t v5 = p5;
  char* v6 = reinterpret_cast<char*>(p6);
  int32_t v7 = p7;
  int32_t v8 = p8;
  uint64_t v9 = p9;
  component_fast_string* const v10 = p10;
  component_fast_string* const v11 = p11;
  int32_t v12 = p12;
  int32_t v13 = p13;
  void* v14 = reinterpret_cast<void*>(p14);
  struct isolate_context* v15 = reinterpret_cast<struct isolate_context*>(p15);
  v8_create_isolate_context(v0, v1, v2->data, v3, v4->data, v5, v6, v7, v8, v9, v10->data, v11->data, v12, v13, v14, v15);
}
static const component_type_t create_isolate_context_params[16] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_U64,
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t create_isolate_context_def = {
  "create_isolate_context",
  reinterpret_cast<void*>(&create_isolate_contextFast),
  create_isolate_contextSlow,
  COMPONENT_TYPE_VOID,
  16,
  create_isolate_context_params,
  true
};

static void start_isolateSlow(component_args_t* args) {
  void* v0 = reinterpret_cast<void*>(g_component->arg_pointer(args, 0));
  v8_start_isolate(v0);
  g_component->return_void(args);
}

static void start_isolateFast(void* p, uint64_t* p0) {
  void* v0 = reinterpret_cast<void*>(p0);
  v8_start_isolate(v0);
}
static const component_type_t start_isolate_params[1] = {
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t start_isolate_def = {
  "start_isolate",
  reinterpret_cast<void*>(&start_isolateFast),
  start_isolateSlow,
  COMPONENT_TYPE_VOID,
  1,
  start_isolate_params,
  true
};

static void destroy_isolate_contextSlow(component_args_t* args) {
  struct isolate_context* v0 = reinterpret_cast<struct isolate_context*>(g_component->arg_pointer(args, 0));
  v8_destroy_isolate_context(v0);
  g_component->return_void(args);
}

static void destroy_isolate_contextFast(void* p, uint64_t* p0) {
  struct isolate_context* v0 = reinterpret_cast<struct isolate_context*>(p0);
  v8_destroy_isolate_context(v0);
}
static const component_type_t destroy_isolate_context_params[1] = {
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t destroy_isolate_context_def = {
  "destroy_isolate_context",
  reinterpret_cast<void*>(&destroy_isolate_contextFast),
  destroy_isolate_contextSlow,
  COMPONENT_TYPE_VOID,
  1,
  destroy_isolate_context_params,
  true
};

static void setupSlow(component_args_t* args) {
  int* v0 = reinterpret_cast<int*>(g_component->arg_pointer(args, 0));
  char** v1 = reinterpret_cast<char**>(g_component->arg_pointer(args, 1));
  size_t v2_len = 0;
  const char* v2 = g_component->arg_string(args, 2, &v2_len);
  int32_t v3 = static_cast<int32_t>(g_component->arg_i32(args, 3));
  int32_t v4 = static_cast<int32_t>(g_component->arg_i32(args, 4));
  v8_setup(v0, v1, v2, v3, v4);
  g_component->return_void(args);
}

static void setupFast(void* p, uint64_t* p0, uint64_t* p1, component_fast_string* const p2, int32_t p3, int32_t p4) {
  int* v0 = reinterpret_cast<int*>(p0);
  char** v1 = reinterpret_cast<char**>(p1);
  component_fast_string* const v2 = p2;
  int32_t v3 = p3;
  int32_t v4 = p4;
  v8_setup(v0, v1, v2->data, v3, v4);
}
static const component_type_t setup_params[5] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t setup_def = {
  "setup",
  reinterpret_cast<void*>(&setupFast),
  setupSlow,
  COMPONENT_TYPE_VOID,
  5,
  setup_params,
  true
};

static void shutdownSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  v8_shutdown(v0);
  g_component->return_void(args);
}

static void shutdownFast(void* p, int32_t p0) {
  int32_t v0 = p0;
  v8_shutdown(v0);
}
static const component_type_t shutdown_params[1] = {
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t shutdown_def = {
  "shutdown",
  reinterpret_cast<void*>(&shutdownFast),
  shutdownSlow,
  COMPONENT_TYPE_VOID,
  1,
  shutdown_params,
  true
};

static void callbackSlow(component_args_t* args) {
  exec_info* v0 = reinterpret_cast<exec_info*>(g_component->arg_pointer(args, 0));
  v8_callback(v0);
  g_component->return_void(args);
}

static void callbackFast(void* p, uint64_t* p0) {
  exec_info* v0 = reinterpret_cast<exec_info*>(p0);
  v8_callback(v0);
}
static const component_type_t callback_params[1] = {
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t callback_def = {
  "callback",
  reinterpret_cast<void*>(&callbackFast),
  callbackSlow,
  COMPONENT_TYPE_VOID,
  1,
  callback_params,
  true
};

static void async_callbackSlow(component_args_t* args) {
  exec_info* v0 = reinterpret_cast<exec_info*>(g_component->arg_pointer(args, 0));
  callback_state* v1 = reinterpret_cast<callback_state*>(g_component->arg_pointer(args, 1));
  v8_async_callback(v0, v1);
  g_component->return_void(args);
}

static void async_callbackFast(void* p, uint64_t* p0, uint64_t* p1) {
  exec_info* v0 = reinterpret_cast<exec_info*>(p0);
  callback_state* v1 = reinterpret_cast<callback_state*>(p1);
  v8_async_callback(v0, v1);
}
static const component_type_t async_callback_params[2] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t async_callback_def = {
  "async_callback",
  reinterpret_cast<void*>(&async_callbackFast),
  async_callbackSlow,
  COMPONENT_TYPE_VOID,
  2,
  async_callback_params,
  true
};

static void mainSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  char** v1 = reinterpret_cast<char**>(g_component->arg_pointer(args, 1));
  int32_t rc = v8_main(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t mainFast(void* p, int32_t p0, uint64_t* p1) {
  int32_t v0 = p0;
  char** v1 = reinterpret_cast<char**>(p1);
  return v8_main(v0, v1);
}
static const component_type_t main_params[2] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t main_def = {
  "main",
  reinterpret_cast<void*>(&mainFast),
  mainSlow,
  COMPONENT_TYPE_I32,
  2,
  main_params,
  true
};

#ifdef __linux__

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif


static int init_v8(component_env_t* env, component_module_t* target, const component_api_t* component) {
  g_component = component;
  component_module_t* mod = component->create_module(env, "v8");
  component->set_fast_method(mod, &get_heap_statistics_def);
  component->set_fast_method(mod, &get_heap_space_statistics_def);
  component->set_fast_method(mod, &write_heap_snapshot_def);
  component->set_fast_method(mod, &set_flags_from_string_def);
  component->set_fast_method(mod, &cached_data_version_tag_def);
  component->set_fast_method(mod, &request_garbage_collection_def);
  component->set_fast_method(mod, &fastcall_def);
  component->set_fast_method(mod, &create_def);
  component->set_fast_method(mod, &create_from_file_def);
  component->set_fast_method(mod, &capture_hot_def);
  component->set_fast_method(mod, &branch_def);
  component->set_fast_method(mod, &save_file_def);
  component->set_fast_method(mod, &load_file_def);
  component->set_fast_method(mod, &free_def);
  component->set_fast_method(mod, &is_valid_def);
  component->set_fast_method(mod, &hash_def);
  component->set_fast_method(mod, &get_external_references_def);
  component->set_fast_method(mod, &register_external_reference_def);
  component->set_fast_method(mod, &create_isolate_def);
  component->set_fast_method(mod, &context_size_def);
  component->set_fast_method(mod, &create_isolate_context_def);
  component->set_fast_method(mod, &start_isolate_def);
  component->set_fast_method(mod, &destroy_isolate_context_def);
  component->set_fast_method(mod, &setup_def);
  component->set_fast_method(mod, &shutdown_def);
  component->set_fast_method(mod, &callback_def);
  component->set_fast_method(mod, &async_callback_def);
  component->set_fast_method(mod, &main_def);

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
  component->set_submodule(target, "v8", mod);

  return 0;
}

COMPONENT_MODULE(v8, init_v8)


