const api = {
  create: {
    parameters: ['pointer'],
    pointers: ['const scheduler_config_t*'],
    result: 'pointer',
    name: 'scheduler_create'
  },
  start: {
    parameters: ['pointer'],
    pointers: ['scheduler_context_t*'],
    result: 'i32',
    name: 'scheduler_start'
  },
  stop: {
    parameters: ['pointer'],
    pointers: ['scheduler_context_t*'],
    result: 'i32',
    name: 'scheduler_stop'
  },
  destroy: {
    parameters: ['pointer'],
    pointers: ['scheduler_context_t*'],
    result: 'void',
    name: 'scheduler_destroy'
  },
  cpu_count: {
    parameters: [],
    result: 'u32',
    name: 'scheduler_cpu_count'
  },
  get_telemetry: {
    parameters: ['pointer', 'pointer'],
    pointers: ['scheduler_context_t*', 'scheduler_telemetry_t*'],
    result: 'i32',
    name: 'scheduler_get_telemetry'
  },
  dispatch: {
    parameters: ['pointer', 'u32', 'pointer', 'pointer'],
    pointers: ['scheduler_context_t*', , 'void (*)(void*)', 'void*'],
    result: 'i32',
    name: 'scheduler_dispatch'
  },
  set_http_handler: {
    parameters: ['pointer', 'pointer', 'pointer'],
    pointers: ['scheduler_context_t*', 'http_request_handler_fn', 'void*'],
    result: 'i32',
    name: 'scheduler_set_http_handler'
  },
  send_response: {
    parameters: ['pointer', 'i32', 'string', 'string', 'buffer', 'u32'],
    pointers: ['http_request_t*'],
    result: 'i32',
    name: 'scheduler_send_response'
  },
  set_git_handler: {
    parameters: ['pointer', 'pointer', 'pointer'],
    pointers: ['scheduler_context_t*', 'git_request_handler_fn', 'void*'],
    result: 'i32',
    name: 'scheduler_set_git_handler'
  },
  send_git_pkt_line: {
    parameters: ['pointer', 'string', 'u32'],
    pointers: ['git_request_t*'],
    result: 'i32',
    name: 'scheduler_send_git_pkt_line'
  },
  send_git_flush: {
    parameters: ['pointer'],
    pointers: ['git_request_t*'],
    result: 'i32',
    name: 'scheduler_send_git_flush'
  },
  set_mysql_handler: {
    parameters: ['pointer', 'pointer', 'pointer'],
    pointers: ['scheduler_context_t*', 'mysql_request_handler_fn', 'void*'],
    result: 'i32',
    name: 'scheduler_set_mysql_handler'
  },
  send_mysql_ok: {
    parameters: ['pointer', 'u64', 'u64'],
    pointers: ['mysql_request_t*'],
    result: 'i32',
    name: 'scheduler_send_mysql_ok'
  },
  send_mysql_error: {
    parameters: ['pointer', 'u16', 'string', 'string'],
    pointers: ['mysql_request_t*'],
    result: 'i32',
    name: 'scheduler_send_mysql_error'
  },
  snapshot_create: {
    parameters: ['pointer', 'string', 'string', 'u32', 'pointer'],
    pointers: ['scheduler_context_t*', , , , 'scheduler_snapshot_t*'],
    result: 'i32',
    name: 'scheduler_snapshot_create'
  },
  snapshot_load: {
    parameters: ['pointer', 'pointer'],
    pointers: ['scheduler_context_t*', 'const scheduler_snapshot_t*'],
    result: 'i32',
    name: 'scheduler_snapshot_load'
  },
  capture_hot_snapshot: {
    parameters: ['pointer', 'u32', 'string', 'pointer'],
    pointers: ['scheduler_context_t*', , , 'scheduler_snapshot_t*'],
    result: 'i32',
    name: 'scheduler_capture_hot_snapshot'
  },
  context_teardown: {
    parameters: ['pointer', 'u32', 'bool', 'pointer'],
    pointers: ['scheduler_context_t*', , , 'scheduler_snapshot_t*'],
    result: 'i32',
    name: 'scheduler_context_teardown'
  }
}

const includes = ['scheduler.h']

export { api, includes }
