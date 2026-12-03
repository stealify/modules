# 📸 Universal Snapshot Engine (`lo/lib/snapshot`)

> **Universal Snapshot Engine for `lo` & External Runtimes**  
> **Source Files:** [`snapshot.h`](file:///e:/awesome-os/lo/lib/snapshot/snapshot.h) | [`snapshot.cc`](file:///e:/awesome-os/lo/lib/snapshot/snapshot.cc) | [`snapshot.js`](file:///e:/awesome-os/lo/lib/snapshot.js)  
> **Target Subsystems:** [lo/main.cc](file:///e:/awesome-os/lo/main.cc) | [lo/lib/scheduler](file:///e:/awesome-os/lo/lib/scheduler/README.md) | [MASTER.md](file:///e:/awesome-os/MASTER.md)

---

## 🧭 1. Architectural Motivation

Traditionally, JavaScript runtimes (Node.js, Deno, Bun, and bare `lo`) default to executing a primary script (e.g. `main.js`) as the process entrypoint. Upon every cold boot:

1. The kernel loads the binary into memory.
2. The runtime reads `main.js` from disk or embedded string buffers.
3. V8's lexer and parser tokenize the entire text source into an Abstract Syntax Tree (AST).
4. Ignition compiles bytecode, and standard global objects are initialized.

This cold-start bootstrap consumes several milliseconds and CPU cycles.

The `lo/lib/snapshot` library turns snapshot creation and loading into a **first-class modular library** usable across:

- **Normal `lo` Runtime:** Directly create or load snapshots from the CLI (`lo --create-snapshot=lo.snap`, `lo --snapshot=lo.snap`).
- **PID 1 Schedulers:** Instant multi-core isolate inflation under $< 2\text{ ms}$.
- **Third-Party Embedded Hosts & Runtimes:** Including [`snapshot.h`](file:///e:/awesome-os/lo/lib/snapshot/snapshot.h) allows any C/C++ engine to serialize and deserialize V8 execution contexts with zero dependencies on Node.js or `main.js`.

---

## ⚡ 2. C/C++ API Reference (`snapshot.h`)

```c
#include "lo/lib/snapshot/snapshot.h"

// 1. Create a cold baseline snapshot from source
lo_snapshot_options_t options = {
    .name = "app_baseline",
    .entry_script_name = "bundle.js",
    .global_obj_name = "lo",
    .include_builtins = 1,
    .optimize_for_startup = 1
};

lo_snapshot_blob_t blob;
int rc = lo_snapshot_create(js_code, js_len, &options, &blob);

// 2. Save snapshot to disk with checksum & metadata header
lo_snapshot_save_file(&blob, "bundle.snap");

// 3. Load snapshot in another process or machine
lo_snapshot_blob_t loaded_blob;
lo_snapshot_load_file("bundle.snap", &loaded_blob);

// 4. Pass directly into isolate creation
v8::Isolate::CreateParams create_params;
v8::StartupData startup_data = { loaded_blob.data, (int)loaded_blob.size };
create_params.snapshot_blob = &startup_data;
v8::Isolate* isolate = v8::Isolate::New(create_params);
```

---

## 📦 3. Binary Format (`LOSNAP\x01\x00`)

Snapshot files saved via `lo_snapshot_save_file` include an 8-byte magic header, format versioning, and an FNV-1a checksum to ensure corruption-free startup:

```text
+-----------------------+---------+--------+------------------+
| Magic ("LOSNAP\x01\x00") | Version | Format | Checksum (FNV-1a)|
| 8 Bytes               | 4 Bytes | 4 Bytes| 8 Bytes          |
+-----------------------+---------+--------+------------------+
| Timestamp (µs)        | Gen     | IsHot  | Data Size (N)    |
| 8 Bytes               | 4 Bytes | 4 Bytes| 8 Bytes          |
+-----------------------+---------+--------+------------------+
| Name (64 Bytes null-padded)                                 |
+-------------------------------------------------------------+
| Raw V8 Snapshot Payload (N Bytes)                           |
+-------------------------------------------------------------+
```

If a raw V8 `StartupData` blob without the header is provided, `lo_snapshot_load_file` automatically detects and loads it transparently.

---

## 🚀 4. CLI Usage in `lo` Runtime

```bash
# 1. Create a snapshot from the runtime's default main.js
lo --create-snapshot=lo.snap

# 2. Create a snapshot from a specific bundle or script
lo --create-snapshot=app.snap --entry=dist/server.js

# 3. Boot directly from the precompiled snapshot (instant cold start)
lo --snapshot=app.snap
```

---

## 🛠️ 5. JavaScript API (`snapshot.js`)

```javascript
import { createSnapshot, loadSnapshot, captureHotSnapshot } from 'lo/lib/snapshot.js';

// Create and save snapshot
const snap = createSnapshot('globalThis.appName = "AwesomeOS";');
snap.save('my_app.snap');

// Capture hot generation-2 checkpoint before tearing down an active context
const hot = captureHotSnapshot('tenant_42_checkpoint');
hot.save('tenant_42.snap');
```

---

## 🌳 6. Hierarchical Snapshot Stacking & Branching

Snapshots can be stacked hierarchically into a **Merkle Tree / Branching DAG**, allowing child workloads to inherit a shared baseline without duplicating memory:

```mermaid
flowchart TD
    G0["Base Snapshot (G0: Runtime Builtins & Polyfills)"]
    G1A["Branch A (G1: HTTP Router + Tenant Auth)"]
    G1B["Branch B (G1: MySQL Wire Interceptor + Cache)"]
    G2A1["Hot Checkpoint (G2: Tenant 1 Warm JIT)"]
    G2A2["Hot Checkpoint (G2: Tenant 2 Warm JIT)"]

    G0 -->|"base.branch('...') "| G1A
    G0 -->|"base.branch('...') "| G1B
    G1A -->|"captureHotSnapshot()"| G2A1
    G1A -->|"captureHotSnapshot()"| G2A2
```

### Branching API (`snapshot.js`)

```javascript
import { createSnapshot } from 'lo/lib/snapshot.js';

// 1. Create root baseline snapshot (Generation 0)
const base = createSnapshot('/* runtime primitives & stdlib */', { name: 'base' });

// 2. Branch A: Stack HTTP server definitions on top (Generation 1)
const branchHttp = base.branch('/* HTTP Router & endpoints */', { name: 'branch-http' });

// 3. Branch B: Stack MySQL interceptor definitions on top (Generation 1)
const branchSql = base.branch('/* MySQL proxy & tenant schemas */', { name: 'branch-mysql' });

console.log(branchHttp.parentName); // "base"
console.log(branchHttp.generation); // 1
```

### In-Memory & Storage Mechanics

- Every branched snapshot records `parent_hash`, `parent_name`, and an incremented `generation` inside its `LOSNAP\x01\x00` binary header.
- Content-Addressable Storage (CAS) on NVMe stores snapshots by their FNV-1a content hash, enabling deduped child storage.
- **V8 Native Multi-Context Snapshots:** `v8::SnapshotCreator` also supports baking multiple branches into a single snapshot blob using `creator.AddContext(branchContext)` alongside `creator.SetDefaultContext(baseContext)`. When inflating, embedders select the specific branch context index on demand.

---

## 🔌 7. Native Extensions, C++ Bindings & The External References Table

When adding native C/C++ extensions or LO-ABI modules to a snapshotted runtime, special mechanics apply.

### Why Raw C++ Pointers Cannot Be Serialized

V8's heap serializer serializes JavaScript objects, closures, strings, numbers, prototypes, and bytecode. However:

- **ASLR (Address Space Layout Randomization):** When an executable or dynamic library restarts or runs on another machine, functions and globals are loaded at randomized memory addresses.
- If V8 saved raw 64-bit function pointers (e.g. `0x7fff5a201b40`), restoring the snapshot would branch into invalid memory and cause segmentation faults.

### The Solution: Automated V8 External References Table in LO-ABI

To freeze native C++ callbacks inside a snapshot, V8 requires an array of function pointers (`const intptr_t* external_references`).

In AwesomeOS and `lo`, this mechanism is **fully automated**:

1. **Core Builtin Table:** All core runtime callbacks (`b8g::Print`, `b8g::HRTime`, `lo_api_slow_callback_adapter`, Fast API calls) are automatically registered into `b8g::get_external_references()`.
2. **Automated LO-ABI Module Registration:** Whenever any native plugin registers methods via the LO-ABI (`lo->set_method` or `lo->set_fast_method`), the runtime automatically appends the slow and fast function pointers to the global table.
3. **Automatic Binding on Snapshot & Boot:**
   - `lo_snapshot_create` automatically supplies `lo_get_external_references()` to `v8::SnapshotCreator` if no custom table is provided.
   - `b8g::CreateIsolate` automatically passes `create_params.external_references = b8g::get_external_references();` on isolate startup.

```cpp
#include "lo/lib/snapshot/snapshot.h"

// In custom native C addons:
// Function pointers registered via the LO-ABI are automatically gathered:
void init_my_addon(lo_env_t* env, lo_module_t* mod, const lo_api_t* lo) {
  lo->set_method(mod, "computeHash", MyComputeHash); // Automatically registered!
}

// Or manually register custom function pointers if needed:
lo_register_external_reference(reinterpret_cast<intptr_t>(MyCustomCallback));
```

#### How Index-Based Mapping Works

1. **At Serialization Time:** When V8 encounters a `FunctionTemplate` pointing to an address in `external_references`, it serializes the **table index** (e.g., `#3`) instead of the raw pointer address.
2. **At Inflation Time:** When `b8g::CreateIsolate` or a child isolate boots from the snapshot, the matching table is provided. V8 looks up index `#3` and links the active memory address instantly without crashing.

---

### 🛡️ The LO-ABI Invariant: Decoupling Shape from Kernel State

When writing native modules for snapshot compatibility:

1. **Snapshot Static Shapes & Dispatch Tables:**
   - Class prototypes, methods registered via LO-ABI (`lo_api_set_method`, `lo_api_set_fast_method`), constants, and module namespaces can safely live inside the snapshot.
2. **Keep OS/Kernel Resources Ephemeral:**
   - **Never** attempt to serialize live OS kernel resources inside a snapshot (open TCP/UDP socket file descriptors, open file handles, running OS threads, or raw `malloc` buffers allocated outside V8 heap).
   - Kernel resources must be initialized lazily or re-armed during the first event-loop tick after isolate wake (`postInflate` callback or incoming connection hook).
