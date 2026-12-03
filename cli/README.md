# `stealify/modules/cli`

Canonical build-once CLI entrypoint (`stealify.exe`) and pure StealifyLang `stealify.mts` dispatcher.

- **`cli.cc`**: Permanent C++20 bootstrap linked ONLY against `b8g-stealify-abi.h`. Loads `b8g-v8.dll` (or `ecma-script-vm-eval.dll` fallback) and dispatches `./stealify.mts` → `<exeDir>/stealify.mts` → native REPL.
- **`stealify.mts`**: Pure StealifyLang CLI (`0` `node:*` imports; uses `globalThis.lo` + `globalThis.stealifyModules`) — edit freely with zero C++ rebuilds.
- **`build.mts`**: `stealify/lang` `defineBuild` driver (`stealify --node build.mts --build-exe --out=<BIN_DIR>`).
