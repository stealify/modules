// [Auto-generated bindings by awesome-os-component]




#include <scheduler.h>






#include "binding.h"

static const component_api_t* g_component = nullptr;


#ifdef __linux__

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif


static void createSlow(component_args_t* args) {
  const scheduler_config_t* v0 = reinterpret_cast<const scheduler_config_t*>(g_component->arg_pointer(args, 0));
  void* rc = scheduler_create(v0);
  g_component->return_pointer(args, (void*)(rc));
}

static void createFast(void* p, uint64_t* p0, uint64_t* p_ret) {
  const scheduler_config_t* v0 = reinterpret_cast<const scheduler_config_t*>(p0);
  void* r = scheduler_create(v0);

  p_ret[0] = (uint64_t)r;
}
static const component_type_t create_params[2] = {
  COMPONENT_TYPE_POINTER,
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

static void startSlow(component_args_t* args) {
  scheduler_context_t* v0 = reinterpret_cast<scheduler_context_t*>(g_component->arg_pointer(args, 0));
  int32_t rc = scheduler_start(v0);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t startFast(void* p, uint64_t* p0) {
  scheduler_context_t* v0 = reinterpret_cast<scheduler_context_t*>(p0);
  return scheduler_start(v0);
}
static const component_type_t start_params[1] = {
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t start_def = {
  "start",
  reinterpret_cast<void*>(&startFast),
  startSlow,
  COMPONENT_TYPE_I32,
  1,
  start_params,
  true
};

static void stopSlow(component_args_t* args) {
  scheduler_context_t* v0 = reinterpret_cast<scheduler_context_t*>(g_component->arg_pointer(args, 0));
  int32_t rc = scheduler_stop(v0);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t stopFast(void* p, uint64_t* p0) {
  scheduler_context_t* v0 = reinterpret_cast<scheduler_context_t*>(p0);
  return scheduler_stop(v0);
}
static const component_type_t stop_params[1] = {
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t stop_def = {
  "stop",
  reinterpret_cast<void*>(&stopFast),
  stopSlow,
  COMPONENT_TYPE_I32,
  1,
  stop_params,
  true
};

static void destroySlow(component_args_t* args) {
  scheduler_context_t* v0 = reinterpret_cast<scheduler_context_t*>(g_component->arg_pointer(args, 0));
  scheduler_destroy(v0);
  g_component->return_void(args);
}

static void destroyFast(void* p, uint64_t* p0) {
  scheduler_context_t* v0 = reinterpret_cast<scheduler_context_t*>(p0);
  scheduler_destroy(v0);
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

static void cpu_countSlow(component_args_t* args) {

  uint32_t rc = scheduler_cpu_count();
  g_component->return_u32(args, static_cast<uint32_t>(rc));
}

static uint32_t cpu_countFast(void* p) {

  return scheduler_cpu_count();
}
static const component_fast_call_def_t cpu_count_def = {
  "cpu_count",
  reinterpret_cast<void*>(&cpu_countFast),
  cpu_countSlow,
  COMPONENT_TYPE_U32,
  0,
  nullptr,
  true
};

static void get_telemetrySlow(component_args_t* args) {
  scheduler_context_t* v0 = reinterpret_cast<scheduler_context_t*>(g_component->arg_pointer(args, 0));
  scheduler_telemetry_t* v1 = reinterpret_cast<scheduler_telemetry_t*>(g_component->arg_pointer(args, 1));
  int32_t rc = scheduler_get_telemetry(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t get_telemetryFast(void* p, uint64_t* p0, uint64_t* p1) {
  scheduler_context_t* v0 = reinterpret_cast<scheduler_context_t*>(p0);
  scheduler_telemetry_t* v1 = reinterpret_cast<scheduler_telemetry_t*>(p1);
  return scheduler_get_telemetry(v0, v1);
}
static const component_type_t get_telemetry_params[2] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t get_telemetry_def = {
  "get_telemetry",
  reinterpret_cast<void*>(&get_telemetryFast),
  get_telemetrySlow,
  COMPONENT_TYPE_I32,
  2,
  get_telemetry_params,
  true
};

static void dispatchSlow(component_args_t* args) {
  scheduler_context_t* v0 = reinterpret_cast<scheduler_context_t*>(g_component->arg_pointer(args, 0));
  uint32_t v1 = static_cast<uint32_t>(g_component->arg_u32(args, 1));
  void (*)(void*) v2 = reinterpret_cast<void (*)(void*)>(g_component->arg_pointer(args, 2));
  void* v3 = reinterpret_cast<void*>(g_component->arg_pointer(args, 3));
  int32_t rc = scheduler_dispatch(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t dispatchFast(void* p, uint64_t* p0, uint32_t p1, uint64_t* p2, uint64_t* p3) {
  scheduler_context_t* v0 = reinterpret_cast<scheduler_context_t*>(p0);
  uint32_t v1 = p1;
  void (*)(void*) v2 = reinterpret_cast<void (*)(void*)>(p2);
  void* v3 = reinterpret_cast<void*>(p3);
  return scheduler_dispatch(v0, v1, v2, v3);
}
static const component_type_t dispatch_params[4] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t dispatch_def = {
  "dispatch",
  reinterpret_cast<void*>(&dispatchFast),
  dispatchSlow,
  COMPONENT_TYPE_I32,
  4,
  dispatch_params,
  true
};

static void set_http_handlerSlow(component_args_t* args) {
  scheduler_context_t* v0 = reinterpret_cast<scheduler_context_t*>(g_component->arg_pointer(args, 0));
  http_request_handler_fn v1 = reinterpret_cast<http_request_handler_fn>(g_component->arg_pointer(args, 1));
  void* v2 = reinterpret_cast<void*>(g_component->arg_pointer(args, 2));
  int32_t rc = scheduler_set_http_handler(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t set_http_handlerFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2) {
  scheduler_context_t* v0 = reinterpret_cast<scheduler_context_t*>(p0);
  http_request_handler_fn v1 = reinterpret_cast<http_request_handler_fn>(p1);
  void* v2 = reinterpret_cast<void*>(p2);
  return scheduler_set_http_handler(v0, v1, v2);
}
static const component_type_t set_http_handler_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t set_http_handler_def = {
  "set_http_handler",
  reinterpret_cast<void*>(&set_http_handlerFast),
  set_http_handlerSlow,
  COMPONENT_TYPE_I32,
  3,
  set_http_handler_params,
  true
};

static void send_responseSlow(component_args_t* args) {
  http_request_t* v0 = reinterpret_cast<http_request_t*>(g_component->arg_pointer(args, 0));
  int32_t v1 = static_cast<int32_t>(g_component->arg_i32(args, 1));
  size_t v2_len = 0;
  const char* v2 = g_component->arg_string(args, 2, &v2_len);
  size_t v3_len = 0;
  const char* v3 = g_component->arg_string(args, 3, &v3_len);
  void* v4 = reinterpret_cast<void*>(g_component->arg_pointer(args, 4));
  uint32_t v5 = static_cast<uint32_t>(g_component->arg_u32(args, 5));
  int32_t rc = scheduler_send_response(v0, v1, v2, v3, v4, v5);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t send_responseFast(void* p, uint64_t* p0, int32_t p1, component_fast_string* const p2, component_fast_string* const p3, uint64_t* p4, uint32_t p5) {
  http_request_t* v0 = reinterpret_cast<http_request_t*>(p0);
  int32_t v1 = p1;
  component_fast_string* const v2 = p2;
  component_fast_string* const v3 = p3;
  void* v4 = reinterpret_cast<void*>(p4);
  uint32_t v5 = p5;
  return scheduler_send_response(v0, v1, v2->data, v3->data, v4, v5);
}
static const component_type_t send_response_params[6] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_BUFFER,
  COMPONENT_TYPE_U32
};
static const component_fast_call_def_t send_response_def = {
  "send_response",
  reinterpret_cast<void*>(&send_responseFast),
  send_responseSlow,
  COMPONENT_TYPE_I32,
  6,
  send_response_params,
  true
};

static void set_git_handlerSlow(component_args_t* args) {
  scheduler_context_t* v0 = reinterpret_cast<scheduler_context_t*>(g_component->arg_pointer(args, 0));
  git_request_handler_fn v1 = reinterpret_cast<git_request_handler_fn>(g_component->arg_pointer(args, 1));
  void* v2 = reinterpret_cast<void*>(g_component->arg_pointer(args, 2));
  int32_t rc = scheduler_set_git_handler(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t set_git_handlerFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2) {
  scheduler_context_t* v0 = reinterpret_cast<scheduler_context_t*>(p0);
  git_request_handler_fn v1 = reinterpret_cast<git_request_handler_fn>(p1);
  void* v2 = reinterpret_cast<void*>(p2);
  return scheduler_set_git_handler(v0, v1, v2);
}
static const component_type_t set_git_handler_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t set_git_handler_def = {
  "set_git_handler",
  reinterpret_cast<void*>(&set_git_handlerFast),
  set_git_handlerSlow,
  COMPONENT_TYPE_I32,
  3,
  set_git_handler_params,
  true
};

static void send_git_pkt_lineSlow(component_args_t* args) {
  git_request_t* v0 = reinterpret_cast<git_request_t*>(g_component->arg_pointer(args, 0));
  size_t v1_len = 0;
  const char* v1 = g_component->arg_string(args, 1, &v1_len);
  uint32_t v2 = static_cast<uint32_t>(g_component->arg_u32(args, 2));
  int32_t rc = scheduler_send_git_pkt_line(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t send_git_pkt_lineFast(void* p, uint64_t* p0, component_fast_string* const p1, uint32_t p2) {
  git_request_t* v0 = reinterpret_cast<git_request_t*>(p0);
  component_fast_string* const v1 = p1;
  uint32_t v2 = p2;
  return scheduler_send_git_pkt_line(v0, v1->data, v2);
}
static const component_type_t send_git_pkt_line_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_U32
};
static const component_fast_call_def_t send_git_pkt_line_def = {
  "send_git_pkt_line",
  reinterpret_cast<void*>(&send_git_pkt_lineFast),
  send_git_pkt_lineSlow,
  COMPONENT_TYPE_I32,
  3,
  send_git_pkt_line_params,
  true
};

static void send_git_flushSlow(component_args_t* args) {
  git_request_t* v0 = reinterpret_cast<git_request_t*>(g_component->arg_pointer(args, 0));
  int32_t rc = scheduler_send_git_flush(v0);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t send_git_flushFast(void* p, uint64_t* p0) {
  git_request_t* v0 = reinterpret_cast<git_request_t*>(p0);
  return scheduler_send_git_flush(v0);
}
static const component_type_t send_git_flush_params[1] = {
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t send_git_flush_def = {
  "send_git_flush",
  reinterpret_cast<void*>(&send_git_flushFast),
  send_git_flushSlow,
  COMPONENT_TYPE_I32,
  1,
  send_git_flush_params,
  true
};

static void set_mysql_handlerSlow(component_args_t* args) {
  scheduler_context_t* v0 = reinterpret_cast<scheduler_context_t*>(g_component->arg_pointer(args, 0));
  mysql_request_handler_fn v1 = reinterpret_cast<mysql_request_handler_fn>(g_component->arg_pointer(args, 1));
  void* v2 = reinterpret_cast<void*>(g_component->arg_pointer(args, 2));
  int32_t rc = scheduler_set_mysql_handler(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t set_mysql_handlerFast(void* p, uint64_t* p0, uint64_t* p1, uint64_t* p2) {
  scheduler_context_t* v0 = reinterpret_cast<scheduler_context_t*>(p0);
  mysql_request_handler_fn v1 = reinterpret_cast<mysql_request_handler_fn>(p1);
  void* v2 = reinterpret_cast<void*>(p2);
  return scheduler_set_mysql_handler(v0, v1, v2);
}
static const component_type_t set_mysql_handler_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t set_mysql_handler_def = {
  "set_mysql_handler",
  reinterpret_cast<void*>(&set_mysql_handlerFast),
  set_mysql_handlerSlow,
  COMPONENT_TYPE_I32,
  3,
  set_mysql_handler_params,
  true
};

static void send_mysql_okSlow(component_args_t* args) {
  mysql_request_t* v0 = reinterpret_cast<mysql_request_t*>(g_component->arg_pointer(args, 0));
  uint64_t v1 = static_cast<uint64_t>(g_component->arg_u64(args, 1));
  uint64_t v2 = static_cast<uint64_t>(g_component->arg_u64(args, 2));
  int32_t rc = scheduler_send_mysql_ok(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t send_mysql_okFast(void* p, uint64_t* p0, uint64_t p1, uint64_t p2) {
  mysql_request_t* v0 = reinterpret_cast<mysql_request_t*>(p0);
  uint64_t v1 = p1;
  uint64_t v2 = p2;
  return scheduler_send_mysql_ok(v0, v1, v2);
}
static const component_type_t send_mysql_ok_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U64,
  COMPONENT_TYPE_U64
};
static const component_fast_call_def_t send_mysql_ok_def = {
  "send_mysql_ok",
  reinterpret_cast<void*>(&send_mysql_okFast),
  send_mysql_okSlow,
  COMPONENT_TYPE_I32,
  3,
  send_mysql_ok_params,
  true
};

static void send_mysql_errorSlow(component_args_t* args) {
  mysql_request_t* v0 = reinterpret_cast<mysql_request_t*>(g_component->arg_pointer(args, 0));
  uint16_t v1 = static_cast<uint16_t>(g_component->arg_u32(args, 1));
  size_t v2_len = 0;
  const char* v2 = g_component->arg_string(args, 2, &v2_len);
  size_t v3_len = 0;
  const char* v3 = g_component->arg_string(args, 3, &v3_len);
  int32_t rc = scheduler_send_mysql_error(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t send_mysql_errorFast(void* p, uint64_t* p0, uint16_t p1, component_fast_string* const p2, component_fast_string* const p3) {
  mysql_request_t* v0 = reinterpret_cast<mysql_request_t*>(p0);
  uint16_t v1 = p1;
  component_fast_string* const v2 = p2;
  component_fast_string* const v3 = p3;
  return scheduler_send_mysql_error(v0, v1, v2->data, v3->data);
}
static const component_type_t send_mysql_error_params[4] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U16,
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_STRING
};
static const component_fast_call_def_t send_mysql_error_def = {
  "send_mysql_error",
  reinterpret_cast<void*>(&send_mysql_errorFast),
  send_mysql_errorSlow,
  COMPONENT_TYPE_I32,
  4,
  send_mysql_error_params,
  true
};

static void snapshot_createSlow(component_args_t* args) {
  scheduler_context_t* v0 = reinterpret_cast<scheduler_context_t*>(g_component->arg_pointer(args, 0));
  size_t v1_len = 0;
  const char* v1 = g_component->arg_string(args, 1, &v1_len);
  size_t v2_len = 0;
  const char* v2 = g_component->arg_string(args, 2, &v2_len);
  uint32_t v3 = static_cast<uint32_t>(g_component->arg_u32(args, 3));
  scheduler_snapshot_t* v4 = reinterpret_cast<scheduler_snapshot_t*>(g_component->arg_pointer(args, 4));
  int32_t rc = scheduler_snapshot_create(v0, v1, v2, v3, v4);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t snapshot_createFast(void* p, uint64_t* p0, component_fast_string* const p1, component_fast_string* const p2, uint32_t p3, uint64_t* p4) {
  scheduler_context_t* v0 = reinterpret_cast<scheduler_context_t*>(p0);
  component_fast_string* const v1 = p1;
  component_fast_string* const v2 = p2;
  uint32_t v3 = p3;
  scheduler_snapshot_t* v4 = reinterpret_cast<scheduler_snapshot_t*>(p4);
  return scheduler_snapshot_create(v0, v1->data, v2->data, v3, v4);
}
static const component_type_t snapshot_create_params[5] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t snapshot_create_def = {
  "snapshot_create",
  reinterpret_cast<void*>(&snapshot_createFast),
  snapshot_createSlow,
  COMPONENT_TYPE_I32,
  5,
  snapshot_create_params,
  true
};

static void snapshot_loadSlow(component_args_t* args) {
  scheduler_context_t* v0 = reinterpret_cast<scheduler_context_t*>(g_component->arg_pointer(args, 0));
  const scheduler_snapshot_t* v1 = reinterpret_cast<const scheduler_snapshot_t*>(g_component->arg_pointer(args, 1));
  int32_t rc = scheduler_snapshot_load(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t snapshot_loadFast(void* p, uint64_t* p0, uint64_t* p1) {
  scheduler_context_t* v0 = reinterpret_cast<scheduler_context_t*>(p0);
  const scheduler_snapshot_t* v1 = reinterpret_cast<const scheduler_snapshot_t*>(p1);
  return scheduler_snapshot_load(v0, v1);
}
static const component_type_t snapshot_load_params[2] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t snapshot_load_def = {
  "snapshot_load",
  reinterpret_cast<void*>(&snapshot_loadFast),
  snapshot_loadSlow,
  COMPONENT_TYPE_I32,
  2,
  snapshot_load_params,
  true
};

static void capture_hot_snapshotSlow(component_args_t* args) {
  scheduler_context_t* v0 = reinterpret_cast<scheduler_context_t*>(g_component->arg_pointer(args, 0));
  uint32_t v1 = static_cast<uint32_t>(g_component->arg_u32(args, 1));
  size_t v2_len = 0;
  const char* v2 = g_component->arg_string(args, 2, &v2_len);
  scheduler_snapshot_t* v3 = reinterpret_cast<scheduler_snapshot_t*>(g_component->arg_pointer(args, 3));
  int32_t rc = scheduler_capture_hot_snapshot(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t capture_hot_snapshotFast(void* p, uint64_t* p0, uint32_t p1, component_fast_string* const p2, uint64_t* p3) {
  scheduler_context_t* v0 = reinterpret_cast<scheduler_context_t*>(p0);
  uint32_t v1 = p1;
  component_fast_string* const v2 = p2;
  scheduler_snapshot_t* v3 = reinterpret_cast<scheduler_snapshot_t*>(p3);
  return scheduler_capture_hot_snapshot(v0, v1, v2->data, v3);
}
static const component_type_t capture_hot_snapshot_params[4] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t capture_hot_snapshot_def = {
  "capture_hot_snapshot",
  reinterpret_cast<void*>(&capture_hot_snapshotFast),
  capture_hot_snapshotSlow,
  COMPONENT_TYPE_I32,
  4,
  capture_hot_snapshot_params,
  true
};

static void context_teardownSlow(component_args_t* args) {
  scheduler_context_t* v0 = reinterpret_cast<scheduler_context_t*>(g_component->arg_pointer(args, 0));
  uint32_t v1 = static_cast<uint32_t>(g_component->arg_u32(args, 1));
  bool v2 = g_component->arg_bool(args, 2);
  scheduler_snapshot_t* v3 = reinterpret_cast<scheduler_snapshot_t*>(g_component->arg_pointer(args, 3));
  int32_t rc = scheduler_context_teardown(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t context_teardownFast(void* p, uint64_t* p0, uint32_t p1, uint8_t p2, uint64_t* p3) {
  scheduler_context_t* v0 = reinterpret_cast<scheduler_context_t*>(p0);
  uint32_t v1 = p1;
  uint8_t v2 = p2;
  scheduler_snapshot_t* v3 = reinterpret_cast<scheduler_snapshot_t*>(p3);
  return scheduler_context_teardown(v0, v1, v2, v3);
}
static const component_type_t context_teardown_params[4] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_BOOL,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t context_teardown_def = {
  "context_teardown",
  reinterpret_cast<void*>(&context_teardownFast),
  context_teardownSlow,
  COMPONENT_TYPE_I32,
  4,
  context_teardown_params,
  true
};

#ifdef __linux__

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif


static int init_scheduler(component_env_t* env, component_module_t* target, const component_api_t* component) {
  g_component = component;
  component_module_t* mod = component->create_module(env, "scheduler");
  component->set_fast_method(mod, &create_def);
  component->set_fast_method(mod, &start_def);
  component->set_fast_method(mod, &stop_def);
  component->set_fast_method(mod, &destroy_def);
  component->set_fast_method(mod, &cpu_count_def);
  component->set_fast_method(mod, &get_telemetry_def);
  component->set_fast_method(mod, &dispatch_def);
  component->set_fast_method(mod, &set_http_handler_def);
  component->set_fast_method(mod, &send_response_def);
  component->set_fast_method(mod, &set_git_handler_def);
  component->set_fast_method(mod, &send_git_pkt_line_def);
  component->set_fast_method(mod, &send_git_flush_def);
  component->set_fast_method(mod, &set_mysql_handler_def);
  component->set_fast_method(mod, &send_mysql_ok_def);
  component->set_fast_method(mod, &send_mysql_error_def);
  component->set_fast_method(mod, &snapshot_create_def);
  component->set_fast_method(mod, &snapshot_load_def);
  component->set_fast_method(mod, &capture_hot_snapshot_def);
  component->set_fast_method(mod, &context_teardown_def);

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
  component->set_submodule(target, "scheduler", mod);

  return 0;
}

COMPONENT_MODULE(scheduler, init_scheduler)


