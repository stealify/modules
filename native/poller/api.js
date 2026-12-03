// lib/poller/api.js - Unified Poller & Multiplexer Binding Specification

const api = {
  create: {
    parameters: ['u32'],
    result: 'pointer',
    name: 'b8g_poller_create'
  },
  add: {
    parameters: ['pointer', 'pointer', 'u32', 'u64'],
    pointers: ['void*', 'void*'],
    result: 'i32',
    name: 'b8g_poller_add'
  },
  modify: {
    parameters: ['pointer', 'pointer', 'u32', 'u64'],
    pointers: ['void*', 'void*'],
    result: 'i32',
    name: 'b8g_poller_modify'
  },
  remove: {
    parameters: ['pointer', 'pointer'],
    pointers: ['void*', 'void*'],
    result: 'i32',
    name: 'b8g_poller_remove'
  },
  wait: {
    parameters: ['pointer', 'buffer', 'u32', 'i32'],
    pointers: ['void*', 'b8g_event_record_t*'],
    result: 'i32',
    name: 'b8g_poller_wait'
  },
  post: {
    parameters: ['pointer', 'u64', 'u32'],
    pointers: ['void*'],
    result: 'i32',
    name: 'b8g_poller_post'
  },
  destroy: {
    parameters: ['pointer'],
    pointers: ['void*'],
    result: 'void',
    name: 'b8g_poller_destroy'
  }
}

const constants = {
  B8G_POLL_NONE: 0,
  B8G_POLL_READ: 1,
  B8G_POLL_WRITE: 2,
  B8G_POLL_ERROR: 4,
  B8G_POLL_HANGUP: 8,
  B8G_POLL_EDGE: 16,
  B8G_POLL_ONESHOT: 32,
  B8G_EVENT_RECORD_SIZE: 24
}

const includes = ['b8g_poller.h']
const name = 'poller'

export { api, constants, includes, name }
export default { api, constants, includes, name }

