/* SPDX-License-Identifier: BSD-3-Clause */
/**
 * stealify/modules/src/compiler/oci-out.mts — Zero-Node OCI Image Layout + Universal `<semver>-<triplet>.<rev>` Packer.
 *
 * Aligns `./out/` 1:1 with the OCI Image Layout (`1.0.0`) & `.b8p` CAS:
 *   - `out/oci-layout`
 *   - `out/blobs/sha256/<digest>` (binary, unit config, unit manifest)
 *   - `out/units/<name>/{oci-layout, manifest.json, index.json}` (single-entry registry manifest per unit)
 *   - `out/index.json` (aggregate OCI Image Index)
 *
 * Universal versioning contract:
 *   `<semver>-<triplet>.<rev>` (e.g. `1.0.0-x86_64-pc-windows-msvc.0`, `0.0.0-x86_64-unknown-uefi.0`)
 *   Takes supplied semver if present, defaults to `0.0.0`; triplet is encoded as SemVer pre-release tag.
 */

export interface OciUnitInput {
  readonly name: string;
  readonly filePath: string;
  readonly triplet: string;
  readonly semver?: string;
  readonly revision?: number;
  readonly mediaType?: string;
  readonly repo?: string;
}

export interface OciUnitRecord {
  readonly name: string;
  readonly version: string;
  readonly specifier: string;
  readonly manifestDigest: string;
  readonly binaryDigest: string;
  readonly binaryBytes: number;
  readonly unitDir: string;
}

export function formatUniversalVersion(triplet: string, semver = '0.0.0', revision = 0): string {
  const cleanSemver = semver && semver.length > 0 ? semver : '0.0.0';
  const cleanTriplet = triplet.replace(/[^A-Za-z0-9-]/g, '-');
  return cleanSemver + '-' + cleanTriplet + '.' + String(revision);
}

/* Pure zero-Node SHA-256 (FIPS 180-4) over Uint8Array -> 64-char lowercase hex */
const SHA256_K = [
  0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
  0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
  0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
  0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
  0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
  0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
  0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
  0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2,
];

export function sha256Hex(data: Uint8Array): string {
  const len = data.length;
  const bitLenHi = Math.floor((len * 8) / 0x100000000);
  const bitLenLo = (len * 8) >>> 0;
  const paddedLen = ((len + 9 + 63) & ~63);
  const buf = new Uint8Array(paddedLen);
  buf.set(data, 0);
  buf[len] = 0x80;
  const dv = new DataView(buf.buffer);
  dv.setUint32(paddedLen - 8, bitLenHi, false);
  dv.setUint32(paddedLen - 4, bitLenLo, false);

  let h0 = 0x6a09e667, h1 = 0xbb67ae85, h2 = 0x3c6ef372, h3 = 0xa54ff53a;
  let h4 = 0x510e527f, h5 = 0x9b05688c, h6 = 0x1f83d9ab, h7 = 0x5be0cd19;
  const w = new Uint32Array(64);

  for (let off = 0; off < paddedLen; off += 64) {
    for (let i = 0; i < 16; i++) w[i] = dv.getUint32(off + i * 4, false);
    for (let i = 16; i < 64; i++) {
      const s0 = ((w[i - 15] >>> 7) | (w[i - 15] << 25)) ^ ((w[i - 15] >>> 18) | (w[i - 15] << 14)) ^ (w[i - 15] >>> 3);
      const s1 = ((w[i - 2] >>> 17) | (w[i - 2] << 15)) ^ ((w[i - 2] >>> 19) | (w[i - 2] << 13)) ^ (w[i - 2] >>> 10);
      w[i] = (w[i - 16] + s0 + w[i - 7] + s1) >>> 0;
    }
    let a = h0, b = h1, c = h2, d = h3, e = h4, f = h5, g = h6, h = h7;
    for (let i = 0; i < 64; i++) {
      const S1 = ((e >>> 6) | (e << 26)) ^ ((e >>> 11) | (e << 21)) ^ ((e >>> 25) | (e << 7));
      const ch = (e & f) ^ (~e & g);
      const t1 = (h + S1 + ch + SHA256_K[i] + w[i]) >>> 0;
      const S0 = ((a >>> 2) | (a << 30)) ^ ((a >>> 13) | (a << 19)) ^ ((a >>> 22) | (a << 10));
      const maj = (a & b) ^ (a & c) ^ (b & c);
      const t2 = (S0 + maj) >>> 0;
      h = g; g = f; f = e; e = (d + t1) >>> 0;
      d = c; c = b; b = a; a = (t1 + t2) >>> 0;
    }
    h0 = (h0 + a) >>> 0; h1 = (h1 + b) >>> 0; h2 = (h2 + c) >>> 0; h3 = (h3 + d) >>> 0;
    h4 = (h4 + e) >>> 0; h5 = (h5 + f) >>> 0; h6 = (h6 + g) >>> 0; h7 = (h7 + h) >>> 0;
  }
  const hex = (v: number): string => v.toString(16).padStart(8, '0');
  return hex(h0) + hex(h1) + hex(h2) + hex(h3) + hex(h4) + hex(h5) + hex(h6) + hex(h7);
}

function utf8Bytes(s: string): Uint8Array {
  const out = new Uint8Array(s.length);
  for (let i = 0; i < s.length; i++) out[i] = s.charCodeAt(i) & 0xFF;
  return out;
}

export function emitOciOutLayout(
  fsDllPath: string,
  outRoot: string,
  units: OciUnitInput[],
): { indexPath: string; unitCount: number; units: OciUnitRecord[] } {
  const fs = ffi.b8g(fsDllPath);
  const ab = new ArrayBuffer(fs.info().arenaMinBytes);
  const dv = new DataView(ab);
  const buf = new Uint8Array(ab);
  fs.init(ab);

  const setPath = (p: string): void => {
    const n = Math.min(p.length, 511);
    for (let i = 0; i < n; i++) buf[32 + i] = p.charCodeAt(i);
    buf[32 + n] = 0;
  };
  const mkdir = (p: string): void => { setPath(p); fs.step(4, 0n); };
  const readBytes = (p: string): Uint8Array => {
    setPath(p);
    const n = Number(fs.step(2, 0n));
    if (n < 0) throw new Error('oci-out cannot read ' + p);
    return buf.slice(1056, 1056 + n);
  };
  const writeBytes = (p: string, data: Uint8Array): void => {
    setPath(p);
    buf.set(data, 1056);
    dv.setUint32(20, data.length, true);
    if (Number(fs.step(3, 0n)) !== data.length) throw new Error('oci-out cannot write ' + p);
  };
  const writeJson = (p: string, obj: unknown): Uint8Array => {
    const bytes = utf8Bytes(JSON.stringify(obj, null, 2) + '\n');
    writeBytes(p, bytes);
    return bytes;
  };

  mkdir(outRoot);
  mkdir(outRoot + '/blobs');
  mkdir(outRoot + '/blobs/sha256');
  mkdir(outRoot + '/units');

  const ociLayoutObj = { imageLayoutVersion: '1.0.0' };
  writeJson(outRoot + '/oci-layout', ociLayoutObj);

  const indexManifests: unknown[] = [];
  const records: OciUnitRecord[] = [];

  for (let i = 0; i < units.length; i++) {
    const u = units[i];
    const semver = u.semver ?? '0.0.0';
    const rev = u.revision ?? 0;
    const version = formatUniversalVersion(u.triplet, semver, rev);
    const repo = u.repo ?? 'oci://stealify/modules/' + u.name;
    const specifier = repo + ':' + version;
    const title = u.filePath.split('/').pop() ?? u.name;

    /* 1. Content-address compiled binary into out/blobs/sha256/<digest> */
    const binBytes = readBytes(u.filePath);
    const binHex = sha256Hex(binBytes);
    const binDigest = 'sha256:' + binHex;
    writeBytes(outRoot + '/blobs/sha256/' + binHex, binBytes);

    /* 2. Content-address unit OCI config blob */
    const configObj = {
      schemaVersion: 1,
      abi: 'B8G_STEALIFY_ABI',
      magic: '0x33564742',
      name: u.name,
      semver,
      triplet: u.triplet,
      revision: rev,
      version,
      specifier,
      artifact: title,
    };
    const cfgBytes = utf8Bytes(JSON.stringify(configObj, null, 2) + '\n');
    const cfgHex = sha256Hex(cfgBytes);
    const cfgDigest = 'sha256:' + cfgHex;
    writeBytes(outRoot + '/blobs/sha256/' + cfgHex, cfgBytes);

    /* 3. Build single-unit OCI Image Manifest (ONLY this unit!) */
    const manifestObj = {
      schemaVersion: 2,
      mediaType: 'application/vnd.oci.image.manifest.v1+json',
      artifactType: 'application/vnd.stealify.unit.v1',
      config: {
        mediaType: 'application/vnd.stealify.unit.config.v1+json',
        digest: cfgDigest,
        size: cfgBytes.length,
      },
      layers: [
        {
          mediaType: u.mediaType ?? 'application/vnd.stealify.binary.v1',
          digest: binDigest,
          size: binBytes.length,
          annotations: {
            'org.opencontainers.image.title': title,
            'dev.stealify.triplet': u.triplet,
            'dev.stealify.version': version,
          },
        },
      ],
      annotations: {
        'org.opencontainers.image.ref.name': u.name + ':' + version,
        'org.opencontainers.image.version': version,
        'dev.stealify.specifier': specifier,
        'dev.stealify.semver': semver,
        'dev.stealify.triplet': u.triplet,
        'dev.stealify.revision': String(rev),
      },
    };
    const manBytes = utf8Bytes(JSON.stringify(manifestObj, null, 2) + '\n');
    const manHex = sha256Hex(manBytes);
    const manDigest = 'sha256:' + manHex;
    writeBytes(outRoot + '/blobs/sha256/' + manHex, manBytes);

    const manifestDesc = {
      mediaType: 'application/vnd.oci.image.manifest.v1+json',
      digest: manDigest,
      size: manBytes.length,
      annotations: {
        'org.opencontainers.image.ref.name': u.name + ':' + version,
        'org.opencontainers.image.version': version,
        'dev.stealify.specifier': specifier,
        'dev.stealify.triplet': u.triplet,
      },
    };

    /* 4. Emit self-contained single-unit registry manifest in out/units/<name>/ */
    const unitDir = outRoot + '/units/' + u.name;
    mkdir(unitDir);
    writeJson(unitDir + '/oci-layout', ociLayoutObj);
    writeBytes(unitDir + '/manifest.json', manBytes);
    writeJson(unitDir + '/index.json', {
      schemaVersion: 2,
      mediaType: 'application/vnd.oci.image.index.v1+json',
      manifests: [manifestDesc],
    });

    indexManifests.push(manifestDesc);
    records.push({
      name: u.name,
      version,
      specifier,
      manifestDigest: manDigest,
      binaryDigest: binDigest,
      binaryBytes: binBytes.length,
      unitDir,
    });
  }

  /* 5. Emit aggregate out/index.json */
  const indexPath = outRoot + '/index.json';
  writeJson(indexPath, {
    schemaVersion: 2,
    mediaType: 'application/vnd.oci.image.index.v1+json',
    manifests: indexManifests,
  });

  fs.close();
  return { indexPath, unitCount: records.length, units: records };
}
