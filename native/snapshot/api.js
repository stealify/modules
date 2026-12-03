const api = {
  create: {
    parameters: ['string', 'u32', 'pointer', 'pointer'],
    pointers: ['const char*', , 'const lo_snapshot_options_t*', 'lo_snapshot_blob_t*'],
    result: 'i32',
    name: 'lo_snapshot_create'
  },
  create_from_file: {
    parameters: ['string', 'pointer', 'pointer'],
    pointers: ['const char*', 'const lo_snapshot_options_t*', 'lo_snapshot_blob_t*'],
    result: 'i32',
    name: 'lo_snapshot_create_from_file'
  },
  capture_hot: {
    parameters: ['string', 'pointer', 'pointer'],
    pointers: ['const char*', 'const void*', 'lo_snapshot_blob_t*'],
    result: 'i32',
    name: 'lo_snapshot_capture_hot'
  },
  save_file: {
    parameters: ['pointer', 'string'],
    pointers: ['const lo_snapshot_blob_t*', 'const char*'],
    result: 'i32',
    name: 'lo_snapshot_save_file'
  },
  load_file: {
    parameters: ['string', 'pointer'],
    pointers: ['const char*', 'lo_snapshot_blob_t*'],
    result: 'i32',
    name: 'lo_snapshot_load_file'
  },
  free: {
    parameters: ['pointer'],
    pointers: ['lo_snapshot_blob_t*'],
    result: 'void',
    name: 'lo_snapshot_free'
  },
  is_valid: {
    parameters: ['pointer'],
    pointers: ['const lo_snapshot_blob_t*'],
    result: 'i32',
    name: 'lo_snapshot_is_valid'
  },
  hash: {
    parameters: ['buffer', 'u32'],
    pointers: ['const void*'],
    result: 'u64',
    name: 'lo_snapshot_hash'
  }
}

const includes = ['snapshot.h']

export { api, includes }
