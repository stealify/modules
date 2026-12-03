// [Auto-generated bindings by awesome-os-component]




#include <node_api.h>






#include "binding.h"

static const component_api_t* g_component = nullptr;


#ifdef __linux__

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif


static void loadSlow(component_args_t* args) {
  const char* v0 = reinterpret_cast<const char*>(g_component->arg_pointer(args, 0));
  void* rc = LoadNodeAddonCallback(v0);
  g_component->return_pointer(args, (void*)(rc));
}

static void loadFast(void* p, uint64_t* p0, uint64_t* p_ret) {
  const char* v0 = reinterpret_cast<const char*>(p0);
  void* r = LoadNodeAddonCallback(v0);

  p_ret[0] = (uint64_t)r;
}
static const component_type_t load_params[2] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t load_def = {
  "load",
  reinterpret_cast<void*>(&loadFast),
  loadSlow,
  COMPONENT_TYPE_VOID,
  2,
  load_params,
  true
};

static void loadNodeAddonSlow(component_args_t* args) {
  const char* v0 = reinterpret_cast<const char*>(g_component->arg_pointer(args, 0));
  void* rc = LoadNodeAddonCallback(v0);
  g_component->return_pointer(args, (void*)(rc));
}

static void loadNodeAddonFast(void* p, uint64_t* p0, uint64_t* p_ret) {
  const char* v0 = reinterpret_cast<const char*>(p0);
  void* r = LoadNodeAddonCallback(v0);

  p_ret[0] = (uint64_t)r;
}
static const component_type_t loadNodeAddon_params[2] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t loadNodeAddon_def = {
  "loadNodeAddon",
  reinterpret_cast<void*>(&loadNodeAddonFast),
  loadNodeAddonSlow,
  COMPONENT_TYPE_VOID,
  2,
  loadNodeAddon_params,
  true
};

static void napi_open_handle_scopeSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_handle_scope* v1 = reinterpret_cast<napi_handle_scope*>(g_component->arg_pointer(args, 1));
  int32_t rc = napi_open_handle_scope(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_open_handle_scopeFast(void* p, uint64_t* p0, uint64_t* p1) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_handle_scope* v1 = reinterpret_cast<napi_handle_scope*>(p1);
  return napi_open_handle_scope(v0, v1);
}
static const component_type_t napi_open_handle_scope_params[2] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_open_handle_scope_def = {
  "napi_open_handle_scope",
  reinterpret_cast<void*>(&napi_open_handle_scopeFast),
  napi_open_handle_scopeSlow,
  COMPONENT_TYPE_I32,
  2,
  napi_open_handle_scope_params,
  true
};

static void napi_close_handle_scopeSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_handle_scope v1 = reinterpret_cast<napi_handle_scope>(g_component->arg_pointer(args, 1));
  int32_t rc = napi_close_handle_scope(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_close_handle_scopeFast(void* p, uint64_t* p0, uint64_t* p1) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_handle_scope v1 = reinterpret_cast<napi_handle_scope>(p1);
  return napi_close_handle_scope(v0, v1);
}
static const component_type_t napi_close_handle_scope_params[2] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_close_handle_scope_def = {
  "napi_close_handle_scope",
  reinterpret_cast<void*>(&napi_close_handle_scopeFast),
  napi_close_handle_scopeSlow,
  COMPONENT_TYPE_I32,
  2,
  napi_close_handle_scope_params,
  true
};

static void napi_open_escapable_handle_scopeSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_escapable_handle_scope* v1 = reinterpret_cast<napi_escapable_handle_scope*>(g_component->arg_pointer(args, 1));
  int32_t rc = napi_open_escapable_handle_scope(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_open_escapable_handle_scopeFast(void* p, uint64_t* p0, uint64_t* p1) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_escapable_handle_scope* v1 = reinterpret_cast<napi_escapable_handle_scope*>(p1);
  return napi_open_escapable_handle_scope(v0, v1);
}
static const component_type_t napi_open_escapable_handle_scope_params[2] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_open_escapable_handle_scope_def = {
  "napi_open_escapable_handle_scope",
  reinterpret_cast<void*>(&napi_open_escapable_handle_scopeFast),
  napi_open_escapable_handle_scopeSlow,
  COMPONENT_TYPE_I32,
  2,
  napi_open_escapable_handle_scope_params,
  true
};

static void napi_close_escapable_handle_scopeSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_escapable_handle_scope v1 = reinterpret_cast<napi_escapable_handle_scope>(g_component->arg_pointer(args, 1));
  int32_t rc = napi_close_escapable_handle_scope(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_close_escapable_handle_scopeFast(void* p, uint64_t* p0, uint64_t* p1) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_escapable_handle_scope v1 = reinterpret_cast<napi_escapable_handle_scope>(p1);
  return napi_close_escapable_handle_scope(v0, v1);
}
static const component_type_t napi_close_escapable_handle_scope_params[2] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_close_escapable_handle_scope_def = {
  "napi_close_escapable_handle_scope",
  reinterpret_cast<void*>(&napi_close_escapable_handle_scopeFast),
  napi_close_escapable_handle_scopeSlow,
  COMPONENT_TYPE_I32,
  2,
  napi_close_escapable_handle_scope_params,
  true
};

static void napi_escape_handleSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_escapable_handle_scope v1 = reinterpret_cast<napi_escapable_handle_scope>(g_component->arg_pointer(args, 1));
  napi_value v2 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 2));
  napi_value* v3 = reinterpret_cast<napi_value*>(g_component->arg_pointer(args, 3));
  int32_t rc = napi_escape_handle(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_escape_handleFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2, uint64_t* p3) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_escapable_handle_scope v1 = reinterpret_cast<napi_escapable_handle_scope>(p1);
  napi_value v2 = reinterpret_cast<napi_value>(p2);
  napi_value* v3 = reinterpret_cast<napi_value*>(p3);
  return napi_escape_handle(v0, v1, v2, v3);
}
static const component_type_t napi_escape_handle_params[4] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_escape_handle_def = {
  "napi_escape_handle",
  reinterpret_cast<void*>(&napi_escape_handleFast),
  napi_escape_handleSlow,
  COMPONENT_TYPE_I32,
  4,
  napi_escape_handle_params,
  true
};

static void napi_get_undefinedSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value* v1 = reinterpret_cast<napi_value*>(g_component->arg_pointer(args, 1));
  int32_t rc = napi_get_undefined(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_get_undefinedFast(void* p, uint64_t* p0, uint64_t* p1) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value* v1 = reinterpret_cast<napi_value*>(p1);
  return napi_get_undefined(v0, v1);
}
static const component_type_t napi_get_undefined_params[2] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_get_undefined_def = {
  "napi_get_undefined",
  reinterpret_cast<void*>(&napi_get_undefinedFast),
  napi_get_undefinedSlow,
  COMPONENT_TYPE_I32,
  2,
  napi_get_undefined_params,
  true
};

static void napi_get_nullSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value* v1 = reinterpret_cast<napi_value*>(g_component->arg_pointer(args, 1));
  int32_t rc = napi_get_null(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_get_nullFast(void* p, uint64_t* p0, uint64_t* p1) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value* v1 = reinterpret_cast<napi_value*>(p1);
  return napi_get_null(v0, v1);
}
static const component_type_t napi_get_null_params[2] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_get_null_def = {
  "napi_get_null",
  reinterpret_cast<void*>(&napi_get_nullFast),
  napi_get_nullSlow,
  COMPONENT_TYPE_I32,
  2,
  napi_get_null_params,
  true
};

static void napi_get_globalSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value* v1 = reinterpret_cast<napi_value*>(g_component->arg_pointer(args, 1));
  int32_t rc = napi_get_global(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_get_globalFast(void* p, uint64_t* p0, uint64_t* p1) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value* v1 = reinterpret_cast<napi_value*>(p1);
  return napi_get_global(v0, v1);
}
static const component_type_t napi_get_global_params[2] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_get_global_def = {
  "napi_get_global",
  reinterpret_cast<void*>(&napi_get_globalFast),
  napi_get_globalSlow,
  COMPONENT_TYPE_I32,
  2,
  napi_get_global_params,
  true
};

static void napi_get_booleanSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  bool v1 = g_component->arg_bool(args, 1);
  napi_value* v2 = reinterpret_cast<napi_value*>(g_component->arg_pointer(args, 2));
  int32_t rc = napi_get_boolean(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_get_booleanFast(void* p, uint64_t* p0, uint8_t p1, uint64_t* p2) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  uint8_t v1 = p1;
  napi_value* v2 = reinterpret_cast<napi_value*>(p2);
  return napi_get_boolean(v0, v1, v2);
}
static const component_type_t napi_get_boolean_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_BOOL,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_get_boolean_def = {
  "napi_get_boolean",
  reinterpret_cast<void*>(&napi_get_booleanFast),
  napi_get_booleanSlow,
  COMPONENT_TYPE_I32,
  3,
  napi_get_boolean_params,
  true
};

static void napi_create_int32Slow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  int32_t v1 = static_cast<int32_t>(g_component->arg_i32(args, 1));
  napi_value* v2 = reinterpret_cast<napi_value*>(g_component->arg_pointer(args, 2));
  int32_t rc = napi_create_int32(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_create_int32Fast(void* p, uint64_t* p0, int32_t p1, uint64_t* p2) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  int32_t v1 = p1;
  napi_value* v2 = reinterpret_cast<napi_value*>(p2);
  return napi_create_int32(v0, v1, v2);
}
static const component_type_t napi_create_int32_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_create_int32_def = {
  "napi_create_int32",
  reinterpret_cast<void*>(&napi_create_int32Fast),
  napi_create_int32Slow,
  COMPONENT_TYPE_I32,
  3,
  napi_create_int32_params,
  true
};

static void napi_create_uint32Slow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  uint32_t v1 = static_cast<uint32_t>(g_component->arg_u32(args, 1));
  napi_value* v2 = reinterpret_cast<napi_value*>(g_component->arg_pointer(args, 2));
  int32_t rc = napi_create_uint32(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_create_uint32Fast(void* p, uint64_t* p0, uint32_t p1, uint64_t* p2) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  uint32_t v1 = p1;
  napi_value* v2 = reinterpret_cast<napi_value*>(p2);
  return napi_create_uint32(v0, v1, v2);
}
static const component_type_t napi_create_uint32_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_create_uint32_def = {
  "napi_create_uint32",
  reinterpret_cast<void*>(&napi_create_uint32Fast),
  napi_create_uint32Slow,
  COMPONENT_TYPE_I32,
  3,
  napi_create_uint32_params,
  true
};

static void napi_create_int64Slow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  int64_t v1 = static_cast<int64_t>(g_component->arg_i64(args, 1));
  napi_value* v2 = reinterpret_cast<napi_value*>(g_component->arg_pointer(args, 2));
  int32_t rc = napi_create_int64(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_create_int64Fast(void* p, uint64_t* p0, int64_t p1, uint64_t* p2) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  int64_t v1 = p1;
  napi_value* v2 = reinterpret_cast<napi_value*>(p2);
  return napi_create_int64(v0, v1, v2);
}
static const component_type_t napi_create_int64_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_I64,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_create_int64_def = {
  "napi_create_int64",
  reinterpret_cast<void*>(&napi_create_int64Fast),
  napi_create_int64Slow,
  COMPONENT_TYPE_I32,
  3,
  napi_create_int64_params,
  true
};

static void napi_create_doubleSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  double v1 = static_cast<double>(g_component->arg_f64(args, 1));
  napi_value* v2 = reinterpret_cast<napi_value*>(g_component->arg_pointer(args, 2));
  int32_t rc = napi_create_double(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_create_doubleFast(void* p, uint64_t* p0, double p1, uint64_t* p2) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  double v1 = p1;
  napi_value* v2 = reinterpret_cast<napi_value*>(p2);
  return napi_create_double(v0, v1, v2);
}
static const component_type_t napi_create_double_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_F64,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_create_double_def = {
  "napi_create_double",
  reinterpret_cast<void*>(&napi_create_doubleFast),
  napi_create_doubleSlow,
  COMPONENT_TYPE_I32,
  3,
  napi_create_double_params,
  true
};

static void napi_create_string_utf8Slow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  const char* v1 = reinterpret_cast<const char*>(g_component->arg_pointer(args, 1));
  uint32_t v2 = static_cast<uint32_t>(g_component->arg_u32(args, 2));
  napi_value* v3 = reinterpret_cast<napi_value*>(g_component->arg_pointer(args, 3));
  int32_t rc = napi_create_string_utf8(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_create_string_utf8Fast(void* p, uint64_t* p0, uint64_t* p1, uint32_t p2, uint64_t* p3) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  const char* v1 = reinterpret_cast<const char*>(p1);
  uint32_t v2 = p2;
  napi_value* v3 = reinterpret_cast<napi_value*>(p3);
  return napi_create_string_utf8(v0, v1, v2, v3);
}
static const component_type_t napi_create_string_utf8_params[4] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_create_string_utf8_def = {
  "napi_create_string_utf8",
  reinterpret_cast<void*>(&napi_create_string_utf8Fast),
  napi_create_string_utf8Slow,
  COMPONENT_TYPE_I32,
  4,
  napi_create_string_utf8_params,
  true
};

static void napi_get_value_boolSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value v1 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 1));
  bool* v2 = reinterpret_cast<bool*>(g_component->arg_pointer(args, 2));
  int32_t rc = napi_get_value_bool(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_get_value_boolFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value v1 = reinterpret_cast<napi_value>(p1);
  bool* v2 = reinterpret_cast<bool*>(p2);
  return napi_get_value_bool(v0, v1, v2);
}
static const component_type_t napi_get_value_bool_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_get_value_bool_def = {
  "napi_get_value_bool",
  reinterpret_cast<void*>(&napi_get_value_boolFast),
  napi_get_value_boolSlow,
  COMPONENT_TYPE_I32,
  3,
  napi_get_value_bool_params,
  true
};

static void napi_get_value_int32Slow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value v1 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 1));
  int32_t* v2 = reinterpret_cast<int32_t*>(g_component->arg_pointer(args, 2));
  int32_t rc = napi_get_value_int32(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_get_value_int32Fast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value v1 = reinterpret_cast<napi_value>(p1);
  int32_t* v2 = reinterpret_cast<int32_t*>(p2);
  return napi_get_value_int32(v0, v1, v2);
}
static const component_type_t napi_get_value_int32_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_get_value_int32_def = {
  "napi_get_value_int32",
  reinterpret_cast<void*>(&napi_get_value_int32Fast),
  napi_get_value_int32Slow,
  COMPONENT_TYPE_I32,
  3,
  napi_get_value_int32_params,
  true
};

static void napi_get_value_uint32Slow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value v1 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 1));
  uint32_t* v2 = reinterpret_cast<uint32_t*>(g_component->arg_pointer(args, 2));
  int32_t rc = napi_get_value_uint32(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_get_value_uint32Fast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value v1 = reinterpret_cast<napi_value>(p1);
  uint32_t* v2 = reinterpret_cast<uint32_t*>(p2);
  return napi_get_value_uint32(v0, v1, v2);
}
static const component_type_t napi_get_value_uint32_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_get_value_uint32_def = {
  "napi_get_value_uint32",
  reinterpret_cast<void*>(&napi_get_value_uint32Fast),
  napi_get_value_uint32Slow,
  COMPONENT_TYPE_I32,
  3,
  napi_get_value_uint32_params,
  true
};

static void napi_get_value_int64Slow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value v1 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 1));
  int64_t* v2 = reinterpret_cast<int64_t*>(g_component->arg_pointer(args, 2));
  int32_t rc = napi_get_value_int64(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_get_value_int64Fast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value v1 = reinterpret_cast<napi_value>(p1);
  int64_t* v2 = reinterpret_cast<int64_t*>(p2);
  return napi_get_value_int64(v0, v1, v2);
}
static const component_type_t napi_get_value_int64_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_get_value_int64_def = {
  "napi_get_value_int64",
  reinterpret_cast<void*>(&napi_get_value_int64Fast),
  napi_get_value_int64Slow,
  COMPONENT_TYPE_I32,
  3,
  napi_get_value_int64_params,
  true
};

static void napi_get_value_doubleSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value v1 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 1));
  double* v2 = reinterpret_cast<double*>(g_component->arg_pointer(args, 2));
  int32_t rc = napi_get_value_double(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_get_value_doubleFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value v1 = reinterpret_cast<napi_value>(p1);
  double* v2 = reinterpret_cast<double*>(p2);
  return napi_get_value_double(v0, v1, v2);
}
static const component_type_t napi_get_value_double_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_get_value_double_def = {
  "napi_get_value_double",
  reinterpret_cast<void*>(&napi_get_value_doubleFast),
  napi_get_value_doubleSlow,
  COMPONENT_TYPE_I32,
  3,
  napi_get_value_double_params,
  true
};

static void napi_get_value_string_utf8Slow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value v1 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 1));
  char* v2 = reinterpret_cast<char*>(g_component->arg_pointer(args, 2));
  uint32_t v3 = static_cast<uint32_t>(g_component->arg_u32(args, 3));
  size_t* v4 = reinterpret_cast<size_t*>(g_component->arg_pointer(args, 4));
  int32_t rc = napi_get_value_string_utf8(v0, v1, v2, v3, v4);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_get_value_string_utf8Fast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2, uint32_t p3, uint64_t* p4) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value v1 = reinterpret_cast<napi_value>(p1);
  char* v2 = reinterpret_cast<char*>(p2);
  uint32_t v3 = p3;
  size_t* v4 = reinterpret_cast<size_t*>(p4);
  return napi_get_value_string_utf8(v0, v1, v2, v3, v4);
}
static const component_type_t napi_get_value_string_utf8_params[5] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_get_value_string_utf8_def = {
  "napi_get_value_string_utf8",
  reinterpret_cast<void*>(&napi_get_value_string_utf8Fast),
  napi_get_value_string_utf8Slow,
  COMPONENT_TYPE_I32,
  5,
  napi_get_value_string_utf8_params,
  true
};

static void napi_typeofSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value v1 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 1));
  napi_valuetype* v2 = reinterpret_cast<napi_valuetype*>(g_component->arg_pointer(args, 2));
  int32_t rc = napi_typeof(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_typeofFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value v1 = reinterpret_cast<napi_value>(p1);
  napi_valuetype* v2 = reinterpret_cast<napi_valuetype*>(p2);
  return napi_typeof(v0, v1, v2);
}
static const component_type_t napi_typeof_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_typeof_def = {
  "napi_typeof",
  reinterpret_cast<void*>(&napi_typeofFast),
  napi_typeofSlow,
  COMPONENT_TYPE_I32,
  3,
  napi_typeof_params,
  true
};

static void napi_coerce_to_boolSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value v1 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 1));
  napi_value* v2 = reinterpret_cast<napi_value*>(g_component->arg_pointer(args, 2));
  int32_t rc = napi_coerce_to_bool(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_coerce_to_boolFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value v1 = reinterpret_cast<napi_value>(p1);
  napi_value* v2 = reinterpret_cast<napi_value*>(p2);
  return napi_coerce_to_bool(v0, v1, v2);
}
static const component_type_t napi_coerce_to_bool_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_coerce_to_bool_def = {
  "napi_coerce_to_bool",
  reinterpret_cast<void*>(&napi_coerce_to_boolFast),
  napi_coerce_to_boolSlow,
  COMPONENT_TYPE_I32,
  3,
  napi_coerce_to_bool_params,
  true
};

static void napi_coerce_to_numberSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value v1 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 1));
  napi_value* v2 = reinterpret_cast<napi_value*>(g_component->arg_pointer(args, 2));
  int32_t rc = napi_coerce_to_number(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_coerce_to_numberFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value v1 = reinterpret_cast<napi_value>(p1);
  napi_value* v2 = reinterpret_cast<napi_value*>(p2);
  return napi_coerce_to_number(v0, v1, v2);
}
static const component_type_t napi_coerce_to_number_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_coerce_to_number_def = {
  "napi_coerce_to_number",
  reinterpret_cast<void*>(&napi_coerce_to_numberFast),
  napi_coerce_to_numberSlow,
  COMPONENT_TYPE_I32,
  3,
  napi_coerce_to_number_params,
  true
};

static void napi_coerce_to_objectSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value v1 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 1));
  napi_value* v2 = reinterpret_cast<napi_value*>(g_component->arg_pointer(args, 2));
  int32_t rc = napi_coerce_to_object(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_coerce_to_objectFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value v1 = reinterpret_cast<napi_value>(p1);
  napi_value* v2 = reinterpret_cast<napi_value*>(p2);
  return napi_coerce_to_object(v0, v1, v2);
}
static const component_type_t napi_coerce_to_object_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_coerce_to_object_def = {
  "napi_coerce_to_object",
  reinterpret_cast<void*>(&napi_coerce_to_objectFast),
  napi_coerce_to_objectSlow,
  COMPONENT_TYPE_I32,
  3,
  napi_coerce_to_object_params,
  true
};

static void napi_coerce_to_stringSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value v1 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 1));
  napi_value* v2 = reinterpret_cast<napi_value*>(g_component->arg_pointer(args, 2));
  int32_t rc = napi_coerce_to_string(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_coerce_to_stringFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value v1 = reinterpret_cast<napi_value>(p1);
  napi_value* v2 = reinterpret_cast<napi_value*>(p2);
  return napi_coerce_to_string(v0, v1, v2);
}
static const component_type_t napi_coerce_to_string_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_coerce_to_string_def = {
  "napi_coerce_to_string",
  reinterpret_cast<void*>(&napi_coerce_to_stringFast),
  napi_coerce_to_stringSlow,
  COMPONENT_TYPE_I32,
  3,
  napi_coerce_to_string_params,
  true
};

static void napi_is_arraySlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value v1 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 1));
  bool* v2 = reinterpret_cast<bool*>(g_component->arg_pointer(args, 2));
  int32_t rc = napi_is_array(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_is_arrayFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value v1 = reinterpret_cast<napi_value>(p1);
  bool* v2 = reinterpret_cast<bool*>(p2);
  return napi_is_array(v0, v1, v2);
}
static const component_type_t napi_is_array_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_is_array_def = {
  "napi_is_array",
  reinterpret_cast<void*>(&napi_is_arrayFast),
  napi_is_arraySlow,
  COMPONENT_TYPE_I32,
  3,
  napi_is_array_params,
  true
};

static void napi_is_bufferSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value v1 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 1));
  bool* v2 = reinterpret_cast<bool*>(g_component->arg_pointer(args, 2));
  int32_t rc = napi_is_buffer(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_is_bufferFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value v1 = reinterpret_cast<napi_value>(p1);
  bool* v2 = reinterpret_cast<bool*>(p2);
  return napi_is_buffer(v0, v1, v2);
}
static const component_type_t napi_is_buffer_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_is_buffer_def = {
  "napi_is_buffer",
  reinterpret_cast<void*>(&napi_is_bufferFast),
  napi_is_bufferSlow,
  COMPONENT_TYPE_I32,
  3,
  napi_is_buffer_params,
  true
};

static void napi_is_errorSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value v1 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 1));
  bool* v2 = reinterpret_cast<bool*>(g_component->arg_pointer(args, 2));
  int32_t rc = napi_is_error(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_is_errorFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value v1 = reinterpret_cast<napi_value>(p1);
  bool* v2 = reinterpret_cast<bool*>(p2);
  return napi_is_error(v0, v1, v2);
}
static const component_type_t napi_is_error_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_is_error_def = {
  "napi_is_error",
  reinterpret_cast<void*>(&napi_is_errorFast),
  napi_is_errorSlow,
  COMPONENT_TYPE_I32,
  3,
  napi_is_error_params,
  true
};

static void napi_is_promiseSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value v1 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 1));
  bool* v2 = reinterpret_cast<bool*>(g_component->arg_pointer(args, 2));
  int32_t rc = napi_is_promise(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_is_promiseFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value v1 = reinterpret_cast<napi_value>(p1);
  bool* v2 = reinterpret_cast<bool*>(p2);
  return napi_is_promise(v0, v1, v2);
}
static const component_type_t napi_is_promise_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_is_promise_def = {
  "napi_is_promise",
  reinterpret_cast<void*>(&napi_is_promiseFast),
  napi_is_promiseSlow,
  COMPONENT_TYPE_I32,
  3,
  napi_is_promise_params,
  true
};

static void napi_is_typedarraySlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value v1 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 1));
  bool* v2 = reinterpret_cast<bool*>(g_component->arg_pointer(args, 2));
  int32_t rc = napi_is_typedarray(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_is_typedarrayFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value v1 = reinterpret_cast<napi_value>(p1);
  bool* v2 = reinterpret_cast<bool*>(p2);
  return napi_is_typedarray(v0, v1, v2);
}
static const component_type_t napi_is_typedarray_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_is_typedarray_def = {
  "napi_is_typedarray",
  reinterpret_cast<void*>(&napi_is_typedarrayFast),
  napi_is_typedarraySlow,
  COMPONENT_TYPE_I32,
  3,
  napi_is_typedarray_params,
  true
};

static void napi_create_objectSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value* v1 = reinterpret_cast<napi_value*>(g_component->arg_pointer(args, 1));
  int32_t rc = napi_create_object(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_create_objectFast(void* p, uint64_t* p0, uint64_t* p1) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value* v1 = reinterpret_cast<napi_value*>(p1);
  return napi_create_object(v0, v1);
}
static const component_type_t napi_create_object_params[2] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_create_object_def = {
  "napi_create_object",
  reinterpret_cast<void*>(&napi_create_objectFast),
  napi_create_objectSlow,
  COMPONENT_TYPE_I32,
  2,
  napi_create_object_params,
  true
};

static void napi_create_arraySlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value* v1 = reinterpret_cast<napi_value*>(g_component->arg_pointer(args, 1));
  int32_t rc = napi_create_array(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_create_arrayFast(void* p, uint64_t* p0, uint64_t* p1) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value* v1 = reinterpret_cast<napi_value*>(p1);
  return napi_create_array(v0, v1);
}
static const component_type_t napi_create_array_params[2] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_create_array_def = {
  "napi_create_array",
  reinterpret_cast<void*>(&napi_create_arrayFast),
  napi_create_arraySlow,
  COMPONENT_TYPE_I32,
  2,
  napi_create_array_params,
  true
};

static void napi_create_array_with_lengthSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  uint32_t v1 = static_cast<uint32_t>(g_component->arg_u32(args, 1));
  napi_value* v2 = reinterpret_cast<napi_value*>(g_component->arg_pointer(args, 2));
  int32_t rc = napi_create_array_with_length(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_create_array_with_lengthFast(void* p, uint64_t* p0, uint32_t p1, uint64_t* p2) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  uint32_t v1 = p1;
  napi_value* v2 = reinterpret_cast<napi_value*>(p2);
  return napi_create_array_with_length(v0, v1, v2);
}
static const component_type_t napi_create_array_with_length_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_create_array_with_length_def = {
  "napi_create_array_with_length",
  reinterpret_cast<void*>(&napi_create_array_with_lengthFast),
  napi_create_array_with_lengthSlow,
  COMPONENT_TYPE_I32,
  3,
  napi_create_array_with_length_params,
  true
};

static void napi_get_property_namesSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value v1 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 1));
  napi_value* v2 = reinterpret_cast<napi_value*>(g_component->arg_pointer(args, 2));
  int32_t rc = napi_get_property_names(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_get_property_namesFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value v1 = reinterpret_cast<napi_value>(p1);
  napi_value* v2 = reinterpret_cast<napi_value*>(p2);
  return napi_get_property_names(v0, v1, v2);
}
static const component_type_t napi_get_property_names_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_get_property_names_def = {
  "napi_get_property_names",
  reinterpret_cast<void*>(&napi_get_property_namesFast),
  napi_get_property_namesSlow,
  COMPONENT_TYPE_I32,
  3,
  napi_get_property_names_params,
  true
};

static void napi_set_propertySlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value v1 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 1));
  napi_value v2 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 2));
  napi_value v3 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 3));
  int32_t rc = napi_set_property(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_set_propertyFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2, uint64_t* p3) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value v1 = reinterpret_cast<napi_value>(p1);
  napi_value v2 = reinterpret_cast<napi_value>(p2);
  napi_value v3 = reinterpret_cast<napi_value>(p3);
  return napi_set_property(v0, v1, v2, v3);
}
static const component_type_t napi_set_property_params[4] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_set_property_def = {
  "napi_set_property",
  reinterpret_cast<void*>(&napi_set_propertyFast),
  napi_set_propertySlow,
  COMPONENT_TYPE_I32,
  4,
  napi_set_property_params,
  true
};

static void napi_get_propertySlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value v1 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 1));
  napi_value v2 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 2));
  napi_value* v3 = reinterpret_cast<napi_value*>(g_component->arg_pointer(args, 3));
  int32_t rc = napi_get_property(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_get_propertyFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2, uint64_t* p3) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value v1 = reinterpret_cast<napi_value>(p1);
  napi_value v2 = reinterpret_cast<napi_value>(p2);
  napi_value* v3 = reinterpret_cast<napi_value*>(p3);
  return napi_get_property(v0, v1, v2, v3);
}
static const component_type_t napi_get_property_params[4] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_get_property_def = {
  "napi_get_property",
  reinterpret_cast<void*>(&napi_get_propertyFast),
  napi_get_propertySlow,
  COMPONENT_TYPE_I32,
  4,
  napi_get_property_params,
  true
};

static void napi_has_propertySlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value v1 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 1));
  napi_value v2 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 2));
  bool* v3 = reinterpret_cast<bool*>(g_component->arg_pointer(args, 3));
  int32_t rc = napi_has_property(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_has_propertyFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2, uint64_t* p3) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value v1 = reinterpret_cast<napi_value>(p1);
  napi_value v2 = reinterpret_cast<napi_value>(p2);
  bool* v3 = reinterpret_cast<bool*>(p3);
  return napi_has_property(v0, v1, v2, v3);
}
static const component_type_t napi_has_property_params[4] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_has_property_def = {
  "napi_has_property",
  reinterpret_cast<void*>(&napi_has_propertyFast),
  napi_has_propertySlow,
  COMPONENT_TYPE_I32,
  4,
  napi_has_property_params,
  true
};

static void napi_delete_propertySlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value v1 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 1));
  napi_value v2 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 2));
  bool* v3 = reinterpret_cast<bool*>(g_component->arg_pointer(args, 3));
  int32_t rc = napi_delete_property(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_delete_propertyFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2, uint64_t* p3) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value v1 = reinterpret_cast<napi_value>(p1);
  napi_value v2 = reinterpret_cast<napi_value>(p2);
  bool* v3 = reinterpret_cast<bool*>(p3);
  return napi_delete_property(v0, v1, v2, v3);
}
static const component_type_t napi_delete_property_params[4] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_delete_property_def = {
  "napi_delete_property",
  reinterpret_cast<void*>(&napi_delete_propertyFast),
  napi_delete_propertySlow,
  COMPONENT_TYPE_I32,
  4,
  napi_delete_property_params,
  true
};

static void napi_has_own_propertySlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value v1 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 1));
  napi_value v2 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 2));
  bool* v3 = reinterpret_cast<bool*>(g_component->arg_pointer(args, 3));
  int32_t rc = napi_has_own_property(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_has_own_propertyFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2, uint64_t* p3) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value v1 = reinterpret_cast<napi_value>(p1);
  napi_value v2 = reinterpret_cast<napi_value>(p2);
  bool* v3 = reinterpret_cast<bool*>(p3);
  return napi_has_own_property(v0, v1, v2, v3);
}
static const component_type_t napi_has_own_property_params[4] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_has_own_property_def = {
  "napi_has_own_property",
  reinterpret_cast<void*>(&napi_has_own_propertyFast),
  napi_has_own_propertySlow,
  COMPONENT_TYPE_I32,
  4,
  napi_has_own_property_params,
  true
};

static void napi_set_named_propertySlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value v1 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 1));
  const char* v2 = reinterpret_cast<const char*>(g_component->arg_pointer(args, 2));
  napi_value v3 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 3));
  int32_t rc = napi_set_named_property(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_set_named_propertyFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2, uint64_t* p3) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value v1 = reinterpret_cast<napi_value>(p1);
  const char* v2 = reinterpret_cast<const char*>(p2);
  napi_value v3 = reinterpret_cast<napi_value>(p3);
  return napi_set_named_property(v0, v1, v2, v3);
}
static const component_type_t napi_set_named_property_params[4] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_set_named_property_def = {
  "napi_set_named_property",
  reinterpret_cast<void*>(&napi_set_named_propertyFast),
  napi_set_named_propertySlow,
  COMPONENT_TYPE_I32,
  4,
  napi_set_named_property_params,
  true
};

static void napi_get_named_propertySlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value v1 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 1));
  const char* v2 = reinterpret_cast<const char*>(g_component->arg_pointer(args, 2));
  napi_value* v3 = reinterpret_cast<napi_value*>(g_component->arg_pointer(args, 3));
  int32_t rc = napi_get_named_property(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_get_named_propertyFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2, uint64_t* p3) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value v1 = reinterpret_cast<napi_value>(p1);
  const char* v2 = reinterpret_cast<const char*>(p2);
  napi_value* v3 = reinterpret_cast<napi_value*>(p3);
  return napi_get_named_property(v0, v1, v2, v3);
}
static const component_type_t napi_get_named_property_params[4] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_get_named_property_def = {
  "napi_get_named_property",
  reinterpret_cast<void*>(&napi_get_named_propertyFast),
  napi_get_named_propertySlow,
  COMPONENT_TYPE_I32,
  4,
  napi_get_named_property_params,
  true
};

static void napi_has_named_propertySlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value v1 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 1));
  const char* v2 = reinterpret_cast<const char*>(g_component->arg_pointer(args, 2));
  bool* v3 = reinterpret_cast<bool*>(g_component->arg_pointer(args, 3));
  int32_t rc = napi_has_named_property(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_has_named_propertyFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2, uint64_t* p3) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value v1 = reinterpret_cast<napi_value>(p1);
  const char* v2 = reinterpret_cast<const char*>(p2);
  bool* v3 = reinterpret_cast<bool*>(p3);
  return napi_has_named_property(v0, v1, v2, v3);
}
static const component_type_t napi_has_named_property_params[4] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_has_named_property_def = {
  "napi_has_named_property",
  reinterpret_cast<void*>(&napi_has_named_propertyFast),
  napi_has_named_propertySlow,
  COMPONENT_TYPE_I32,
  4,
  napi_has_named_property_params,
  true
};

static void napi_set_elementSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value v1 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 1));
  uint32_t v2 = static_cast<uint32_t>(g_component->arg_u32(args, 2));
  napi_value v3 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 3));
  int32_t rc = napi_set_element(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_set_elementFast(void* p, uint64_t* p0, uint64_t* p1, uint32_t p2, uint64_t* p3) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value v1 = reinterpret_cast<napi_value>(p1);
  uint32_t v2 = p2;
  napi_value v3 = reinterpret_cast<napi_value>(p3);
  return napi_set_element(v0, v1, v2, v3);
}
static const component_type_t napi_set_element_params[4] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_set_element_def = {
  "napi_set_element",
  reinterpret_cast<void*>(&napi_set_elementFast),
  napi_set_elementSlow,
  COMPONENT_TYPE_I32,
  4,
  napi_set_element_params,
  true
};

static void napi_get_elementSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value v1 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 1));
  uint32_t v2 = static_cast<uint32_t>(g_component->arg_u32(args, 2));
  napi_value* v3 = reinterpret_cast<napi_value*>(g_component->arg_pointer(args, 3));
  int32_t rc = napi_get_element(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_get_elementFast(void* p, uint64_t* p0, uint64_t* p1, uint32_t p2, uint64_t* p3) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value v1 = reinterpret_cast<napi_value>(p1);
  uint32_t v2 = p2;
  napi_value* v3 = reinterpret_cast<napi_value*>(p3);
  return napi_get_element(v0, v1, v2, v3);
}
static const component_type_t napi_get_element_params[4] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_get_element_def = {
  "napi_get_element",
  reinterpret_cast<void*>(&napi_get_elementFast),
  napi_get_elementSlow,
  COMPONENT_TYPE_I32,
  4,
  napi_get_element_params,
  true
};

static void napi_has_elementSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value v1 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 1));
  uint32_t v2 = static_cast<uint32_t>(g_component->arg_u32(args, 2));
  bool* v3 = reinterpret_cast<bool*>(g_component->arg_pointer(args, 3));
  int32_t rc = napi_has_element(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_has_elementFast(void* p, uint64_t* p0, uint64_t* p1, uint32_t p2, uint64_t* p3) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value v1 = reinterpret_cast<napi_value>(p1);
  uint32_t v2 = p2;
  bool* v3 = reinterpret_cast<bool*>(p3);
  return napi_has_element(v0, v1, v2, v3);
}
static const component_type_t napi_has_element_params[4] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_has_element_def = {
  "napi_has_element",
  reinterpret_cast<void*>(&napi_has_elementFast),
  napi_has_elementSlow,
  COMPONENT_TYPE_I32,
  4,
  napi_has_element_params,
  true
};

static void napi_delete_elementSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value v1 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 1));
  uint32_t v2 = static_cast<uint32_t>(g_component->arg_u32(args, 2));
  bool* v3 = reinterpret_cast<bool*>(g_component->arg_pointer(args, 3));
  int32_t rc = napi_delete_element(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_delete_elementFast(void* p, uint64_t* p0, uint64_t* p1, uint32_t p2, uint64_t* p3) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value v1 = reinterpret_cast<napi_value>(p1);
  uint32_t v2 = p2;
  bool* v3 = reinterpret_cast<bool*>(p3);
  return napi_delete_element(v0, v1, v2, v3);
}
static const component_type_t napi_delete_element_params[4] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_delete_element_def = {
  "napi_delete_element",
  reinterpret_cast<void*>(&napi_delete_elementFast),
  napi_delete_elementSlow,
  COMPONENT_TYPE_I32,
  4,
  napi_delete_element_params,
  true
};

static void napi_define_propertiesSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value v1 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 1));
  uint32_t v2 = static_cast<uint32_t>(g_component->arg_u32(args, 2));
  const napi_property_descriptor* v3 = reinterpret_cast<const napi_property_descriptor*>(g_component->arg_pointer(args, 3));
  int32_t rc = napi_define_properties(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_define_propertiesFast(void* p, uint64_t* p0, uint64_t* p1, uint32_t p2, uint64_t* p3) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value v1 = reinterpret_cast<napi_value>(p1);
  uint32_t v2 = p2;
  const napi_property_descriptor* v3 = reinterpret_cast<const napi_property_descriptor*>(p3);
  return napi_define_properties(v0, v1, v2, v3);
}
static const component_type_t napi_define_properties_params[4] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_define_properties_def = {
  "napi_define_properties",
  reinterpret_cast<void*>(&napi_define_propertiesFast),
  napi_define_propertiesSlow,
  COMPONENT_TYPE_I32,
  4,
  napi_define_properties_params,
  true
};

static void napi_create_functionSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  const char* v1 = reinterpret_cast<const char*>(g_component->arg_pointer(args, 1));
  uint32_t v2 = static_cast<uint32_t>(g_component->arg_u32(args, 2));
  napi_callback v3 = reinterpret_cast<napi_callback>(g_component->arg_pointer(args, 3));
  void* v4 = reinterpret_cast<void*>(g_component->arg_pointer(args, 4));
  napi_value* v5 = reinterpret_cast<napi_value*>(g_component->arg_pointer(args, 5));
  int32_t rc = napi_create_function(v0, v1, v2, v3, v4, v5);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_create_functionFast(void* p, uint64_t* p0, uint64_t* p1, uint32_t p2, uint64_t* p3, uint64_t* p4, uint64_t* p5) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  const char* v1 = reinterpret_cast<const char*>(p1);
  uint32_t v2 = p2;
  napi_callback v3 = reinterpret_cast<napi_callback>(p3);
  void* v4 = reinterpret_cast<void*>(p4);
  napi_value* v5 = reinterpret_cast<napi_value*>(p5);
  return napi_create_function(v0, v1, v2, v3, v4, v5);
}
static const component_type_t napi_create_function_params[6] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_create_function_def = {
  "napi_create_function",
  reinterpret_cast<void*>(&napi_create_functionFast),
  napi_create_functionSlow,
  COMPONENT_TYPE_I32,
  6,
  napi_create_function_params,
  true
};

static void napi_get_cb_infoSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_callback_info v1 = reinterpret_cast<napi_callback_info>(g_component->arg_pointer(args, 1));
  size_t* v2 = reinterpret_cast<size_t*>(g_component->arg_pointer(args, 2));
  napi_value* v3 = reinterpret_cast<napi_value*>(g_component->arg_pointer(args, 3));
  napi_value* v4 = reinterpret_cast<napi_value*>(g_component->arg_pointer(args, 4));
  void** v5 = reinterpret_cast<void**>(g_component->arg_pointer(args, 5));
  int32_t rc = napi_get_cb_info(v0, v1, v2, v3, v4, v5);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_get_cb_infoFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2, uint64_t* p3, uint64_t* p4, uint64_t* p5) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_callback_info v1 = reinterpret_cast<napi_callback_info>(p1);
  size_t* v2 = reinterpret_cast<size_t*>(p2);
  napi_value* v3 = reinterpret_cast<napi_value*>(p3);
  napi_value* v4 = reinterpret_cast<napi_value*>(p4);
  void** v5 = reinterpret_cast<void**>(p5);
  return napi_get_cb_info(v0, v1, v2, v3, v4, v5);
}
static const component_type_t napi_get_cb_info_params[6] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_get_cb_info_def = {
  "napi_get_cb_info",
  reinterpret_cast<void*>(&napi_get_cb_infoFast),
  napi_get_cb_infoSlow,
  COMPONENT_TYPE_I32,
  6,
  napi_get_cb_info_params,
  true
};

static void napi_call_functionSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value v1 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 1));
  napi_value v2 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 2));
  uint32_t v3 = static_cast<uint32_t>(g_component->arg_u32(args, 3));
  const napi_value* v4 = reinterpret_cast<const napi_value*>(g_component->arg_pointer(args, 4));
  napi_value* v5 = reinterpret_cast<napi_value*>(g_component->arg_pointer(args, 5));
  int32_t rc = napi_call_function(v0, v1, v2, v3, v4, v5);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_call_functionFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2, uint32_t p3, uint64_t* p4, uint64_t* p5) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value v1 = reinterpret_cast<napi_value>(p1);
  napi_value v2 = reinterpret_cast<napi_value>(p2);
  uint32_t v3 = p3;
  const napi_value* v4 = reinterpret_cast<const napi_value*>(p4);
  napi_value* v5 = reinterpret_cast<napi_value*>(p5);
  return napi_call_function(v0, v1, v2, v3, v4, v5);
}
static const component_type_t napi_call_function_params[6] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_call_function_def = {
  "napi_call_function",
  reinterpret_cast<void*>(&napi_call_functionFast),
  napi_call_functionSlow,
  COMPONENT_TYPE_I32,
  6,
  napi_call_function_params,
  true
};

static void napi_new_instanceSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value v1 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 1));
  uint32_t v2 = static_cast<uint32_t>(g_component->arg_u32(args, 2));
  const napi_value* v3 = reinterpret_cast<const napi_value*>(g_component->arg_pointer(args, 3));
  napi_value* v4 = reinterpret_cast<napi_value*>(g_component->arg_pointer(args, 4));
  int32_t rc = napi_new_instance(v0, v1, v2, v3, v4);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_new_instanceFast(void* p, uint64_t* p0, uint64_t* p1, uint32_t p2, uint64_t* p3, uint64_t* p4) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value v1 = reinterpret_cast<napi_value>(p1);
  uint32_t v2 = p2;
  const napi_value* v3 = reinterpret_cast<const napi_value*>(p3);
  napi_value* v4 = reinterpret_cast<napi_value*>(p4);
  return napi_new_instance(v0, v1, v2, v3, v4);
}
static const component_type_t napi_new_instance_params[5] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_new_instance_def = {
  "napi_new_instance",
  reinterpret_cast<void*>(&napi_new_instanceFast),
  napi_new_instanceSlow,
  COMPONENT_TYPE_I32,
  5,
  napi_new_instance_params,
  true
};

static void napi_create_bufferSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  uint32_t v1 = static_cast<uint32_t>(g_component->arg_u32(args, 1));
  void** v2 = reinterpret_cast<void**>(g_component->arg_pointer(args, 2));
  napi_value* v3 = reinterpret_cast<napi_value*>(g_component->arg_pointer(args, 3));
  int32_t rc = napi_create_buffer(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_create_bufferFast(void* p, uint64_t* p0, uint32_t p1, uint64_t* p2, uint64_t* p3) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  uint32_t v1 = p1;
  void** v2 = reinterpret_cast<void**>(p2);
  napi_value* v3 = reinterpret_cast<napi_value*>(p3);
  return napi_create_buffer(v0, v1, v2, v3);
}
static const component_type_t napi_create_buffer_params[4] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_create_buffer_def = {
  "napi_create_buffer",
  reinterpret_cast<void*>(&napi_create_bufferFast),
  napi_create_bufferSlow,
  COMPONENT_TYPE_I32,
  4,
  napi_create_buffer_params,
  true
};

static void napi_create_buffer_copySlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  uint32_t v1 = static_cast<uint32_t>(g_component->arg_u32(args, 1));
  const void* v2 = reinterpret_cast<const void*>(g_component->arg_pointer(args, 2));
  void** v3 = reinterpret_cast<void**>(g_component->arg_pointer(args, 3));
  napi_value* v4 = reinterpret_cast<napi_value*>(g_component->arg_pointer(args, 4));
  int32_t rc = napi_create_buffer_copy(v0, v1, v2, v3, v4);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_create_buffer_copyFast(void* p, uint64_t* p0, uint32_t p1, uint64_t* p2, uint64_t* p3, uint64_t* p4) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  uint32_t v1 = p1;
  const void* v2 = reinterpret_cast<const void*>(p2);
  void** v3 = reinterpret_cast<void**>(p3);
  napi_value* v4 = reinterpret_cast<napi_value*>(p4);
  return napi_create_buffer_copy(v0, v1, v2, v3, v4);
}
static const component_type_t napi_create_buffer_copy_params[5] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_create_buffer_copy_def = {
  "napi_create_buffer_copy",
  reinterpret_cast<void*>(&napi_create_buffer_copyFast),
  napi_create_buffer_copySlow,
  COMPONENT_TYPE_I32,
  5,
  napi_create_buffer_copy_params,
  true
};

static void napi_create_external_bufferSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  uint32_t v1 = static_cast<uint32_t>(g_component->arg_u32(args, 1));
  void* v2 = reinterpret_cast<void*>(g_component->arg_pointer(args, 2));
  napi_finalize v3 = reinterpret_cast<napi_finalize>(g_component->arg_pointer(args, 3));
  void* v4 = reinterpret_cast<void*>(g_component->arg_pointer(args, 4));
  napi_value* v5 = reinterpret_cast<napi_value*>(g_component->arg_pointer(args, 5));
  int32_t rc = napi_create_external_buffer(v0, v1, v2, v3, v4, v5);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_create_external_bufferFast(void* p, uint64_t* p0, uint32_t p1, uint64_t* p2, uint64_t* p3, uint64_t* p4, uint64_t* p5) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  uint32_t v1 = p1;
  void* v2 = reinterpret_cast<void*>(p2);
  napi_finalize v3 = reinterpret_cast<napi_finalize>(p3);
  void* v4 = reinterpret_cast<void*>(p4);
  napi_value* v5 = reinterpret_cast<napi_value*>(p5);
  return napi_create_external_buffer(v0, v1, v2, v3, v4, v5);
}
static const component_type_t napi_create_external_buffer_params[6] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_create_external_buffer_def = {
  "napi_create_external_buffer",
  reinterpret_cast<void*>(&napi_create_external_bufferFast),
  napi_create_external_bufferSlow,
  COMPONENT_TYPE_I32,
  6,
  napi_create_external_buffer_params,
  true
};

static void napi_get_buffer_infoSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value v1 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 1));
  void** v2 = reinterpret_cast<void**>(g_component->arg_pointer(args, 2));
  size_t* v3 = reinterpret_cast<size_t*>(g_component->arg_pointer(args, 3));
  int32_t rc = napi_get_buffer_info(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_get_buffer_infoFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2, uint64_t* p3) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value v1 = reinterpret_cast<napi_value>(p1);
  void** v2 = reinterpret_cast<void**>(p2);
  size_t* v3 = reinterpret_cast<size_t*>(p3);
  return napi_get_buffer_info(v0, v1, v2, v3);
}
static const component_type_t napi_get_buffer_info_params[4] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_get_buffer_info_def = {
  "napi_get_buffer_info",
  reinterpret_cast<void*>(&napi_get_buffer_infoFast),
  napi_get_buffer_infoSlow,
  COMPONENT_TYPE_I32,
  4,
  napi_get_buffer_info_params,
  true
};

static void napi_create_arraybufferSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  uint32_t v1 = static_cast<uint32_t>(g_component->arg_u32(args, 1));
  void** v2 = reinterpret_cast<void**>(g_component->arg_pointer(args, 2));
  napi_value* v3 = reinterpret_cast<napi_value*>(g_component->arg_pointer(args, 3));
  int32_t rc = napi_create_arraybuffer(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_create_arraybufferFast(void* p, uint64_t* p0, uint32_t p1, uint64_t* p2, uint64_t* p3) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  uint32_t v1 = p1;
  void** v2 = reinterpret_cast<void**>(p2);
  napi_value* v3 = reinterpret_cast<napi_value*>(p3);
  return napi_create_arraybuffer(v0, v1, v2, v3);
}
static const component_type_t napi_create_arraybuffer_params[4] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_create_arraybuffer_def = {
  "napi_create_arraybuffer",
  reinterpret_cast<void*>(&napi_create_arraybufferFast),
  napi_create_arraybufferSlow,
  COMPONENT_TYPE_I32,
  4,
  napi_create_arraybuffer_params,
  true
};

static void napi_get_arraybuffer_infoSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value v1 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 1));
  void** v2 = reinterpret_cast<void**>(g_component->arg_pointer(args, 2));
  size_t* v3 = reinterpret_cast<size_t*>(g_component->arg_pointer(args, 3));
  int32_t rc = napi_get_arraybuffer_info(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_get_arraybuffer_infoFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2, uint64_t* p3) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value v1 = reinterpret_cast<napi_value>(p1);
  void** v2 = reinterpret_cast<void**>(p2);
  size_t* v3 = reinterpret_cast<size_t*>(p3);
  return napi_get_arraybuffer_info(v0, v1, v2, v3);
}
static const component_type_t napi_get_arraybuffer_info_params[4] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_get_arraybuffer_info_def = {
  "napi_get_arraybuffer_info",
  reinterpret_cast<void*>(&napi_get_arraybuffer_infoFast),
  napi_get_arraybuffer_infoSlow,
  COMPONENT_TYPE_I32,
  4,
  napi_get_arraybuffer_info_params,
  true
};

static void napi_create_typedarraySlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  int32_t v1 = static_cast<int32_t>(g_component->arg_i32(args, 1));
  uint32_t v2 = static_cast<uint32_t>(g_component->arg_u32(args, 2));
  napi_value v3 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 3));
  uint32_t v4 = static_cast<uint32_t>(g_component->arg_u32(args, 4));
  napi_value* v5 = reinterpret_cast<napi_value*>(g_component->arg_pointer(args, 5));
  int32_t rc = napi_create_typedarray(v0, v1, v2, v3, v4, v5);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_create_typedarrayFast(void* p, uint64_t* p0, int32_t p1, uint32_t p2, uint64_t* p3, uint32_t p4, uint64_t* p5) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  int32_t v1 = p1;
  uint32_t v2 = p2;
  napi_value v3 = reinterpret_cast<napi_value>(p3);
  uint32_t v4 = p4;
  napi_value* v5 = reinterpret_cast<napi_value*>(p5);
  return napi_create_typedarray(v0, v1, v2, v3, v4, v5);
}
static const component_type_t napi_create_typedarray_params[6] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_create_typedarray_def = {
  "napi_create_typedarray",
  reinterpret_cast<void*>(&napi_create_typedarrayFast),
  napi_create_typedarraySlow,
  COMPONENT_TYPE_I32,
  6,
  napi_create_typedarray_params,
  true
};

static void napi_get_typedarray_infoSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value v1 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 1));
  napi_typedarray_type* v2 = reinterpret_cast<napi_typedarray_type*>(g_component->arg_pointer(args, 2));
  size_t* v3 = reinterpret_cast<size_t*>(g_component->arg_pointer(args, 3));
  void** v4 = reinterpret_cast<void**>(g_component->arg_pointer(args, 4));
  napi_value* v5 = reinterpret_cast<napi_value*>(g_component->arg_pointer(args, 5));
  size_t* v6 = reinterpret_cast<size_t*>(g_component->arg_pointer(args, 6));
  int32_t rc = napi_get_typedarray_info(v0, v1, v2, v3, v4, v5, v6);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_get_typedarray_infoFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2, uint64_t* p3, uint64_t* p4, uint64_t* p5, uint64_t* p6) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value v1 = reinterpret_cast<napi_value>(p1);
  napi_typedarray_type* v2 = reinterpret_cast<napi_typedarray_type*>(p2);
  size_t* v3 = reinterpret_cast<size_t*>(p3);
  void** v4 = reinterpret_cast<void**>(p4);
  napi_value* v5 = reinterpret_cast<napi_value*>(p5);
  size_t* v6 = reinterpret_cast<size_t*>(p6);
  return napi_get_typedarray_info(v0, v1, v2, v3, v4, v5, v6);
}
static const component_type_t napi_get_typedarray_info_params[7] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_get_typedarray_info_def = {
  "napi_get_typedarray_info",
  reinterpret_cast<void*>(&napi_get_typedarray_infoFast),
  napi_get_typedarray_infoSlow,
  COMPONENT_TYPE_I32,
  7,
  napi_get_typedarray_info_params,
  true
};

static void napi_create_externalSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  void* v1 = reinterpret_cast<void*>(g_component->arg_pointer(args, 1));
  napi_finalize v2 = reinterpret_cast<napi_finalize>(g_component->arg_pointer(args, 2));
  void* v3 = reinterpret_cast<void*>(g_component->arg_pointer(args, 3));
  napi_value* v4 = reinterpret_cast<napi_value*>(g_component->arg_pointer(args, 4));
  int32_t rc = napi_create_external(v0, v1, v2, v3, v4);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_create_externalFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2, uint64_t* p3, uint64_t* p4) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  void* v1 = reinterpret_cast<void*>(p1);
  napi_finalize v2 = reinterpret_cast<napi_finalize>(p2);
  void* v3 = reinterpret_cast<void*>(p3);
  napi_value* v4 = reinterpret_cast<napi_value*>(p4);
  return napi_create_external(v0, v1, v2, v3, v4);
}
static const component_type_t napi_create_external_params[5] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_create_external_def = {
  "napi_create_external",
  reinterpret_cast<void*>(&napi_create_externalFast),
  napi_create_externalSlow,
  COMPONENT_TYPE_I32,
  5,
  napi_create_external_params,
  true
};

static void napi_get_value_externalSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value v1 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 1));
  void** v2 = reinterpret_cast<void**>(g_component->arg_pointer(args, 2));
  int32_t rc = napi_get_value_external(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_get_value_externalFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value v1 = reinterpret_cast<napi_value>(p1);
  void** v2 = reinterpret_cast<void**>(p2);
  return napi_get_value_external(v0, v1, v2);
}
static const component_type_t napi_get_value_external_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_get_value_external_def = {
  "napi_get_value_external",
  reinterpret_cast<void*>(&napi_get_value_externalFast),
  napi_get_value_externalSlow,
  COMPONENT_TYPE_I32,
  3,
  napi_get_value_external_params,
  true
};

static void napi_wrapSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value v1 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 1));
  void* v2 = reinterpret_cast<void*>(g_component->arg_pointer(args, 2));
  napi_finalize v3 = reinterpret_cast<napi_finalize>(g_component->arg_pointer(args, 3));
  void* v4 = reinterpret_cast<void*>(g_component->arg_pointer(args, 4));
  napi_ref* v5 = reinterpret_cast<napi_ref*>(g_component->arg_pointer(args, 5));
  int32_t rc = napi_wrap(v0, v1, v2, v3, v4, v5);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_wrapFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2, uint64_t* p3, uint64_t* p4, uint64_t* p5) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value v1 = reinterpret_cast<napi_value>(p1);
  void* v2 = reinterpret_cast<void*>(p2);
  napi_finalize v3 = reinterpret_cast<napi_finalize>(p3);
  void* v4 = reinterpret_cast<void*>(p4);
  napi_ref* v5 = reinterpret_cast<napi_ref*>(p5);
  return napi_wrap(v0, v1, v2, v3, v4, v5);
}
static const component_type_t napi_wrap_params[6] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_wrap_def = {
  "napi_wrap",
  reinterpret_cast<void*>(&napi_wrapFast),
  napi_wrapSlow,
  COMPONENT_TYPE_I32,
  6,
  napi_wrap_params,
  true
};

static void napi_unwrapSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value v1 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 1));
  void** v2 = reinterpret_cast<void**>(g_component->arg_pointer(args, 2));
  int32_t rc = napi_unwrap(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_unwrapFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value v1 = reinterpret_cast<napi_value>(p1);
  void** v2 = reinterpret_cast<void**>(p2);
  return napi_unwrap(v0, v1, v2);
}
static const component_type_t napi_unwrap_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_unwrap_def = {
  "napi_unwrap",
  reinterpret_cast<void*>(&napi_unwrapFast),
  napi_unwrapSlow,
  COMPONENT_TYPE_I32,
  3,
  napi_unwrap_params,
  true
};

static void napi_remove_wrapSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value v1 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 1));
  void** v2 = reinterpret_cast<void**>(g_component->arg_pointer(args, 2));
  int32_t rc = napi_remove_wrap(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_remove_wrapFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value v1 = reinterpret_cast<napi_value>(p1);
  void** v2 = reinterpret_cast<void**>(p2);
  return napi_remove_wrap(v0, v1, v2);
}
static const component_type_t napi_remove_wrap_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_remove_wrap_def = {
  "napi_remove_wrap",
  reinterpret_cast<void*>(&napi_remove_wrapFast),
  napi_remove_wrapSlow,
  COMPONENT_TYPE_I32,
  3,
  napi_remove_wrap_params,
  true
};

static void napi_throwSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value v1 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 1));
  int32_t rc = napi_throw(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_throwFast(void* p, uint64_t* p0, uint64_t* p1) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value v1 = reinterpret_cast<napi_value>(p1);
  return napi_throw(v0, v1);
}
static const component_type_t napi_throw_params[2] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_throw_def = {
  "napi_throw",
  reinterpret_cast<void*>(&napi_throwFast),
  napi_throwSlow,
  COMPONENT_TYPE_I32,
  2,
  napi_throw_params,
  true
};

static void napi_throw_errorSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  const char* v1 = reinterpret_cast<const char*>(g_component->arg_pointer(args, 1));
  const char* v2 = reinterpret_cast<const char*>(g_component->arg_pointer(args, 2));
  int32_t rc = napi_throw_error(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_throw_errorFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  const char* v1 = reinterpret_cast<const char*>(p1);
  const char* v2 = reinterpret_cast<const char*>(p2);
  return napi_throw_error(v0, v1, v2);
}
static const component_type_t napi_throw_error_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_throw_error_def = {
  "napi_throw_error",
  reinterpret_cast<void*>(&napi_throw_errorFast),
  napi_throw_errorSlow,
  COMPONENT_TYPE_I32,
  3,
  napi_throw_error_params,
  true
};

static void napi_throw_type_errorSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  const char* v1 = reinterpret_cast<const char*>(g_component->arg_pointer(args, 1));
  const char* v2 = reinterpret_cast<const char*>(g_component->arg_pointer(args, 2));
  int32_t rc = napi_throw_type_error(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_throw_type_errorFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  const char* v1 = reinterpret_cast<const char*>(p1);
  const char* v2 = reinterpret_cast<const char*>(p2);
  return napi_throw_type_error(v0, v1, v2);
}
static const component_type_t napi_throw_type_error_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_throw_type_error_def = {
  "napi_throw_type_error",
  reinterpret_cast<void*>(&napi_throw_type_errorFast),
  napi_throw_type_errorSlow,
  COMPONENT_TYPE_I32,
  3,
  napi_throw_type_error_params,
  true
};

static void napi_throw_range_errorSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  const char* v1 = reinterpret_cast<const char*>(g_component->arg_pointer(args, 1));
  const char* v2 = reinterpret_cast<const char*>(g_component->arg_pointer(args, 2));
  int32_t rc = napi_throw_range_error(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_throw_range_errorFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  const char* v1 = reinterpret_cast<const char*>(p1);
  const char* v2 = reinterpret_cast<const char*>(p2);
  return napi_throw_range_error(v0, v1, v2);
}
static const component_type_t napi_throw_range_error_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_throw_range_error_def = {
  "napi_throw_range_error",
  reinterpret_cast<void*>(&napi_throw_range_errorFast),
  napi_throw_range_errorSlow,
  COMPONENT_TYPE_I32,
  3,
  napi_throw_range_error_params,
  true
};

static void napi_create_errorSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value v1 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 1));
  napi_value v2 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 2));
  napi_value* v3 = reinterpret_cast<napi_value*>(g_component->arg_pointer(args, 3));
  int32_t rc = napi_create_error(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_create_errorFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2, uint64_t* p3) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value v1 = reinterpret_cast<napi_value>(p1);
  napi_value v2 = reinterpret_cast<napi_value>(p2);
  napi_value* v3 = reinterpret_cast<napi_value*>(p3);
  return napi_create_error(v0, v1, v2, v3);
}
static const component_type_t napi_create_error_params[4] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_create_error_def = {
  "napi_create_error",
  reinterpret_cast<void*>(&napi_create_errorFast),
  napi_create_errorSlow,
  COMPONENT_TYPE_I32,
  4,
  napi_create_error_params,
  true
};

static void napi_create_type_errorSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value v1 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 1));
  napi_value v2 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 2));
  napi_value* v3 = reinterpret_cast<napi_value*>(g_component->arg_pointer(args, 3));
  int32_t rc = napi_create_type_error(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_create_type_errorFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2, uint64_t* p3) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value v1 = reinterpret_cast<napi_value>(p1);
  napi_value v2 = reinterpret_cast<napi_value>(p2);
  napi_value* v3 = reinterpret_cast<napi_value*>(p3);
  return napi_create_type_error(v0, v1, v2, v3);
}
static const component_type_t napi_create_type_error_params[4] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_create_type_error_def = {
  "napi_create_type_error",
  reinterpret_cast<void*>(&napi_create_type_errorFast),
  napi_create_type_errorSlow,
  COMPONENT_TYPE_I32,
  4,
  napi_create_type_error_params,
  true
};

static void napi_create_range_errorSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value v1 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 1));
  napi_value v2 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 2));
  napi_value* v3 = reinterpret_cast<napi_value*>(g_component->arg_pointer(args, 3));
  int32_t rc = napi_create_range_error(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_create_range_errorFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2, uint64_t* p3) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value v1 = reinterpret_cast<napi_value>(p1);
  napi_value v2 = reinterpret_cast<napi_value>(p2);
  napi_value* v3 = reinterpret_cast<napi_value*>(p3);
  return napi_create_range_error(v0, v1, v2, v3);
}
static const component_type_t napi_create_range_error_params[4] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_create_range_error_def = {
  "napi_create_range_error",
  reinterpret_cast<void*>(&napi_create_range_errorFast),
  napi_create_range_errorSlow,
  COMPONENT_TYPE_I32,
  4,
  napi_create_range_error_params,
  true
};

static void napi_get_and_clear_last_exceptionSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value* v1 = reinterpret_cast<napi_value*>(g_component->arg_pointer(args, 1));
  int32_t rc = napi_get_and_clear_last_exception(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_get_and_clear_last_exceptionFast(void* p, uint64_t* p0, uint64_t* p1) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value* v1 = reinterpret_cast<napi_value*>(p1);
  return napi_get_and_clear_last_exception(v0, v1);
}
static const component_type_t napi_get_and_clear_last_exception_params[2] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_get_and_clear_last_exception_def = {
  "napi_get_and_clear_last_exception",
  reinterpret_cast<void*>(&napi_get_and_clear_last_exceptionFast),
  napi_get_and_clear_last_exceptionSlow,
  COMPONENT_TYPE_I32,
  2,
  napi_get_and_clear_last_exception_params,
  true
};

static void napi_is_exception_pendingSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  bool* v1 = reinterpret_cast<bool*>(g_component->arg_pointer(args, 1));
  int32_t rc = napi_is_exception_pending(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_is_exception_pendingFast(void* p, uint64_t* p0, uint64_t* p1) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  bool* v1 = reinterpret_cast<bool*>(p1);
  return napi_is_exception_pending(v0, v1);
}
static const component_type_t napi_is_exception_pending_params[2] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_is_exception_pending_def = {
  "napi_is_exception_pending",
  reinterpret_cast<void*>(&napi_is_exception_pendingFast),
  napi_is_exception_pendingSlow,
  COMPONENT_TYPE_I32,
  2,
  napi_is_exception_pending_params,
  true
};

static void napi_get_last_error_infoSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  const napi_extended_error_info** v1 = reinterpret_cast<const napi_extended_error_info**>(g_component->arg_pointer(args, 1));
  int32_t rc = napi_get_last_error_info(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_get_last_error_infoFast(void* p, uint64_t* p0, uint64_t* p1) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  const napi_extended_error_info** v1 = reinterpret_cast<const napi_extended_error_info**>(p1);
  return napi_get_last_error_info(v0, v1);
}
static const component_type_t napi_get_last_error_info_params[2] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_get_last_error_info_def = {
  "napi_get_last_error_info",
  reinterpret_cast<void*>(&napi_get_last_error_infoFast),
  napi_get_last_error_infoSlow,
  COMPONENT_TYPE_I32,
  2,
  napi_get_last_error_info_params,
  true
};

static void napi_create_referenceSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value v1 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 1));
  uint32_t v2 = static_cast<uint32_t>(g_component->arg_u32(args, 2));
  napi_ref* v3 = reinterpret_cast<napi_ref*>(g_component->arg_pointer(args, 3));
  int32_t rc = napi_create_reference(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_create_referenceFast(void* p, uint64_t* p0, uint64_t* p1, uint32_t p2, uint64_t* p3) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value v1 = reinterpret_cast<napi_value>(p1);
  uint32_t v2 = p2;
  napi_ref* v3 = reinterpret_cast<napi_ref*>(p3);
  return napi_create_reference(v0, v1, v2, v3);
}
static const component_type_t napi_create_reference_params[4] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_create_reference_def = {
  "napi_create_reference",
  reinterpret_cast<void*>(&napi_create_referenceFast),
  napi_create_referenceSlow,
  COMPONENT_TYPE_I32,
  4,
  napi_create_reference_params,
  true
};

static void napi_delete_referenceSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_ref v1 = reinterpret_cast<napi_ref>(g_component->arg_pointer(args, 1));
  int32_t rc = napi_delete_reference(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_delete_referenceFast(void* p, uint64_t* p0, uint64_t* p1) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_ref v1 = reinterpret_cast<napi_ref>(p1);
  return napi_delete_reference(v0, v1);
}
static const component_type_t napi_delete_reference_params[2] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_delete_reference_def = {
  "napi_delete_reference",
  reinterpret_cast<void*>(&napi_delete_referenceFast),
  napi_delete_referenceSlow,
  COMPONENT_TYPE_I32,
  2,
  napi_delete_reference_params,
  true
};

static void napi_reference_refSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_ref v1 = reinterpret_cast<napi_ref>(g_component->arg_pointer(args, 1));
  uint32_t* v2 = reinterpret_cast<uint32_t*>(g_component->arg_pointer(args, 2));
  int32_t rc = napi_reference_ref(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_reference_refFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_ref v1 = reinterpret_cast<napi_ref>(p1);
  uint32_t* v2 = reinterpret_cast<uint32_t*>(p2);
  return napi_reference_ref(v0, v1, v2);
}
static const component_type_t napi_reference_ref_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_reference_ref_def = {
  "napi_reference_ref",
  reinterpret_cast<void*>(&napi_reference_refFast),
  napi_reference_refSlow,
  COMPONENT_TYPE_I32,
  3,
  napi_reference_ref_params,
  true
};

static void napi_reference_unrefSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_ref v1 = reinterpret_cast<napi_ref>(g_component->arg_pointer(args, 1));
  uint32_t* v2 = reinterpret_cast<uint32_t*>(g_component->arg_pointer(args, 2));
  int32_t rc = napi_reference_unref(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_reference_unrefFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_ref v1 = reinterpret_cast<napi_ref>(p1);
  uint32_t* v2 = reinterpret_cast<uint32_t*>(p2);
  return napi_reference_unref(v0, v1, v2);
}
static const component_type_t napi_reference_unref_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_reference_unref_def = {
  "napi_reference_unref",
  reinterpret_cast<void*>(&napi_reference_unrefFast),
  napi_reference_unrefSlow,
  COMPONENT_TYPE_I32,
  3,
  napi_reference_unref_params,
  true
};

static void napi_get_reference_valueSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_ref v1 = reinterpret_cast<napi_ref>(g_component->arg_pointer(args, 1));
  napi_value* v2 = reinterpret_cast<napi_value*>(g_component->arg_pointer(args, 2));
  int32_t rc = napi_get_reference_value(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_get_reference_valueFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_ref v1 = reinterpret_cast<napi_ref>(p1);
  napi_value* v2 = reinterpret_cast<napi_value*>(p2);
  return napi_get_reference_value(v0, v1, v2);
}
static const component_type_t napi_get_reference_value_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_get_reference_value_def = {
  "napi_get_reference_value",
  reinterpret_cast<void*>(&napi_get_reference_valueFast),
  napi_get_reference_valueSlow,
  COMPONENT_TYPE_I32,
  3,
  napi_get_reference_value_params,
  true
};

static void napi_set_instance_dataSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  void* v1 = reinterpret_cast<void*>(g_component->arg_pointer(args, 1));
  napi_finalize v2 = reinterpret_cast<napi_finalize>(g_component->arg_pointer(args, 2));
  void* v3 = reinterpret_cast<void*>(g_component->arg_pointer(args, 3));
  int32_t rc = napi_set_instance_data(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_set_instance_dataFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2, uint64_t* p3) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  void* v1 = reinterpret_cast<void*>(p1);
  napi_finalize v2 = reinterpret_cast<napi_finalize>(p2);
  void* v3 = reinterpret_cast<void*>(p3);
  return napi_set_instance_data(v0, v1, v2, v3);
}
static const component_type_t napi_set_instance_data_params[4] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_set_instance_data_def = {
  "napi_set_instance_data",
  reinterpret_cast<void*>(&napi_set_instance_dataFast),
  napi_set_instance_dataSlow,
  COMPONENT_TYPE_I32,
  4,
  napi_set_instance_data_params,
  true
};

static void napi_get_instance_dataSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  void** v1 = reinterpret_cast<void**>(g_component->arg_pointer(args, 1));
  int32_t rc = napi_get_instance_data(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_get_instance_dataFast(void* p, uint64_t* p0, uint64_t* p1) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  void** v1 = reinterpret_cast<void**>(p1);
  return napi_get_instance_data(v0, v1);
}
static const component_type_t napi_get_instance_data_params[2] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_get_instance_data_def = {
  "napi_get_instance_data",
  reinterpret_cast<void*>(&napi_get_instance_dataFast),
  napi_get_instance_dataSlow,
  COMPONENT_TYPE_I32,
  2,
  napi_get_instance_data_params,
  true
};

static void napi_create_promiseSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_deferred* v1 = reinterpret_cast<napi_deferred*>(g_component->arg_pointer(args, 1));
  napi_value* v2 = reinterpret_cast<napi_value*>(g_component->arg_pointer(args, 2));
  int32_t rc = napi_create_promise(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_create_promiseFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_deferred* v1 = reinterpret_cast<napi_deferred*>(p1);
  napi_value* v2 = reinterpret_cast<napi_value*>(p2);
  return napi_create_promise(v0, v1, v2);
}
static const component_type_t napi_create_promise_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_create_promise_def = {
  "napi_create_promise",
  reinterpret_cast<void*>(&napi_create_promiseFast),
  napi_create_promiseSlow,
  COMPONENT_TYPE_I32,
  3,
  napi_create_promise_params,
  true
};

static void napi_resolve_deferredSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_deferred v1 = reinterpret_cast<napi_deferred>(g_component->arg_pointer(args, 1));
  napi_value v2 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 2));
  int32_t rc = napi_resolve_deferred(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_resolve_deferredFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_deferred v1 = reinterpret_cast<napi_deferred>(p1);
  napi_value v2 = reinterpret_cast<napi_value>(p2);
  return napi_resolve_deferred(v0, v1, v2);
}
static const component_type_t napi_resolve_deferred_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_resolve_deferred_def = {
  "napi_resolve_deferred",
  reinterpret_cast<void*>(&napi_resolve_deferredFast),
  napi_resolve_deferredSlow,
  COMPONENT_TYPE_I32,
  3,
  napi_resolve_deferred_params,
  true
};

static void napi_reject_deferredSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_deferred v1 = reinterpret_cast<napi_deferred>(g_component->arg_pointer(args, 1));
  napi_value v2 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 2));
  int32_t rc = napi_reject_deferred(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_reject_deferredFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_deferred v1 = reinterpret_cast<napi_deferred>(p1);
  napi_value v2 = reinterpret_cast<napi_value>(p2);
  return napi_reject_deferred(v0, v1, v2);
}
static const component_type_t napi_reject_deferred_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_reject_deferred_def = {
  "napi_reject_deferred",
  reinterpret_cast<void*>(&napi_reject_deferredFast),
  napi_reject_deferredSlow,
  COMPONENT_TYPE_I32,
  3,
  napi_reject_deferred_params,
  true
};

static void napi_create_async_workSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_value v1 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 1));
  napi_value v2 = reinterpret_cast<napi_value>(g_component->arg_pointer(args, 2));
  napi_async_execute_callback v3 = reinterpret_cast<napi_async_execute_callback>(g_component->arg_pointer(args, 3));
  napi_async_complete_callback v4 = reinterpret_cast<napi_async_complete_callback>(g_component->arg_pointer(args, 4));
  void* v5 = reinterpret_cast<void*>(g_component->arg_pointer(args, 5));
  napi_async_work* v6 = reinterpret_cast<napi_async_work*>(g_component->arg_pointer(args, 6));
  int32_t rc = napi_create_async_work(v0, v1, v2, v3, v4, v5, v6);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_create_async_workFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2, uint64_t* p3, uint64_t* p4, uint64_t* p5, uint64_t* p6) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_value v1 = reinterpret_cast<napi_value>(p1);
  napi_value v2 = reinterpret_cast<napi_value>(p2);
  napi_async_execute_callback v3 = reinterpret_cast<napi_async_execute_callback>(p3);
  napi_async_complete_callback v4 = reinterpret_cast<napi_async_complete_callback>(p4);
  void* v5 = reinterpret_cast<void*>(p5);
  napi_async_work* v6 = reinterpret_cast<napi_async_work*>(p6);
  return napi_create_async_work(v0, v1, v2, v3, v4, v5, v6);
}
static const component_type_t napi_create_async_work_params[7] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_create_async_work_def = {
  "napi_create_async_work",
  reinterpret_cast<void*>(&napi_create_async_workFast),
  napi_create_async_workSlow,
  COMPONENT_TYPE_I32,
  7,
  napi_create_async_work_params,
  true
};

static void napi_delete_async_workSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_async_work v1 = reinterpret_cast<napi_async_work>(g_component->arg_pointer(args, 1));
  int32_t rc = napi_delete_async_work(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_delete_async_workFast(void* p, uint64_t* p0, uint64_t* p1) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_async_work v1 = reinterpret_cast<napi_async_work>(p1);
  return napi_delete_async_work(v0, v1);
}
static const component_type_t napi_delete_async_work_params[2] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_delete_async_work_def = {
  "napi_delete_async_work",
  reinterpret_cast<void*>(&napi_delete_async_workFast),
  napi_delete_async_workSlow,
  COMPONENT_TYPE_I32,
  2,
  napi_delete_async_work_params,
  true
};

static void napi_queue_async_workSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_async_work v1 = reinterpret_cast<napi_async_work>(g_component->arg_pointer(args, 1));
  int32_t rc = napi_queue_async_work(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_queue_async_workFast(void* p, uint64_t* p0, uint64_t* p1) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_async_work v1 = reinterpret_cast<napi_async_work>(p1);
  return napi_queue_async_work(v0, v1);
}
static const component_type_t napi_queue_async_work_params[2] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_queue_async_work_def = {
  "napi_queue_async_work",
  reinterpret_cast<void*>(&napi_queue_async_workFast),
  napi_queue_async_workSlow,
  COMPONENT_TYPE_I32,
  2,
  napi_queue_async_work_params,
  true
};

static void napi_cancel_async_workSlow(component_args_t* args) {
  napi_env v0 = reinterpret_cast<napi_env>(g_component->arg_pointer(args, 0));
  napi_async_work v1 = reinterpret_cast<napi_async_work>(g_component->arg_pointer(args, 1));
  int32_t rc = napi_cancel_async_work(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t napi_cancel_async_workFast(void* p, uint64_t* p0, uint64_t* p1) {
  napi_env v0 = reinterpret_cast<napi_env>(p0);
  napi_async_work v1 = reinterpret_cast<napi_async_work>(p1);
  return napi_cancel_async_work(v0, v1);
}
static const component_type_t napi_cancel_async_work_params[2] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t napi_cancel_async_work_def = {
  "napi_cancel_async_work",
  reinterpret_cast<void*>(&napi_cancel_async_workFast),
  napi_cancel_async_workSlow,
  COMPONENT_TYPE_I32,
  2,
  napi_cancel_async_work_params,
  true
};

static void node_module_registerSlow(component_args_t* args) {
  void* v0 = reinterpret_cast<void*>(g_component->arg_pointer(args, 0));
  node_module_register(v0);
  g_component->return_void(args);
}

static void node_module_registerFast(void* p, uint64_t* p0) {
  void* v0 = reinterpret_cast<void*>(p0);
  node_module_register(v0);
}
static const component_type_t node_module_register_params[1] = {
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t node_module_register_def = {
  "node_module_register",
  reinterpret_cast<void*>(&node_module_registerFast),
  node_module_registerSlow,
  COMPONENT_TYPE_VOID,
  1,
  node_module_register_params,
  true
};

#ifdef __linux__

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif


static int init_load_node_addon(component_env_t* env, component_module_t* target, const component_api_t* component) {
  g_component = component;
  component_module_t* mod = component->create_module(env, "load_node_addon");
  component->set_fast_method(mod, &load_def);
  component->set_fast_method(mod, &loadNodeAddon_def);
  component->set_fast_method(mod, &napi_open_handle_scope_def);
  component->set_fast_method(mod, &napi_close_handle_scope_def);
  component->set_fast_method(mod, &napi_open_escapable_handle_scope_def);
  component->set_fast_method(mod, &napi_close_escapable_handle_scope_def);
  component->set_fast_method(mod, &napi_escape_handle_def);
  component->set_fast_method(mod, &napi_get_undefined_def);
  component->set_fast_method(mod, &napi_get_null_def);
  component->set_fast_method(mod, &napi_get_global_def);
  component->set_fast_method(mod, &napi_get_boolean_def);
  component->set_fast_method(mod, &napi_create_int32_def);
  component->set_fast_method(mod, &napi_create_uint32_def);
  component->set_fast_method(mod, &napi_create_int64_def);
  component->set_fast_method(mod, &napi_create_double_def);
  component->set_fast_method(mod, &napi_create_string_utf8_def);
  component->set_fast_method(mod, &napi_get_value_bool_def);
  component->set_fast_method(mod, &napi_get_value_int32_def);
  component->set_fast_method(mod, &napi_get_value_uint32_def);
  component->set_fast_method(mod, &napi_get_value_int64_def);
  component->set_fast_method(mod, &napi_get_value_double_def);
  component->set_fast_method(mod, &napi_get_value_string_utf8_def);
  component->set_fast_method(mod, &napi_typeof_def);
  component->set_fast_method(mod, &napi_coerce_to_bool_def);
  component->set_fast_method(mod, &napi_coerce_to_number_def);
  component->set_fast_method(mod, &napi_coerce_to_object_def);
  component->set_fast_method(mod, &napi_coerce_to_string_def);
  component->set_fast_method(mod, &napi_is_array_def);
  component->set_fast_method(mod, &napi_is_buffer_def);
  component->set_fast_method(mod, &napi_is_error_def);
  component->set_fast_method(mod, &napi_is_promise_def);
  component->set_fast_method(mod, &napi_is_typedarray_def);
  component->set_fast_method(mod, &napi_create_object_def);
  component->set_fast_method(mod, &napi_create_array_def);
  component->set_fast_method(mod, &napi_create_array_with_length_def);
  component->set_fast_method(mod, &napi_get_property_names_def);
  component->set_fast_method(mod, &napi_set_property_def);
  component->set_fast_method(mod, &napi_get_property_def);
  component->set_fast_method(mod, &napi_has_property_def);
  component->set_fast_method(mod, &napi_delete_property_def);
  component->set_fast_method(mod, &napi_has_own_property_def);
  component->set_fast_method(mod, &napi_set_named_property_def);
  component->set_fast_method(mod, &napi_get_named_property_def);
  component->set_fast_method(mod, &napi_has_named_property_def);
  component->set_fast_method(mod, &napi_set_element_def);
  component->set_fast_method(mod, &napi_get_element_def);
  component->set_fast_method(mod, &napi_has_element_def);
  component->set_fast_method(mod, &napi_delete_element_def);
  component->set_fast_method(mod, &napi_define_properties_def);
  component->set_fast_method(mod, &napi_create_function_def);
  component->set_fast_method(mod, &napi_get_cb_info_def);
  component->set_fast_method(mod, &napi_call_function_def);
  component->set_fast_method(mod, &napi_new_instance_def);
  component->set_fast_method(mod, &napi_create_buffer_def);
  component->set_fast_method(mod, &napi_create_buffer_copy_def);
  component->set_fast_method(mod, &napi_create_external_buffer_def);
  component->set_fast_method(mod, &napi_get_buffer_info_def);
  component->set_fast_method(mod, &napi_create_arraybuffer_def);
  component->set_fast_method(mod, &napi_get_arraybuffer_info_def);
  component->set_fast_method(mod, &napi_create_typedarray_def);
  component->set_fast_method(mod, &napi_get_typedarray_info_def);
  component->set_fast_method(mod, &napi_create_external_def);
  component->set_fast_method(mod, &napi_get_value_external_def);
  component->set_fast_method(mod, &napi_wrap_def);
  component->set_fast_method(mod, &napi_unwrap_def);
  component->set_fast_method(mod, &napi_remove_wrap_def);
  component->set_fast_method(mod, &napi_throw_def);
  component->set_fast_method(mod, &napi_throw_error_def);
  component->set_fast_method(mod, &napi_throw_type_error_def);
  component->set_fast_method(mod, &napi_throw_range_error_def);
  component->set_fast_method(mod, &napi_create_error_def);
  component->set_fast_method(mod, &napi_create_type_error_def);
  component->set_fast_method(mod, &napi_create_range_error_def);
  component->set_fast_method(mod, &napi_get_and_clear_last_exception_def);
  component->set_fast_method(mod, &napi_is_exception_pending_def);
  component->set_fast_method(mod, &napi_get_last_error_info_def);
  component->set_fast_method(mod, &napi_create_reference_def);
  component->set_fast_method(mod, &napi_delete_reference_def);
  component->set_fast_method(mod, &napi_reference_ref_def);
  component->set_fast_method(mod, &napi_reference_unref_def);
  component->set_fast_method(mod, &napi_get_reference_value_def);
  component->set_fast_method(mod, &napi_set_instance_data_def);
  component->set_fast_method(mod, &napi_get_instance_data_def);
  component->set_fast_method(mod, &napi_create_promise_def);
  component->set_fast_method(mod, &napi_resolve_deferred_def);
  component->set_fast_method(mod, &napi_reject_deferred_def);
  component->set_fast_method(mod, &napi_create_async_work_def);
  component->set_fast_method(mod, &napi_delete_async_work_def);
  component->set_fast_method(mod, &napi_queue_async_work_def);
  component->set_fast_method(mod, &napi_cancel_async_work_def);
  component->set_fast_method(mod, &node_module_register_def);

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
  component->set_submodule(target, "load_node_addon", mod);

  return 0;
}

COMPONENT_MODULE(load_node_addon, init_load_node_addon)


