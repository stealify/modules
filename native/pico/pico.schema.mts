/**
 * @file packages/@awesome-os/b8g/lib/pico/pico.schema.mts
 * @description Data-driven Component Schemas for PicoHTTPParser C-ABI Integration.
 * 
 * Formalized under `@awesome-os/stealify-schema` (B8G-DDCS-1).
 * Compliant with `erasableSyntaxOnly: true`.
 */

import {
  defineSection,
  f,
  p,
  computeStructLayout,
  BinaryArenaCodec,
  type ComponentDefinition,
  type StructLayoutMeta,
} from '@awesome-os/stealify-schema'

/**
 * C-ABI phr_header struct byte layout definition:
 * 
 * struct phr_header {
 *   const char *name;  // Pointer address / offset (64-bit uint / float64)
 *   size_t name_len;   // 64-bit unsigned int
 *   const char *value; // Pointer address / offset (64-bit uint / float64)
 *   size_t value_len;  // 64-bit unsigned int
 * };
 * 
 * Layout: 32 bytes total, 8-byte alignment.
 */
export const PhrHeaderSchema: ComponentDefinition = defineSection({
  id: 'sys.native.pico.phr_header',
  version: '1.0.0',
  layout: 'binary-packed',
  storage: {
    engine: 'memory-arena',
  },
  fields: {
    name: f.float64({ defaultValue: 0 }),
    name_len: f.float64({ defaultValue: 0 }),
    value: f.float64({ defaultValue: 0 }),
    value_len: f.float64({ defaultValue: 0 }),
  },
})

export const phrHeaderLayout: StructLayoutMeta = computeStructLayout(PhrHeaderSchema)
export const phrHeaderCodec = new BinaryArenaCodec(PhrHeaderSchema)

/**
 * C-ABI phr_chunked_decoder struct byte layout definition:
 * 
 * struct phr_chunked_decoder {
 *   size_t bytes_left_in_chunk; // 8 bytes
 *   char consume_trailer;       // 1 byte
 *   char _hex_count;            // 1 byte
 *   char _state;                // 1 byte
 *   // 5 bytes compiler alignment padding
 *   uint64_t _total_read;       // 8 bytes
 *   uint64_t _total_overhead;   // 8 bytes
 * };
 * 
 * Layout: 32 bytes total, 8-byte alignment (identical to native sizeof(struct phr_chunked_decoder)).
 */
export const PhrChunkedDecoderSchema: ComponentDefinition = defineSection({
  id: 'sys.native.pico.phr_chunked_decoder',
  version: '1.0.0',
  layout: 'arena-aligned',
  storage: {
    engine: 'memory-arena',
  },
  fields: {
    bytes_left_in_chunk: f.float64({ defaultValue: 0 }),
    consume_trailer: f.boolean({ defaultValue: false }),
    hex_count: f.int32({ maxBytes: 1, defaultValue: 0 }),
    state: f.int32({ maxBytes: 1, defaultValue: 0 }),
    total_read: f.float64({ defaultValue: 0 }),
    total_overhead: f.float64({ defaultValue: 0 }),
  },
})

export const phrChunkedDecoderLayout: StructLayoutMeta = computeStructLayout(PhrChunkedDecoderSchema)
export const phrChunkedDecoderCodec = new BinaryArenaCodec(PhrChunkedDecoderSchema)

/**
 * Primary Pico HTTP parser schema component.
 * Encapsulates parser fields, binary layouts, and streaming HTTP protocols.
 */
export const PicoHttpSchemaComponent: ComponentDefinition = defineSection({
  id: 'sys.native.pico',
  version: '1.0.0',
  layout: 'arena-aligned',
  storage: {
    engine: 'memory-arena',
    auditLog: false,
  },
  fields: {
    method: f.string({ maxBytes: 16 }).optional(),
    method_len: f.int32().optional(),
    path: f.string({ maxBytes: 1024 }).optional(),
    path_len: f.int32().optional(),
    minor_version: f.int32({ defaultValue: 1 }).optional(),
    status: f.int32().optional(),
    msg: f.string({ maxBytes: 256 }).optional(),
    msg_len: f.int32().optional(),
    num_headers: f.int32({ defaultValue: 0 }).optional(),
    last_len: f.int32({ defaultValue: 0 }).optional(),
    header_byte_size: f.int32({ defaultValue: 32 }).optional(),
    decoder_byte_size: f.int32({ defaultValue: 32 }).optional(),
  },
  protocols: {
    requestStream: p.input('http', 'http/request/stream'),
    responseStream: p.output('http', 'http/response/stream'),
  },
})

export default PicoHttpSchemaComponent
