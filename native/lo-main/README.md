# `lib/lo-main`: Awesome OS Native & JavaScript Runtime Main Entrypoint

The `lo-main` component encapsulates the primary runtime entrypoint for `lo` executables and self-hosting tools (`lo-runtime-build.exe`).

## Features

1. **Native Entrypoint (`lo_main.cc` & `lo_main.h`)**:
   - Manages process initialization, V8 isolate creation, start time recording (`b8g::hrtime()`), and unbuffered I/O.
   - CLI parsing for `--version`, `--help`, `--create-snapshot`, and `--snapshot`.
   - V8 startup snapshot serialization and zero-copy hydration.
   - Decoupled from the root workspace so it can be built, linked, and tested as an independent component.

2. **JavaScript Main Entrypoint (`main.js`)**:
   - Standalone CLI dispatcher:
     - `eval <expr>`, `--eval=<expr>`, `-e <expr>`
     - `build [components...]` (Direct `@component-manager/b8g-component` integration)
     - `repl` (Interactive REPL)
     - `script.js [args...]` (Direct script execution with `main()` and `default()` export dispatch)
   - Resilient standard I/O fallback: Ensures `console.log`, `console.error`, `console.warn`, and `console.info` always write to output even before `core.write_string` or full file descriptors are mapped.

3. **Stubs & Interface Signatures**:
   - Includes `.ifs`, `.def`, `.lib`, and `.stub.so` for early-cutoff Merkle-DAG dependency resolution within `@component-manager/b8g-component`.

## Usage in C++

```cpp
#include "lib/lo-main/lo_main.h"

int main(int argc, char** argv) {
  return lo_main(argc, argv);
}
```
