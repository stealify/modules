const defineApi = (def) => def

const api = {
  get_heap_statistics: {
    parameters: ['pointer'],
    pointers: ['v8_heap_statistics_t*'],
    result: 'i32',
    name: 'v8_get_heap_statistics'
  },
  get_heap_space_statistics: {
    parameters: ['pointer', 'i32'],
    pointers: ['v8_heap_space_statistics_t*'],
    result: 'i32',
    name: 'v8_get_heap_space_statistics'
  },
  write_heap_snapshot: {
    parameters: ['string'],
    pointers: ['const char*'],
    result: 'i32',
    name: 'v8_write_heap_snapshot'
  },
  set_flags_from_string: {
    parameters: ['string'],
    pointers: ['const char*'],
    result: 'void',
    name: 'v8_set_flags_from_string'
  },
  cached_data_version_tag: {
    parameters: [],
    result: 'u32',
    name: 'v8_cached_data_version_tag'
  },
  request_garbage_collection: {
    parameters: [],
    result: 'void',
    name: 'v8_request_garbage_collection'
  },
  // Universal V8 Snapshot Engine
  create: {
    parameters: ['string', 'u32', 'pointer', 'pointer'],
    pointers: ['const char*', null, 'const v8_snapshot_options_t*', 'v8_snapshot_blob_t*'],
    result: 'i32',
    name: 'v8_snapshot_create'
  },
  create_from_file: {
    parameters: ['string', 'pointer', 'pointer'],
    pointers: ['const char*', 'const v8_snapshot_options_t*', 'v8_snapshot_blob_t*'],
    result: 'i32',
    name: 'v8_snapshot_create_from_file'
  },
  capture_hot: {
    parameters: ['string', 'pointer', 'pointer'],
    pointers: ['const char*', 'const void*', 'v8_snapshot_blob_t*'],
    result: 'i32',
    name: 'v8_snapshot_capture_hot'
  },
  branch: {
    parameters: ['pointer', 'string', 'u32', 'pointer', 'pointer'],
    pointers: ['const v8_snapshot_blob_t*', 'const char*', null, 'const v8_snapshot_options_t*', 'v8_snapshot_blob_t*'],
    result: 'i32',
    name: 'v8_snapshot_branch'
  },
  save_file: {
    parameters: ['pointer', 'string'],
    pointers: ['const v8_snapshot_blob_t*', 'const char*'],
    result: 'i32',
    name: 'v8_snapshot_save_file'
  },
  load_file: {
    parameters: ['string', 'pointer'],
    pointers: ['const char*', 'v8_snapshot_blob_t*'],
    result: 'i32',
    name: 'v8_snapshot_load_file'
  },
  free: {
    parameters: ['pointer'],
    pointers: ['v8_snapshot_blob_t*'],
    result: 'void',
    name: 'v8_snapshot_free'
  },
  is_valid: {
    parameters: ['pointer'],
    pointers: ['const v8_snapshot_blob_t*'],
    result: 'i32',
    name: 'v8_snapshot_is_valid'
  },
  hash: {
    parameters: ['buffer', 'u32'],
    pointers: ['const void*'],
    result: 'u64',
    name: 'v8_snapshot_hash'
  },
  // Engine External References
  get_external_references: {
    parameters: [],
    result: 'pointer',
    name: 'v8_get_external_references'
  },
  register_external_reference: {
    parameters: ['pointer'],
    pointers: ['intptr_t'],
    result: 'void',
    name: 'v8_register_external_reference'
  },
  // Core Engine Isolate Lifecycle & C-ABI
  create_isolate: {
    parameters: ['i32', 'pointer', 'string', 'u32', 'string', 'u32', 'pointer', 'i32', 'i32', 'u64', 'string', 'string', 'i32', 'i32', 'pointer'],
    pointers: [null, 'char**', 'const char*', null, 'const char*', null, 'char*', null, null, null, 'const char*', 'const char*', null, null, 'void*'],
    result: 'i32',
    name: 'v8_create_isolate'
  },
  context_size: {
    parameters: [],
    result: 'i32',
    name: 'v8_context_size'
  },
  create_isolate_context: {
    parameters: ['i32', 'pointer', 'string', 'u32', 'string', 'u32', 'pointer', 'i32', 'i32', 'u64', 'string', 'string', 'i32', 'i32', 'pointer', 'pointer'],
    pointers: [null, 'char**', 'const char*', null, 'const char*', null, 'char*', null, null, null, 'const char*', 'const char*', null, null, 'void*', 'struct isolate_context*'],
    result: 'void',
    name: 'v8_create_isolate_context'
  },
  start_isolate: {
    parameters: ['pointer'],
    pointers: ['void*'],
    result: 'void',
    name: 'v8_start_isolate'
  },
  destroy_isolate_context: {
    parameters: ['pointer'],
    pointers: ['struct isolate_context*'],
    result: 'void',
    name: 'v8_destroy_isolate_context'
  },
  setup: {
    parameters: ['pointer', 'pointer', 'string', 'i32', 'i32'],
    pointers: ['int*', 'char**', 'const char*', null, null],
    result: 'void',
    name: 'v8_setup'
  },
  shutdown: {
    parameters: ['i32'],
    result: 'void',
    name: 'v8_shutdown'
  },
  callback: {
    parameters: ['pointer'],
    pointers: ['exec_info*'],
    result: 'void',
    name: 'v8_callback'
  },
  async_callback: {
    parameters: ['pointer', 'pointer'],
    pointers: ['exec_info*', 'callback_state*'],
    result: 'void',
    name: 'v8_async_callback'
  },
  main: {
    parameters: ['i32', 'pointer'],
    pointers: [null, 'char**'],
    result: 'i32',
    name: 'v8_main'
  }
}

const includes = [
  'v8_snapshot.h',
  'v8_diagnostics.h',
  'v8_binding.h'
]
const name = 'v8'

export const component = defineApi({
  name,
  includes,
  api
})

export { api, includes, name }
export default component
