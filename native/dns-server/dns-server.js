/**
 * @file packages/@awesome-os/b8g/lib/dns-server.js
 * @description In-memory synchronous DNS resolver and UDP DNS server for b8g / lo runtime.
 * Inspired by V8 fast direct binding map lookup with full RFC 1035 packet support.
 */

import { parse } from 'lo::dns/protocol.js'
import { Node } from 'lo::udp.js'
import { net } from 'lo::net.js'

const { sockaddr_in } = net.types

const host = (typeof globalThis !== 'undefined' && (globalThis.host || globalThis.component || globalThis.b8g || globalThis.lo))
  || (typeof b8g !== 'undefined' ? b8g : null)
  || (typeof lo !== 'undefined' ? lo : {})

const nativeMod = (host.library && host.library('dns_server')) || (host.load && host.load('dns_server')) || {}
export const nativeDns = nativeMod.dns_server || nativeMod

/**
 * Default in-memory DNS records table.
 * @type {Map<string, string>}
 */
export const dns_records = new Map([
  ['example.com', '192.0.2.1'],
  ['localhost', '127.0.0.1']
])

/**
 * Direct synchronous domain resolution.
 * Delegates to b8g-abi native component if loaded, with pure JS fallback.
 *
 * @param {string} domain Domain name to lookup
 * @returns {string} IP address string or "NXDOMAIN"
 */
export function resolveSync(domain) {
  if (typeof domain !== 'string') {
    throw new TypeError('Domain string argument required')
  }
  if (typeof nativeDns.resolveSync === 'function') {
    return nativeDns.resolveSync(domain)
  }
  const clean = domain.endsWith('.') ? domain.slice(0, -1) : domain
  const lower = clean.toLowerCase()

  if (dns_records.has(lower)) {
    return dns_records.get(lower)
  }
  if (dns_records.has(clean)) {
    return dns_records.get(clean)
  }

  // Check wildcard matches (*.domain.com)
  for (const [key, val] of dns_records.entries()) {
    if (key.startsWith('*.') && lower.endsWith(key.slice(1))) {
      return val
    }
  }

  return 'NXDOMAIN'
}

/**
 * Add or update an in-memory DNS record.
 * @param {string} domain
 * @param {string} ip
 */
export function addRecord(domain, ip) {
  if (typeof domain !== 'string' || typeof ip !== 'string') {
    throw new TypeError('Domain and IP must be strings')
  }
  dns_records.set(domain.toLowerCase(), ip)
  if (typeof nativeDns.addRecord === 'function') {
    nativeDns.addRecord(domain, ip)
  }
}

/**
 * Remove a record from the in-memory DNS table.
 * @param {string} domain
 * @returns {boolean}
 */
export function removeRecord(domain) {
  let nativeRes = false
  if (typeof nativeDns.removeRecord === 'function') {
    nativeRes = nativeDns.removeRecord(domain)
  }
  const jsRes = dns_records.delete(domain.toLowerCase())
  return nativeRes || jsRes
}

/**
 * Set/replace multiple records in the in-memory table.
 * @param {Map<string, string> | Record<string, string>} records
 */
export function setRecords(records) {
  clearRecords()
  if (records instanceof Map) {
    for (const [d, ip] of records.entries()) {
      addRecord(d, ip)
    }
  } else if (records && typeof records === 'object') {
    for (const [d, ip] of Object.entries(records)) {
      addRecord(d, ip)
    }
  }
}

/**
 * Get all current DNS records as a plain object.
 * @returns {Record<string, string>}
 */
export function getRecords() {
  return Object.fromEntries(dns_records.entries())
}

/**
 * Clears all in-memory DNS records.
 */
export function clearRecords() {
  dns_records.clear()
  if (typeof nativeDns.clearRecords === 'function') {
    nativeDns.clearRecords()
  }
}

/**
 * Formats an RFC 1035 DNS response packet for an A record query or NXDOMAIN.
 *
 * @param {Uint8Array} queryBuf Raw query buffer
 * @param {number} queryLen Byte length of the received query
 * @param {object} message Parsed DNS message from protocol.parse()
 * @param {string} answerIp Resolved IPv4 string, or "NXDOMAIN" / null
 * @param {number} [ttl=300] Time to live in seconds
 * @returns {Uint8Array} Complete DNS response packet
 */
export function createResponse(queryBuf, queryLen, message, answerIp, ttl = 300) {
  const isNx = !answerIp || answerIp === 'NXDOMAIN'
  const res = new Uint8Array(512)
  const view = new DataView(res.buffer)

  // 1. Transaction ID (echoed from query)
  view.setUint16(0, message.id || 0)

  // 2. Flags:
  // QR = 1 (bit 15: Response)
  // Opcode = query opcode (bits 11..14)
  // AA = 1 (bit 10: Authoritative Answer)
  // TC = 0 (bit 9: Not truncated)
  // RD = query RD (bit 8: Recursion Desired echoed)
  // RA = 1 (bit 7: Recursion Available)
  // Z = 0 (bits 4..6)
  // RCODE = 0 (NOERROR) or 3 (NXDOMAIN) (bits 0..3)
  const rcodeVal = isNx ? 3 : 0
  const flags = 0x8000
    | (((message.opCode || 0) & 0x0f) << 11)
    | (1 << 10)
    | (((message.RD || 0) & 1) << 8)
    | (1 << 7)
    | (rcodeVal & 0x0f)
  view.setUint16(2, flags)

  // 3. QDCOUNT: Echo question count
  const qcount = (message.question && message.question.length) ? message.question.length : (message.qcount || 1)
  view.setUint16(4, qcount)

  // 4. ANCOUNT: 1 answer if resolved, 0 if NXDOMAIN
  view.setUint16(6, isNx ? 0 : 1)

  // 5. NSCOUNT: 0
  view.setUint16(8, 0)

  // 6. ARCOUNT: 0
  view.setUint16(10, 0)

  // 7. Question section:
  // Starts at offset 12 in the query buffer.
  // Find where the question section ends (labels terminated with 0x00, followed by 2-byte QTYPE and 2-byte QCLASS).
  let qOff = 12
  while (qOff < queryLen && queryBuf[qOff] !== 0) {
    qOff += 1 + queryBuf[qOff]
  }
  if (qOff < queryLen) qOff++ // skip 0 terminator
  qOff += 4 // QTYPE (2 bytes) + QCLASS (2 bytes)
  if (qOff > queryLen) qOff = queryLen

  const qLen = qOff - 12
  res.set(queryBuf.subarray(12, 12 + qLen), 12)
  let off = 12 + qLen

  // 8. Answer section (if resolved)
  if (!isNx) {
    // Name compression pointer: points to offset 12 where the query domain name starts (0xC00C)
    view.setUint16(off, 0xc00c)
    off += 2

    // TYPE: A (1)
    view.setUint16(off, 1)
    off += 2

    // CLASS: IN (1)
    view.setUint16(off, 1)
    off += 2

    // TTL (32-bit uint)
    view.setUint32(off, ttl)
    off += 4

    // RDLENGTH: 4 bytes for IPv4 address
    view.setUint16(off, 4)
    off += 2

    // RDATA: 4 bytes IPv4 octets
    const octets = answerIp.split('.').map(v => parseInt(v, 10) & 0xff)
    res[off++] = octets[0] || 0
    res[off++] = octets[1] || 0
    res[off++] = octets[2] || 0
    res[off++] = octets[3] || 0
  }

  return res.subarray(0, off)
}

/**
 * High-performance UDP DNS Server for lo / b8g.
 */
export class DNSServer {
  /**
   * @param {object} [options]
   * @param {number} [options.port=53]
   * @param {string} [options.address='127.0.0.1']
   * @param {number} [options.ttl=300]
   * @param {Map<string, string> | Record<string, string>} [options.records]
   * @param {Function} [options.resolver] Custom sync or async resolver fn (domain) => ip
   * @param {Function} [options.onQuery] Hook called on query: (info) => void
   * @param {object} [options.loop] Event loop instance (defaults to global lo.loop)
   */
  constructor(options = {}) {
    this.port = options.port ?? 53
    this.address = options.address ?? '127.0.0.1'
    this.ttl = options.ttl ?? 300
    this.loop = options.loop || (typeof lo !== 'undefined' ? lo.loop : undefined)
    this.node = null
    this.customResolver = options.resolver || null
    this.onQuery = options.onQuery || null
    this.rxBuffer = new Uint8Array(65536)
    this.clientAddr = sockaddr_in('0.0.0.0', 0)
    this.stats = { queries: 0, resolved: 0, nxdomain: 0, errors: 0 }

    if (options.records) {
      setRecords(options.records)
    }
  }

  /**
   * Starts listening for DNS UDP queries.
   *
   * @param {number} [port]
   * @param {string} [address]
   * @param {Function} [on_listening]
   * @returns {DNSServer}
   */
  listen(port = this.port, address = this.address, on_listening = () => {}) {
    this.port = port
    this.address = address

    const node = new Node(this.loop)
    this.node = node

    // Set clientAddr into msghdr so recvmsg populates the sender's address
    node.msghdr.address = this.clientAddr

    node.bind(address, () => {
      this._handleReadable()
    }, port)

    if (typeof on_listening === 'function') {
      lo.nextTick(() => on_listening(this.port, this.address))
    }

    return this
  }

  /**
   * Handles incoming UDP packets on the socket.
   * @private
   */
  _handleReadable() {
    const { node, rxBuffer, clientAddr } = this
    const len = node.recv(rxBuffer)

    if (len <= 0) {
      this.stats.errors++
      return
    }

    this.stats.queries++

    try {
      const message = parse(rxBuffer, len)
      const question = message.question && message.question[0]
      const domain = question && question.name ? question.name.join('.') : ''

      let ip = 'NXDOMAIN'
      if (domain) {
        if (this.customResolver) {
          ip = this.customResolver(domain) || 'NXDOMAIN'
        } else {
          ip = resolveSync(domain)
        }
      }

      if (ip !== 'NXDOMAIN') {
        this.stats.resolved++
      } else {
        this.stats.nxdomain++
      }

      // Extract client info from sockaddr_in
      const dv = new DataView(clientAddr.buffer, clientAddr.byteOffset, 16)
      const clientPort = dv.getUint16(2, false)
      const clientIp = `${clientAddr[4]}.${clientAddr[5]}.${clientAddr[6]}.${clientAddr[7]}`

      if (this.onQuery) {
        this.onQuery({
          domain,
          ip: clientIp,
          port: clientPort,
          resolvedIp: ip,
          rcode: ip === 'NXDOMAIN' ? 'NXDOMAIN' : 'NOERROR',
          message
        })
      }

      const response = createResponse(rxBuffer, len, message, ip, this.ttl)

      // node.msghdr.address already points to clientAddr populated by recv
      node.send(response, response.length)
    } catch (err) {
      this.stats.errors++
      if (this.onError) {
        this.onError(err)
      }
    }
  }

  /**
   * Closes the server socket.
   */
  close() {
    if (this.node) {
      this.node.close()
      this.node = null
    }
  }

  /**
   * Adds a record specifically via this server instance.
   */
  addRecord(domain, ip) {
    addRecord(domain, ip)
    return this
  }

  /**
   * Removes a record via this server instance.
   */
  removeRecord(domain) {
    return removeRecord(domain)
  }
}

/**
 * Alias for DNSServer.
 */
export const Server = DNSServer

/**
 * Factory helper function to create and optionally start a DNS server.
 * @param {object} options
 * @returns {DNSServer}
 */
export function createServer(options = {}) {
  return new DNSServer(options)
}

export default {
  dns_records,
  resolveSync,
  addRecord,
  removeRecord,
  setRecords,
  getRecords,
  clearRecords,
  createResponse,
  DNSServer,
  Server,
  createServer
}
