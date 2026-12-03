// packages/@awesome-os/b8g/lib/load-node-addon/api.js
/**
 * @file api.js
 * @description Native Node-API loader component ABI specification.
 *              Declares load_node_addon bindings, all exported N-API symbols,
 *              and traditional module registration hooks for stub generation.
 */

const name = 'load_node_addon'

const api = {
  load: {
    parameters: ['pointer'],
    pointers: ['const char*'],
    result: 'pointer',
    name: 'LoadNodeAddonCallback'
  },
  loadNodeAddon: {
    parameters: ['pointer'],
    pointers: ['const char*'],
    result: 'pointer',
    name: 'LoadNodeAddonCallback'
  },

  // --- Environment & Scopes ---
  napi_open_handle_scope: {
    parameters: ['pointer', 'pointer'],
    pointers: ['napi_env', 'napi_handle_scope*'],
    result: 'i32'
  },
  napi_close_handle_scope: {
    parameters: ['pointer', 'pointer'],
    pointers: ['napi_env', 'napi_handle_scope'],
    result: 'i32'
  },
  napi_open_escapable_handle_scope: {
    parameters: ['pointer', 'pointer'],
    pointers: ['napi_env', 'napi_escapable_handle_scope*'],
    result: 'i32'
  },
  napi_close_escapable_handle_scope: {
    parameters: ['pointer', 'pointer'],
    pointers: ['napi_env', 'napi_escapable_handle_scope'],
    result: 'i32'
  },
  napi_escape_handle: {
    parameters: ['pointer', 'pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'napi_escapable_handle_scope', 'napi_value', 'napi_value*'],
    result: 'i32'
  },

  // --- Primitive Creation & Inspection ---
  napi_get_undefined: {
    parameters: ['pointer', 'pointer'],
    pointers: ['napi_env', 'napi_value*'],
    result: 'i32'
  },
  napi_get_null: {
    parameters: ['pointer', 'pointer'],
    pointers: ['napi_env', 'napi_value*'],
    result: 'i32'
  },
  napi_get_global: {
    parameters: ['pointer', 'pointer'],
    pointers: ['napi_env', 'napi_value*'],
    result: 'i32'
  },
  napi_get_boolean: {
    parameters: ['pointer', 'bool', 'pointer'],
    pointers: ['napi_env', , 'napi_value*'],
    result: 'i32'
  },
  napi_create_int32: {
    parameters: ['pointer', 'i32', 'pointer'],
    pointers: ['napi_env', , 'napi_value*'],
    result: 'i32'
  },
  napi_create_uint32: {
    parameters: ['pointer', 'u32', 'pointer'],
    pointers: ['napi_env', , 'napi_value*'],
    result: 'i32'
  },
  napi_create_int64: {
    parameters: ['pointer', 'i64', 'pointer'],
    pointers: ['napi_env', , 'napi_value*'],
    result: 'i32'
  },
  napi_create_double: {
    parameters: ['pointer', 'f64', 'pointer'],
    pointers: ['napi_env', , 'napi_value*'],
    result: 'i32'
  },
  napi_create_string_utf8: {
    parameters: ['pointer', 'pointer', 'u32', 'pointer'],
    pointers: ['napi_env', 'const char*', , 'napi_value*'],
    result: 'i32'
  },

  napi_get_value_bool: {
    parameters: ['pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'napi_value', 'bool*'],
    result: 'i32'
  },
  napi_get_value_int32: {
    parameters: ['pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'napi_value', 'int32_t*'],
    result: 'i32'
  },
  napi_get_value_uint32: {
    parameters: ['pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'napi_value', 'uint32_t*'],
    result: 'i32'
  },
  napi_get_value_int64: {
    parameters: ['pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'napi_value', 'int64_t*'],
    result: 'i32'
  },
  napi_get_value_double: {
    parameters: ['pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'napi_value', 'double*'],
    result: 'i32'
  },
  napi_get_value_string_utf8: {
    parameters: ['pointer', 'pointer', 'pointer', 'u32', 'pointer'],
    pointers: ['napi_env', 'napi_value', 'char*', , 'size_t*'],
    result: 'i32'
  },

  napi_typeof: {
    parameters: ['pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'napi_value', 'napi_valuetype*'],
    result: 'i32'
  },
  napi_coerce_to_bool: {
    parameters: ['pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'napi_value', 'napi_value*'],
    result: 'i32'
  },
  napi_coerce_to_number: {
    parameters: ['pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'napi_value', 'napi_value*'],
    result: 'i32'
  },
  napi_coerce_to_object: {
    parameters: ['pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'napi_value', 'napi_value*'],
    result: 'i32'
  },
  napi_coerce_to_string: {
    parameters: ['pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'napi_value', 'napi_value*'],
    result: 'i32'
  },

  napi_is_array: {
    parameters: ['pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'napi_value', 'bool*'],
    result: 'i32'
  },
  napi_is_buffer: {
    parameters: ['pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'napi_value', 'bool*'],
    result: 'i32'
  },
  napi_is_error: {
    parameters: ['pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'napi_value', 'bool*'],
    result: 'i32'
  },
  napi_is_promise: {
    parameters: ['pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'napi_value', 'bool*'],
    result: 'i32'
  },
  napi_is_typedarray: {
    parameters: ['pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'napi_value', 'bool*'],
    result: 'i32'
  },

  // --- Objects & Properties ---
  napi_create_object: {
    parameters: ['pointer', 'pointer'],
    pointers: ['napi_env', 'napi_value*'],
    result: 'i32'
  },
  napi_create_array: {
    parameters: ['pointer', 'pointer'],
    pointers: ['napi_env', 'napi_value*'],
    result: 'i32'
  },
  napi_create_array_with_length: {
    parameters: ['pointer', 'u32', 'pointer'],
    pointers: ['napi_env', , 'napi_value*'],
    result: 'i32'
  },
  napi_get_property_names: {
    parameters: ['pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'napi_value', 'napi_value*'],
    result: 'i32'
  },
  napi_set_property: {
    parameters: ['pointer', 'pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'napi_value', 'napi_value', 'napi_value'],
    result: 'i32'
  },
  napi_get_property: {
    parameters: ['pointer', 'pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'napi_value', 'napi_value', 'napi_value*'],
    result: 'i32'
  },
  napi_has_property: {
    parameters: ['pointer', 'pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'napi_value', 'napi_value', 'bool*'],
    result: 'i32'
  },
  napi_delete_property: {
    parameters: ['pointer', 'pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'napi_value', 'napi_value', 'bool*'],
    result: 'i32'
  },
  napi_has_own_property: {
    parameters: ['pointer', 'pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'napi_value', 'napi_value', 'bool*'],
    result: 'i32'
  },
  napi_set_named_property: {
    parameters: ['pointer', 'pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'napi_value', 'const char*', 'napi_value'],
    result: 'i32'
  },
  napi_get_named_property: {
    parameters: ['pointer', 'pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'napi_value', 'const char*', 'napi_value*'],
    result: 'i32'
  },
  napi_has_named_property: {
    parameters: ['pointer', 'pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'napi_value', 'const char*', 'bool*'],
    result: 'i32'
  },
  napi_set_element: {
    parameters: ['pointer', 'pointer', 'u32', 'pointer'],
    pointers: ['napi_env', 'napi_value', , 'napi_value'],
    result: 'i32'
  },
  napi_get_element: {
    parameters: ['pointer', 'pointer', 'u32', 'pointer'],
    pointers: ['napi_env', 'napi_value', , 'napi_value*'],
    result: 'i32'
  },
  napi_has_element: {
    parameters: ['pointer', 'pointer', 'u32', 'pointer'],
    pointers: ['napi_env', 'napi_value', , 'bool*'],
    result: 'i32'
  },
  napi_delete_element: {
    parameters: ['pointer', 'pointer', 'u32', 'pointer'],
    pointers: ['napi_env', 'napi_value', , 'bool*'],
    result: 'i32'
  },
  napi_define_properties: {
    parameters: ['pointer', 'pointer', 'u32', 'pointer'],
    pointers: ['napi_env', 'napi_value', , 'const napi_property_descriptor*'],
    result: 'i32'
  },

  // --- Functions & Callbacks ---
  napi_create_function: {
    parameters: ['pointer', 'pointer', 'u32', 'pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'const char*', , 'napi_callback', 'void*', 'napi_value*'],
    result: 'i32'
  },
  napi_get_cb_info: {
    parameters: ['pointer', 'pointer', 'pointer', 'pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'napi_callback_info', 'size_t*', 'napi_value*', 'napi_value*', 'void**'],
    result: 'i32'
  },
  napi_call_function: {
    parameters: ['pointer', 'pointer', 'pointer', 'u32', 'pointer', 'pointer'],
    pointers: ['napi_env', 'napi_value', 'napi_value', , 'const napi_value*', 'napi_value*'],
    result: 'i32'
  },
  napi_new_instance: {
    parameters: ['pointer', 'pointer', 'u32', 'pointer', 'pointer'],
    pointers: ['napi_env', 'napi_value', , 'const napi_value*', 'napi_value*'],
    result: 'i32'
  },

  // --- Buffers & TypedArrays ---
  napi_create_buffer: {
    parameters: ['pointer', 'u32', 'pointer', 'pointer'],
    pointers: ['napi_env', , 'void**', 'napi_value*'],
    result: 'i32'
  },
  napi_create_buffer_copy: {
    parameters: ['pointer', 'u32', 'pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', , 'const void*', 'void**', 'napi_value*'],
    result: 'i32'
  },
  napi_create_external_buffer: {
    parameters: ['pointer', 'u32', 'pointer', 'pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', , 'void*', 'napi_finalize', 'void*', 'napi_value*'],
    result: 'i32'
  },
  napi_get_buffer_info: {
    parameters: ['pointer', 'pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'napi_value', 'void**', 'size_t*'],
    result: 'i32'
  },
  napi_create_arraybuffer: {
    parameters: ['pointer', 'u32', 'pointer', 'pointer'],
    pointers: ['napi_env', , 'void**', 'napi_value*'],
    result: 'i32'
  },
  napi_get_arraybuffer_info: {
    parameters: ['pointer', 'pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'napi_value', 'void**', 'size_t*'],
    result: 'i32'
  },
  napi_create_typedarray: {
    parameters: ['pointer', 'i32', 'u32', 'pointer', 'u32', 'pointer'],
    pointers: ['napi_env', , , 'napi_value', , 'napi_value*'],
    result: 'i32'
  },
  napi_get_typedarray_info: {
    parameters: ['pointer', 'pointer', 'pointer', 'pointer', 'pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'napi_value', 'napi_typedarray_type*', 'size_t*', 'void**', 'napi_value*', 'size_t*'],
    result: 'i32'
  },

  // --- External Values & Wrapping ---
  napi_create_external: {
    parameters: ['pointer', 'pointer', 'pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'void*', 'napi_finalize', 'void*', 'napi_value*'],
    result: 'i32'
  },
  napi_get_value_external: {
    parameters: ['pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'napi_value', 'void**'],
    result: 'i32'
  },
  napi_wrap: {
    parameters: ['pointer', 'pointer', 'pointer', 'pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'napi_value', 'void*', 'napi_finalize', 'void*', 'napi_ref*'],
    result: 'i32'
  },
  napi_unwrap: {
    parameters: ['pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'napi_value', 'void**'],
    result: 'i32'
  },
  napi_remove_wrap: {
    parameters: ['pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'napi_value', 'void**'],
    result: 'i32'
  },

  // --- Exceptions & Errors ---
  napi_throw: {
    parameters: ['pointer', 'pointer'],
    pointers: ['napi_env', 'napi_value'],
    result: 'i32'
  },
  napi_throw_error: {
    parameters: ['pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'const char*', 'const char*'],
    result: 'i32'
  },
  napi_throw_type_error: {
    parameters: ['pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'const char*', 'const char*'],
    result: 'i32'
  },
  napi_throw_range_error: {
    parameters: ['pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'const char*', 'const char*'],
    result: 'i32'
  },
  napi_create_error: {
    parameters: ['pointer', 'pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'napi_value', 'napi_value', 'napi_value*'],
    result: 'i32'
  },
  napi_create_type_error: {
    parameters: ['pointer', 'pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'napi_value', 'napi_value', 'napi_value*'],
    result: 'i32'
  },
  napi_create_range_error: {
    parameters: ['pointer', 'pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'napi_value', 'napi_value', 'napi_value*'],
    result: 'i32'
  },
  napi_get_and_clear_last_exception: {
    parameters: ['pointer', 'pointer'],
    pointers: ['napi_env', 'napi_value*'],
    result: 'i32'
  },
  napi_is_exception_pending: {
    parameters: ['pointer', 'pointer'],
    pointers: ['napi_env', 'bool*'],
    result: 'i32'
  },
  napi_get_last_error_info: {
    parameters: ['pointer', 'pointer'],
    pointers: ['napi_env', 'const napi_extended_error_info**'],
    result: 'i32'
  },

  // --- References & Instance Data ---
  napi_create_reference: {
    parameters: ['pointer', 'pointer', 'u32', 'pointer'],
    pointers: ['napi_env', 'napi_value', , 'napi_ref*'],
    result: 'i32'
  },
  napi_delete_reference: {
    parameters: ['pointer', 'pointer'],
    pointers: ['napi_env', 'napi_ref'],
    result: 'i32'
  },
  napi_reference_ref: {
    parameters: ['pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'napi_ref', 'uint32_t*'],
    result: 'i32'
  },
  napi_reference_unref: {
    parameters: ['pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'napi_ref', 'uint32_t*'],
    result: 'i32'
  },
  napi_get_reference_value: {
    parameters: ['pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'napi_ref', 'napi_value*'],
    result: 'i32'
  },
  napi_set_instance_data: {
    parameters: ['pointer', 'pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'void*', 'napi_finalize', 'void*'],
    result: 'i32'
  },
  napi_get_instance_data: {
    parameters: ['pointer', 'pointer'],
    pointers: ['napi_env', 'void**'],
    result: 'i32'
  },

  // --- Promises & Async Work ---
  napi_create_promise: {
    parameters: ['pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'napi_deferred*', 'napi_value*'],
    result: 'i32'
  },
  napi_resolve_deferred: {
    parameters: ['pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'napi_deferred', 'napi_value'],
    result: 'i32'
  },
  napi_reject_deferred: {
    parameters: ['pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'napi_deferred', 'napi_value'],
    result: 'i32'
  },
  napi_create_async_work: {
    parameters: ['pointer', 'pointer', 'pointer', 'pointer', 'pointer', 'pointer', 'pointer'],
    pointers: ['napi_env', 'napi_value', 'napi_value', 'napi_async_execute_callback', 'napi_async_complete_callback', 'void*', 'napi_async_work*'],
    result: 'i32'
  },
  napi_delete_async_work: {
    parameters: ['pointer', 'pointer'],
    pointers: ['napi_env', 'napi_async_work'],
    result: 'i32'
  },
  napi_queue_async_work: {
    parameters: ['pointer', 'pointer'],
    pointers: ['napi_env', 'napi_async_work'],
    result: 'i32'
  },
  napi_cancel_async_work: {
    parameters: ['pointer', 'pointer'],
    pointers: ['napi_env', 'napi_async_work'],
    result: 'i32'
  },

  // --- Traditional Node Module Hook ---
  node_module_register: {
    parameters: ['pointer'],
    pointers: ['void*'],
    result: 'void'
  }
}

const includes = [
  'node_api.h'
]

const libs = []
const obj = ['load_node_addon.o']

export {
  api, includes, name, libs, obj
}

export default {
  api, includes, name, libs, obj
}
