/**
 * @file crypto.js
 * @description Zero-dependency Node.js crypto compatibility layer for lo runtime and Rollup composition
 */

class Hash {
  constructor(algorithm = 'sha256') {
    this.algorithm = algorithm.toLowerCase()
    this.buffers = []
  }

  update(data, encoding = 'utf8') {
    if (typeof data === 'string') {
      this.buffers.push(Buffer.from(data, encoding))
    } else if (Buffer.isBuffer(data)) {
      this.buffers.push(data)
    } else if (data instanceof Uint8Array) {
      this.buffers.push(Buffer.from(data.buffer, data.byteOffset, data.byteLength))
    } else {
      this.buffers.push(Buffer.from(String(data)))
    }
    return this
  }

  digest(encoding = 'hex') {
    const total = Buffer.concat(this.buffers)

    // 1. host native ssl/hash binding if available
    const host = globalThis.host || globalThis.component || globalThis.lo
    if (host && (host.library || host.load)) {
      try {
        const hashMod = (host.library && (host.library('boringssl') || host.library('libssl'))) || (host.load && (host.load('boringssl') || host.load('libssl')))
        if (hashMod) {
          const ssl = hashMod.boringssl || hashMod.libssl || hashMod
          const ctx = ssl.EVP_MD_CTX_new()
          const md = ssl.EVP_get_digestbyname(this.algorithm)
          if (ctx && md) {
            ssl.EVP_DigestInit_ex(ctx, md, 0)
            ssl.EVP_DigestUpdate(ctx, globalThis.lo.ptr(total).ptr, total.length)
            const out = new Uint8Array(32)
            const len = new Uint32Array(2)
            ssl.EVP_DigestFinal(ctx, globalThis.lo.ptr(out).ptr, globalThis.lo.ptr(len).ptr)
            ssl.EVP_MD_CTX_free ? ssl.EVP_MD_CTX_free(ctx) : ssl.EVP_MD_CTX_reset(ctx)
            return Buffer.from(out).toString(encoding)
          }
        }
      } catch {}
    }

    // 2. Pure JS SHA-256 implementation
    return pureSha256(total, encoding)
  }
}

/**
 * Pure JavaScript SHA-256 implementation (RFC 6234)
 */
function pureSha256(buffer, encoding = 'hex') {
  function rightRotate(value, amount) {
    return (value >>> amount) | (value << (32 - amount))
  }

  const K = [
    0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
    0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
    0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
    0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
    0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
    0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
    0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
    0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2
  ]

  let H0 = 0x6a09e667, H1 = 0xbb67ae85, H2 = 0x3c6ef372, H3 = 0xa54ff53a
  let H4 = 0x510e527f, H5 = 0x9b05688c, H6 = 0x1f83d9ab, H7 = 0x5be0cd19

  const byteLen = buffer.length
  const bitLen = byteLen * 8
  const padLen = (byteLen % 64 < 56) ? (56 - (byteLen % 64)) : (120 - (byteLen % 64))
  const totalLen = byteLen + padLen + 8
  const padded = new Uint8Array(totalLen)
  padded.set(buffer)
  padded[byteLen] = 0x80

  const view = new DataView(padded.buffer)
  view.setBigUint64(totalLen - 8, BigInt(bitLen), false)

  const W = new Uint32Array(64)
  for (let chunk = 0; chunk < totalLen; chunk += 64) {
    for (let i = 0; i < 16; i++) {
      W[i] = view.getUint32(chunk + i * 4, false)
    }
    for (let i = 16; i < 64; i++) {
      const s0 = rightRotate(W[i - 15], 7) ^ rightRotate(W[i - 15], 18) ^ (W[i - 15] >>> 3)
      const s1 = rightRotate(W[i - 2], 17) ^ rightRotate(W[i - 2], 19) ^ (W[i - 2] >>> 10)
      W[i] = (W[i - 16] + s0 + W[i - 7] + s1) >>> 0
    }

    let a = H0, b = H1, c = H2, d = H3, e = H4, f = H5, g = H6, h = H7
    for (let i = 0; i < 64; i++) {
      const S1 = rightRotate(e, 6) ^ rightRotate(e, 11) ^ rightRotate(e, 25)
      const ch = (e & f) ^ ((~e) & g)
      const temp1 = (h + S1 + ch + K[i] + W[i]) >>> 0
      const S0 = rightRotate(a, 2) ^ rightRotate(a, 13) ^ rightRotate(a, 22)
      const maj = (a & b) ^ (a & c) ^ (b & c)
      const temp2 = (S0 + maj) >>> 0

      h = g
      g = f
      f = e
      e = (d + temp1) >>> 0
      d = c
      c = b
      b = a
      a = (temp1 + temp2) >>> 0
    }

    H0 = (H0 + a) >>> 0
    H1 = (H1 + b) >>> 0
    H2 = (H2 + c) >>> 0
    H3 = (H3 + d) >>> 0
    H4 = (H4 + e) >>> 0
    H5 = (H5 + f) >>> 0
    H6 = (H6 + g) >>> 0
    H7 = (H7 + h) >>> 0
  }

  const outBuf = Buffer.alloc(32)
  outBuf.writeUInt32BE(H0, 0)
  outBuf.writeUInt32BE(H1, 4)
  outBuf.writeUInt32BE(H2, 8)
  outBuf.writeUInt32BE(H3, 12)
  outBuf.writeUInt32BE(H4, 16)
  outBuf.writeUInt32BE(H5, 20)
  outBuf.writeUInt32BE(H6, 24)
  outBuf.writeUInt32BE(H7, 28)

  return encoding === 'hex' ? outBuf.toString('hex') : outBuf
}

export function createHash(algorithm) {
  return new Hash(algorithm)
}

export function randomBytes(size) {
  const buf = Buffer.alloc(size)
  for (let i = 0; i < size; i++) {
    buf[i] = Math.floor(Math.random() * 256)
  }
  return buf
}

export default {
  createHash,
  randomBytes
}
