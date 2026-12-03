# `lo/lib/v8` — V8 Diagnostics, Profiler, Serialization & Patching System

The `lo/lib/v8` library provides runtime engine introspection, Chrome DevTools heap profiling, structured data serialization (`ValueSerializer`), flag configuration, and a built-in **V8 source patching engine**.

---

## 1. Architectural Highlights

- **V8 Engine Binding (`v8_binding.cc`):** The primary V8 JavaScript engine bridge lives in [`lib/v8/v8_binding.cc`](file:///e:/awesome-os/lo/lib/v8/v8_binding.cc). It implements `b8g::CreateIsolate`, V8 Fast API Call binders, isolate lifecycle management, `lo_api_t` LO-ABI C bridge, external reference registration, and startup snapshot handling. Decoupling this allows future alternative engine backends (QuickJS, JSC, SpiderMonkey) while keeping the host runtime engine-agnostic.
- **Unified Engine Monolith (`v8_monolith.lib` / `libv8_monolith.a`):** Prebuilt static engine monoliths and vendor headers reside directly inside [`lib/v8`](file:///e:/awesome-os/lo/lib/v8), consolidating all V8 binaries, headers (`include/`), libc++ (`third_party/`, `buildtools/`), and engine bindings into a single self-contained component.
- **V8 Diagnostics & Profiling (`v8_diagnostics.cc` / `v8_diagnostics.h`):** Dedicated engine addon providing Chrome DevTools heap snapshots, heap space metrics, garbage collection controls, and bytecode cache version tags.
- **Node.js `node:v8` Compatibility:** Directly powers the `node:v8` standard library interface.
- **Dynamic V8 Flags:** Allows runtime modification of V8 behavior (e.g. `--trace-gc`, `--max-old-space-size`).
- **Integrated Patching Engine:** Mechanizes inspection, verification, and application of patches directly against upstream V8 checkouts.

---

## 2. JavaScript API (`lo/lib/v8.js`)

```javascript
import v8 from 'lo::v8.js' // or import v8 from 'node:v8'

// 1. Get Top-Level Heap Statistics
const stats = v8.getHeapStatistics()
console.log(`Used Heap: ${stats.used_heap_size / 1024 / 1024} MB`)
console.log(`Heap Limit: ${stats.heap_size_limit / 1024 / 1024} MB`)

// 2. Write Chrome DevTools Heap Snapshot
v8.writeHeapSnapshot('profile.heapsnapshot')

// 3. Set V8 Flags at Runtime
v8.setFlagsFromString('--trace-gc --expose-gc')

// 4. Inspect Cached Data Version Tag
const versionTag = v8.cachedDataVersionTag()
console.log(`V8 Bytecode Version Tag: 0x${versionTag.toString(16)}`)
```

---

## 3. V8 Source Patching Engine (`patch.js`)

When building Google V8 from source or bumping branch-heads, certain platforms require targeted patches (such as Fast API receiver fixes, Windows SDK 26100 shims, or missing standard library includes).

The `lo/lib/v8/patch.js` tool automates this workflow:

### CLI Usage:
```bash
# 1. List available patches
node lo/lib/v8/patch.js --list

# 2. Dry-run verify patches against a V8 source checkout
node lo/lib/v8/patch.js --check /path/to/v8

# 3. Apply all active patches cleanly
node lo/lib/v8/patch.js --apply /path/to/v8

# 4. Reverse patches
node lo/lib/v8/patch.js --reverse /path/to/v8
```

### Programmatic API:
```javascript
import { listPatches, checkPatches, applyPatches } from 'lo::v8/patch.js'

const patches = await listPatches()
const checkResults = await checkPatches('/path/to/v8')
if (checkResults.every(r => r.status === 'pass')) {
  await applyPatches('/path/to/v8')
}
```

---

## 4. Universal V8 Startup Snapshots & Generational Branching

Because startup snapshots are an engine-specific V8 feature (`v8::SnapshotCreator`), the snapshot engine is deeply integrated into `lo/lib/v8`:

```javascript
import v8 from 'lo::v8.js' // or import { createSnapshot, branchSnapshot, startupSnapshot } from 'node:v8'

// 1. Create a cold baseline snapshot (Generation 0)
const base = v8.createSnapshot(`
  globalThis.sharedConfig = { region: "us-east-1" };
`, { name: 'base-v1' });

// 2. Branch a new tenant snapshot (Generation 1) with Merkle lineage
const tenant = base.branch(`
  globalThis.tenantId = "alpha";
`, { name: 'tenant-alpha' });

// 3. Save or load snapshots
tenant.save('tenant-alpha.snap');
const loaded = v8.loadSnapshot('tenant-alpha.snap');

// 4. Node.js startupSnapshot compatibility
if (v8.startupSnapshot.isBuildingSnapshot()) {
  v8.startupSnapshot.addDeserializeCallback(() => {
    console.log('Rehydrated from V8 startup snapshot!');
  });
}
```

---

## 5. Self-Hosted T2 SDE Build Integration

V8 builds are driven via GN and Ninja from `project_root/v8` using platform build definitions:
- `args.linux.x64.gn`
- `args.linux.arm64.gn`
- `args.win.x64.gn`
- `args.mac.arm64.gn`

The T2 package recipe (`lo/t2/package/develop/v8/`) orchestrates:
1. Fetching upstream V8 source.
2. Applying all patches from `v8/patches/` via `lo/lib/v8/patch.js`.
3. Generating GN Ninja configurations.
4. Compiling `libv8_monolith.a` / `v8_monolith.lib`.
5. Staging monolith libraries and headers directly for self-hosted `lo` builds.

