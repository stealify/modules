/**
 * @file packages/@awesome-os/b8g/lib/pico/pico.component.mts
 * @description Pico HTTP parser component entity class for Awesome OS.
 *              Encapsulates ABI definitions, C/C++ compilation lifecycle,
 *              lazy file content getters, and runtime parsing utilities.
 */

import path from 'node:path'
import fs from 'node:fs'
import {
  Component,
  LibraryModule,
  BuiltinJs,
  type ComponentBuildOptions,
  defineApi,
  ensureHeader,
  compileC,
  compileCxx,
  createArchive,
  ensureComponentStubs,
  isX64,
  isWin,
  targetOS,
  targetArch,
  type ApiDefinition,
} from '@component-manager/b8g-component'

export type PicoNative = {
  parseRequest: (buf: Uint8Array, len: number, req: any) => number
  parseRequest2: (ptr: bigint | number, len: number, req: any) => number
  parseResponse: (buf: Uint8Array, len: number, res: any) => number
  parseResponse2: (ptr: bigint | number, len: number, res: any) => number
  parse_request: (next: any, bytes: number, req: any) => number
  parse_response: (next: any, bytes: number, res: any) => number
  decode_chunked: (decoder: any, buf: any, len: any) => number
  struct_phr_chunked_decoder_size: number
}

export type UrlInfo = {
  protocol: string
  hostname: string
  path: string
  port: number
}

export type HeaderMap = {
  [key: string]: string
}

const rx = /-/g

export class PicoComponent extends Component {
  #handle = new Uint32Array(2)

  constructor(compDir?: string) {
    super(compDir)
  }

  get name(): string {
    return 'pico'
  }

  get api(): ApiDefinition {
    return defineApi({
      parseRequest: {
        parameters: ['buffer', 'u32', 'buffer'],
        pointers: ['char*', , 'httpRequest*'],
        result: 'i32',
        name: 'parse_request',
      },
      parseRequest2: {
        parameters: ['pointer', 'u32', 'pointer'],
        pointers: ['char*', , 'httpRequest*'],
        result: 'i32',
        name: 'parse_request',
      },
      parseResponse: {
        parameters: ['buffer', 'u32', 'buffer'],
        pointers: ['char*', , 'httpResponse*'],
        result: 'i32',
        name: 'parse_response',
      },
      parseResponse2: {
        parameters: ['pointer', 'u32', 'pointer'],
        pointers: ['char*', , 'httpResponse*'],
        result: 'i32',
        name: 'parse_response',
      },
      parse_request: {
        parameters: [
          'pointer',
          'u32',
          'pointer',
          'pointer',
          'pointer',
          'pointer',
          'pointer',
          'pointer',
          'pointer',
          'u64',
        ],
        pointers: [
          'const char*',
          ,
          'const char **',
          'size_t *',
          'const char **',
          'size_t *',
          'int*',
          'struct phr_header *',
          'size_t *',
        ],
        result: 'i32',
        name: 'phr_parse_request',
      },
      parse_response: {
        parameters: [
          'pointer',
          'u32',
          'pointer',
          'pointer',
          'pointer',
          'pointer',
          'pointer',
          'pointer',
          'u32',
        ],
        pointers: [
          'const char*',
          ,
          'int *',
          'int *',
          'const char **',
          'size_t *',
          'struct phr_header *',
          'size_t *',
        ],
        result: 'i32',
        name: 'phr_parse_response',
      },
      decode_chunked: {
        parameters: ['pointer', 'pointer', 'pointer'],
        pointers: ['struct phr_chunked_decoder *', 'char*', 'size_t*'],
        result: 'i32',
        name: 'phr_decode_chunked',
      },
    })
  }

  get includes(): string[] {
    return ['picohttpparser.h']
  }

  get structs(): string[] {
    return ['phr_chunked_decoder']
  }

  get objects(): string[] {
    return ['picohttpparser.o', 'pico.o']
  }

  get extraObjects(): string[] {
    return ['picohttpparser.o']
  }

  override get module(): LibraryModule {
    if (!this._module) {
      this._module = new LibraryModule(this.name, {
        dir: this.dir,
        srcFiles: [path.join(this.srcDir, 'picohttpparser.c'), path.join(this.genDir, 'pico.cc')],
        includeDirs: this.includePaths,
        api: this.api
      })
    }
    return this._module
  }

  get preamble(): string {
    return `
#define JUST_MAX_HEADERS 256

typedef struct httpHeader httpHeader;
struct httpHeader {
  uint32_t name_start;
  uint32_t name_len;
  uint32_t value_start;
  uint32_t value_len;
};

typedef struct httpRequest httpRequest;
struct httpRequest {
  size_t path_len;
  size_t method_len;
  size_t num_headers;
  int32_t minor_version;
  uint8_t padding[4];
  struct httpHeader headers[JUST_MAX_HEADERS];
};

typedef struct httpResponse httpResponse;
struct httpResponse {
  int32_t minor_version;
  int32_t status_code;
  size_t num_headers;
  size_t status_message_len;
  uint8_t padding[8];
  struct httpHeader headers[JUST_MAX_HEADERS];
};

#ifdef __cplusplus
extern "C" {
#endif

int parse_request(char* next, ssize_t bytes, httpRequest* req);
int parse_response(char* next, ssize_t bytes, httpResponse* res);
#ifdef __cplusplus
}
#endif

int parse_request(char* next, ssize_t bytes, httpRequest* req) {
  const char* method;
  const char* path;
  struct phr_header headers[JUST_MAX_HEADERS];
  req->num_headers = JUST_MAX_HEADERS;
  int nread = phr_parse_request(next, bytes,
    (const char **)&method,
    &req->method_len, (const char **)&path,
    &req->path_len, &req->minor_version, headers,
    &req->num_headers, 0);
  for (uint32_t i = 0; i < req->num_headers; i++) {
    req->headers[i].name_start = (uint64_t)headers[i].name - (uint64_t)next;
    req->headers[i].name_len = headers[i].name_len;
    req->headers[i].value_start = (uint64_t)headers[i].value - (uint64_t)next;
    req->headers[i].value_len = headers[i].value_len;
  }
  return nread;
}

int parse_response(char* next, ssize_t bytes, httpResponse* res) {
  const char* status_message;
  struct phr_header headers[JUST_MAX_HEADERS];
  res->num_headers = JUST_MAX_HEADERS;
  int nread = phr_parse_response(next, bytes,
    &res->minor_version, &res->status_code,
    (const char **)&status_message,
    &res->status_message_len, headers,
    &res->num_headers, 0);
  for (uint32_t i = 0; i < res->num_headers; i++) {
    res->headers[i].name_start = (uint64_t)headers[i].name - (uint64_t)next;
    res->headers[i].name_len = headers[i].name_len;
    res->headers[i].value_start = (uint64_t)headers[i].value - (uint64_t)next;
    res->headers[i].value_len = headers[i].value_len;
  }
  return nread;
}
`
  }

  override async build(options: ComponentBuildOptions = {}): Promise<void> {
    const compDir = this.dir
    const arch = options.targetArch || targetArch || (isX64 ? 'x64' : 'arm64')
    const os = options.targetOS || targetOS || (process.platform === 'win32' ? 'win' : process.platform === 'darwin' ? 'mac' : 'linux')
    const currentDistDir = this.getDistDir(os, arch)
    fs.mkdirSync(this.genDir, { recursive: true })
    fs.mkdirSync(currentDistDir, { recursive: true })

    // Stubs
    await ensureComponentStubs(this.dir, {
      platform: os,
      arch,
      genDir: this.genDir,
      distDir: currentDistDir,
      outDir: this.genDir,
      force: options.force ?? false,
      api: this.api
    })

    const cSrc = path.join(this.srcDir, 'picohttpparser.c')
    const ccCandidates = [
      path.join(this.genDir, 'pico.cc'),
      path.join(compDir, 'pico.cc')
    ]
    const ccSrc = ccCandidates.find(f => fs.existsSync(f)) || ccCandidates[0]

    const picoCObj = path.join(currentDistDir, 'picohttpparser.o')
    const picoCxxObj = path.join(currentDistDir, 'pico.o')
    const isWinPlatform = os === 'win' || process.platform === 'win32'
    const picoLib = path.join(currentDistDir, isWinPlatform ? 'pico.lib' : 'libpico.a')

    const abiDir = path.resolve(this.dir, '../../b8g-abi')
    const incs = [this.srcDir, this.genDir, compDir, abiDir].filter(p => fs.existsSync(p))
    compileC(cSrc, picoCObj, { cwd: compDir, includes: incs, sse4: isX64 })
    compileCxx(ccSrc, picoCxxObj, { cwd: compDir, includes: incs })
    createArchive(picoLib, [picoCxxObj, picoCObj], { cwd: compDir })
  }

  // --- Runtime helper functions belonging to the pico component ---

  addr(u32: any): number {
    if (!u32) return 0
    if (u32.length >= 2) return u32[0] + 2 ** 32 * u32[1]
    if (u32.length === 1) return u32[0]
    return 0
  }

  get_address(buf: any): number {
    const host: any = (globalThis as any).host || (globalThis as any).lo
    if (host?.getAddress) {
      if (!buf) return 0
      host.getAddress(buf, this.#handle)
      return this.addr(this.#handle)
    }
    return buf?.ptr || 0
  }

  ptr(u8: any): any {
    const host: any = (globalThis as any).host || (globalThis as any).lo
    if (host?.ptr) return host.ptr(u8)
    if (!u8) return u8
    if (typeof u8.ptr !== 'undefined') return u8
    u8.ptr = this.get_address(u8)
    return u8
  }

  latin1Decode(address: number, len: number): string {
    const host: any = (globalThis as any).host || (globalThis as any).lo
    if (host?.latin1Decode) return host.latin1Decode(address, len)
    if (host?.latin1_decode) return host.latin1_decode(address, len)
    return typeof address === 'string' ? address : ''
  }

  parse_url(url: string): UrlInfo {
    const protocolEnd = url.indexOf(':')
    const protocol = url.slice(0, protocolEnd)
    const hostnameEnd = url.indexOf('/', protocolEnd + 3)
    let hostname = url.slice(protocolEnd + 3, hostnameEnd)
    const path = url.slice(hostnameEnd)
    let port = 80
    if (protocol === 'https') port = 443
    if (hostname.indexOf(':') > -1) {
      const parts = hostname.split(':')
      hostname = parts[0]
      port = parseInt(parts[1], 10)
    }
    return { protocol, hostname, path, port }
  }

  createResponseParser(rb: any, n_headers: number = 16): ResponseParser {
    return new ResponseParser(rb, n_headers, this)
  }

  createRequestParser(rb: any, n_headers: number = 16): RequestParser {
    return new RequestParser(rb, n_headers, this)
  }

  override async test(): Promise<boolean> {
    const assert = (cond: boolean, msg: string) => {
      if (!cond) throw new Error(`[pico:test:failed] ${msg}`)
    }

    const native = this.native
    assert(typeof native === 'object' && native !== null, 'Pico native component must be loaded')
    assert(typeof native.parse_request === 'function', 'parse_request function must be available')
    assert(typeof native.parse_response === 'function', 'parse_response function must be available')

    // 1. Test parse_url
    const parsed = this.parse_url('http://awesome-os.org:8080/docs/index.html')
    assert(parsed.protocol === 'http', `expected protocol 'http', got ${parsed.protocol}`)
    assert(
      parsed.hostname === 'awesome-os.org',
      `expected hostname 'awesome-os.org', got ${parsed.hostname}`,
    )
    assert(parsed.port === 8080, `expected port 8080, got ${parsed.port}`)
    assert(parsed.path === '/docs/index.html', `expected path '/docs/index.html', got ${parsed.path}`)

    // 2. Test RequestParser
    const rawReq = new TextEncoder().encode(
      'GET /api/v1/status HTTP/1.1\r\nHost: localhost\r\nAccept: application/json\r\n\r\n',
    )
    const reqParser = this.createRequestParser(rawReq)
    const nread = reqParser.parse()
    assert(nread > 0, `parse failed with code: ${nread}`)
    assert(reqParser.method === 'GET', `expected GET, got ${reqParser.method}`)
    assert(reqParser.path === '/api/v1/status', `expected /api/v1/status, got ${reqParser.path}`)
    assert(
      reqParser.headers.host === 'localhost',
      `expected Host: localhost, got ${reqParser.headers.host}`,
    )
    assert(reqParser.headers.accept === 'application/json', 'expected Accept header')

    // 3. Test ResponseParser
    const rawRes = new TextEncoder().encode(
      'HTTP/1.1 200 OK\r\nServer: b8g\r\nContent-Length: 13\r\n\r\nHello, World!',
    )
    const resParser = this.createResponseParser(rawRes)
    const resRead = resParser.parse()
    assert(resRead > 0, `parse response failed with code: ${resRead}`)
    assert(resParser.status === 200, `expected status 200, got ${resParser.status}`)
    assert(resParser.message === 'OK', `expected message OK, got ${resParser.message}`)
    assert(
      resParser.headers.server === 'b8g',
      `expected Server: b8g, got ${resParser.headers.server}`,
    )

    console.log('[pico:test] All independent tests passed successfully!')
    return true
  }
}

// Singleton entity instance
export const picoComponent = new PicoComponent(import.meta.dirname)
export const dir = picoComponent.dir
export const name = picoComponent.name
export const build = (opts?: any) => picoComponent.build(opts)

export class ResponseParser {
  #comp: PicoComponent
  #minor_version: any
  #status_code: any
  #num_headers: any
  #message: any
  #message_len: any
  #raw_headers: any
  #decoder: any
  #chunk_size: any
  rb: any
  chunked_done: boolean = false
  parse: (len?: number) => number

  constructor(rb: any, n_headers: number = 16, comp: PicoComponent = picoComponent) {
    this.#comp = comp
    const native = comp.native || {}
    this.#minor_version = comp.ptr(new Uint32Array(1))
    this.#status_code = comp.ptr(new Uint32Array(1))
    this.#num_headers = comp.ptr(new Uint32Array(1))
    this.#message = comp.ptr(new Uint32Array(2))
    this.#message_len = comp.ptr(new Uint32Array(1))
    this.#raw_headers = comp.ptr(new Uint32Array(8 * n_headers))
    this.#decoder = comp.ptr(new Uint8Array(native.struct_phr_chunked_decoder_size || 32))
    this.#chunk_size = comp.ptr(new Uint32Array(2))

    this.rb = rb.ptr ? rb : comp.ptr(rb)
    this.#num_headers[0] = n_headers
    const bufSize = rb.byteLength || rb.length || rb.size || 0
    this.parse = new Function(
      'parse',
      'ptr',
      'size',
      `
    return function (len = size) {
      return parse(ptr, len, ${this.#minor_version.ptr}, 
        ${this.#status_code.ptr}, ${this.#message.ptr}, ${this.#message_len.ptr}, 
        ${this.#raw_headers.ptr}, ${this.#num_headers.ptr}, 0)
    }
    `,
    )(native.parse_response, this.rb.ptr, bufSize)
  }

  get status(): number {
    return this.#status_code[0]
  }

  get minor_version(): number {
    return this.#minor_version[0]
  }

  get message(): string {
    return this.#comp.latin1Decode(this.#comp.addr(this.#message), this.#message_len[0])
  }

  get num_headers(): number {
    return this.#num_headers[0]
  }

  reset(): void {
    this.#decoder.fill(0)
    this.chunked_done = false
  }

  get headers(): HeaderMap {
    const nhead = this.#num_headers[0]
    const raw_headers = this.#raw_headers
    let n = 0
    const result: HeaderMap = {}
    for (let i = 0; i < nhead; i++) {
      const key_address = this.#comp.addr(raw_headers.subarray(n, n + 2))
      const key_len = raw_headers[n + 2]
      const val_address = this.#comp.addr(raw_headers.subarray(n + 4, n + 6))
      const val_len = raw_headers[n + 6]
      const key_string = this.#comp
        .latin1Decode(key_address, key_len)
        .toLowerCase()
        .replace(rx, '_')
      const val_string = this.#comp.latin1Decode(val_address, val_len)
      result[key_string] = val_string
      n += 8
    }
    return result
  }

  read_chunk(off: number = 0, remaining: number = 0): Uint8Array | undefined {
    const { rb } = this
    const sz = this.#chunk_size
    sz[0] = remaining
    const native = this.#comp.native || {}
    const rc = native.decode_chunked(this.#decoder.ptr, rb.ptr + off, sz.ptr)
    if (rc === -2 || rc > 0) {
      if (rc > 0) this.chunked_done = true
      return rb.subarray(off, off + sz[0])
    }
    return undefined
  }
}

export class RequestParser {
  #comp: PicoComponent
  #method: any
  #method_len: any
  #path: any
  #path_len: any
  #minor_version: any
  #raw_headers: any
  #num_headers: any
  #decoder: any
  #chunk_size: any
  rb: any
  parse: (len?: number) => number

  constructor(rb: any, n_headers: number = 16, comp: PicoComponent = picoComponent) {
    this.#comp = comp
    const native = comp.native || {}
    this.#method = comp.ptr(new Uint32Array(2))
    this.#method_len = comp.ptr(new Uint32Array(2))
    this.#path = comp.ptr(new Uint32Array(2))
    this.#path_len = comp.ptr(new Uint32Array(2))
    this.#minor_version = comp.ptr(new Uint32Array(1))
    this.#raw_headers = comp.ptr(new Uint32Array(8 * n_headers))
    this.#num_headers = comp.ptr(new Uint32Array(2))
    this.#decoder = comp.ptr(new Uint8Array(native.struct_phr_chunked_decoder_size || 32))
    this.#chunk_size = comp.ptr(new Uint32Array(2))

    this.rb = rb.ptr ? rb : comp.ptr(rb)
    this.#num_headers[0] = n_headers
    const bufSize = rb.byteLength || rb.length || rb.size || 0
    this.parse = new Function(
      'parse',
      'ptr',
      'size',
      `
    return function (len = size) {
      return parse(ptr, len, ${this.#method.ptr}, 
        ${this.#method_len.ptr}, ${this.#path.ptr}, ${this.#path_len.ptr}, 
        ${this.#minor_version.ptr}, ${this.#raw_headers.ptr}, ${this.#num_headers.ptr}, 0)
    }
    `,
    )(native.parse_request, this.rb.ptr, bufSize)
  }

  get method(): string {
    const method_address = this.#comp.addr(this.#method)
    return this.#comp.latin1Decode(method_address, this.#method_len[0])
  }

  get path(): string {
    const path_address = this.#comp.addr(this.#path)
    return this.#comp.latin1Decode(path_address, this.#path_len[0])
  }

  get minor_version(): number {
    return this.#minor_version[0]
  }

  get num_headers(): number {
    return this.#num_headers[0]
  }

  get headers(): HeaderMap {
    const nhead = this.#num_headers[0]
    const raw_headers = this.#raw_headers
    let n = 0
    const result: HeaderMap = {}
    for (let i = 0; i < nhead; i++) {
      const key_address = this.#comp.addr(raw_headers.subarray(n, n + 2))
      const key_len = raw_headers[n + 2]
      const val_address = this.#comp.addr(raw_headers.subarray(n + 4, n + 6))
      const val_len = raw_headers[n + 6]
      const key_string = this.#comp
        .latin1Decode(key_address, key_len)
        .toLowerCase()
        .replace(rx, '_')
      const val_string = this.#comp.latin1Decode(val_address, val_len)
      result[key_string] = val_string
      n += 8
    }
    return result
  }
}

// Function and accessor exports bound to the picoComponent entity
export const pico: PicoNative = new Proxy({} as any, {
  get: (_target, prop) => {
    const nat = picoComponent.native || {}
    return nat[prop]
  },
})

export const addr = (u32: any) => picoComponent.addr(u32)
export const get_address = (buf: any) => picoComponent.get_address(buf)
export const ptr = (u8: any) => picoComponent.ptr(u8)
export const latin1Decode = (address: number, len: number) => picoComponent.latin1Decode(address, len)
export const parse_url = (url: string) => picoComponent.parse_url(url)
export const test = () => picoComponent.test()

// Native Component Schema Exports (B8G-DDCS-1)
export {
  PicoHttpSchemaComponent,
  PhrHeaderSchema,
  PhrChunkedDecoderSchema,
  phrHeaderLayout,
  phrChunkedDecoderLayout,
  phrHeaderCodec,
  phrChunkedDecoderCodec,
} from './pico.schema.mts'

export default picoComponent
