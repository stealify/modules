# load-node-addon

Dynamic Node.js native addon (`.node`) loader and Node-API (N-API) runtime for Awesome OS / B8G.

## Overview

`load-node-addon` enables B8G to execute unmodified, precompiled Node.js native `.node` modules directly inside Awesome OS.

Modern Node native addons compile against Node-API (N-API), an ABI-stable C interface defined by Node.js. `load-node-addon` implements the complete Node-API runtime layer over B8G's V8 isolate and context, allowing native modules (such as `better-sqlite3`, `bcrypt`, `canvas`, `lmdb`, `tree-sitter`, and others) to run natively without requiring full Node.js.

---

## The `node.dll` Method on Windows

On Windows, native `.node` binaries are standard Portable Executable (PE) dynamic libraries. When linked using `node-gyp` or `cmake-js`, they bind against `node.lib`, which embeds an import dependency on `node.dll` (or `node.exe`) for all `napi_*` symbols.

To satisfy the Windows PE loader at runtime:

1. `load-node-addon` compiles `load_node_addon.cc` and exports all `napi_*` functions using `__declspec(dllexport)`.
2. It links a dedicated `node.dll` (and associated `node.lib`) in `lib/load-node-addon/.build-cache/<arch>/` and mirrors it to the component and application directories.
3. When `LoadLibraryExA` loads a `.node` binary, the Windows dynamic linker finds `node.dll` in the current directory or search path and resolves all N-API imports without missing symbol errors (`0xC0000135`).

---

## Dual-Bridge Architecture

```
                       ┌──────────────────────────────────────────────┐
                       │          Standard .node Addon                │
                       │     (sqlite3.node, bcrypt.node, etc.)        │
                       └──────────────────────┬───────────────────────┘
                                              │ imports napi_*
                                              ▼
                                   ┌──────────────────────┐
                                   │       node.dll       │
                                   │  (load_node_addon)   │
                                   └──────────┬───────────┘
                                              │
                     ┌────────────────────────┴────────────────────────┐
                     ▼                                                 ▼
        ┌─────────────────────────┐                       ┌─────────────────────────┐
        │       Node-API C        │                       │     Dynamic Loader      │
        │     Runtime Layer       │                       │    (PE / ELF loader)    │
        │  • napi_create_*        │                       │  • LoadLibraryExA       │
        │  • napi_define_prop*    │                       │  • dlopen (RTLD_GLOBAL) │
        │  • napi_wrap / unwrap   │                       │  • napi_register_module │
        └────────────┬────────────┘                       └────────────┬────────────┘
                     │                                                 │
                     └────────────────────────┬────────────────────────┘
                                              ▼
                                 ┌─────────────────────────┐
                                 │    B8G V8 Engine Core   │
                                 │  (Isolate & Context)    │
                                 └─────────────────────────┘
```

1. **Node-API C Runtime Layer (`load_node_addon.cc` & `node_api.h`)**:
   - Implements scopes (`napi_open_handle_scope`, `napi_open_escapable_handle_scope`).
   - Implements primitives (`napi_create_string_utf8`, `napi_create_int32`, `napi_get_value_*`).
   - Implements objects & properties (`napi_create_object`, `napi_define_properties`, `napi_set_named_property`).
   - Implements callbacks & functions (`napi_create_function`, `napi_call_function`, `napi_get_cb_info`).
   - Implements memory & buffers (`napi_create_buffer`, `napi_create_arraybuffer`, `napi_get_buffer_info`).
   - Implements wrapping (`napi_wrap`, `napi_unwrap`, `napi_remove_wrap`).
   - Implements async tasks and promises (`napi_create_promise`, `napi_resolve_deferred`, `napi_create_async_work`).

2. **Dynamic Addon Loader**:
   - Loads `.node` shared libraries via `LoadLibraryExA` on Windows and `dlopen(RTLD_NOW | RTLD_GLOBAL)` on POSIX.
   - Discovers and invokes the canonical `napi_register_module_v1` export (with fallback to `node_module_register`).
   - Returns the exported module object into the caller's V8 context.

---

## JavaScript Usage

### Direct Import

```javascript
import { loadNodeAddon } from '@awesome-os/b8g/lib/load-node-addon'

const myAddon = loadNodeAddon('./path/to/my_addon.node')
myAddon.someExportedFunction()
```

### Module `require()` Hook (`Module._extensions['.node']`)

When using `lo-main`'s Node-compatible module loader:

```javascript
import { createRequire } from 'node:module'
const require = createRequire(import.meta.url)

// Automatically delegates to loadNodeAddon under the hood
const addon = require('./my_addon.node')
```

---

## Component Build

```bash
# Build component artifacts to .build-cache/<arch>/
b8g build lib/load-node-addon
```

Artifacts and linking stubs produced (in both `lib/load-node-addon/` and `.build-cache/<arch>/`):

- `node.dll` (Windows shared runtime library providing all N-API exports)
- `node.lib` (PE import library generated during compilation)
- `node.def` & `load-node-addon.def` (Windows Module-Definition files for `link /def` or `dlltool`)
- `node.ifs` & `load-node-addon.ifs` (LLVM 3.0 Interface Stubs)
- `node.stub.so` & `load-node-addon.stub.so` (ELF machine-code-free ABI stub shared libraries for `-lnode`)
- `node.stub.lib` & `load-node-addon.stub.lib` (Machine-code-free Windows import libraries for `node.lib`)
- `load_node_addon.o` & `load_node_addon.lib` (C++ compiled object and static archive)
- `load-node-addon.api.digest` (SHA-256 Merkle-DAG early-cutoff digest)

### Linking Against Node-API Stubs

Third-party addons can link against these stubs across platforms without needing full binaries:

- **Windows MSVC/Clang-cl**: Link against `node.lib` or `node.stub.lib` (derived from `node.def`).
- **Linux/POSIX**: Link against `node.stub.so` or with LLVM interface stub `node.ifs`.
