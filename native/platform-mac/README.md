# `lo/lib/platform-mac` — Native macOS (Darwin / Mach / BSD) Kernel Subsystem

This module contains native Darwin, Mach, and BSD kernel syscall bindings for the `lo` runtime, fully adhering to the pure **LO-ABI** standard.

It provides macOS-specific platform capabilities including Mach task inspection, BSD `kqueue`/`kevent` event notifications, Apple Silicon `MAP_JIT` page mapping, and `dyld` binary resolution.

---

## Key Subsystems

1. **Mach Kernel & Task Management**:
   - `task_self` (`mach_task_self`)
   - `task_info` (`TASK_BASIC_INFO`, resident/virtual memory reporting)
   - `getpid`, `getppid`, `kill`, `waitpid`, `exit`, `usleep`
   - `clock_gettime` (`CLOCK_REALTIME`, `CLOCK_MONOTONIC`)

2. **Virtual Memory & Apple Silicon JIT**:
   - `mmap`, `munmap`, `mprotect`, `msync`
   - `MAP_JIT` (`0x0800`): Required on Darwin ARM64 (Apple Silicon) for allocating executable memory pages without triggering kernel code-signing integrity violations (`CS_KILL`).
   - `malloc`, `calloc`, `realloc`, `free`

3. **BSD `kqueue` Event Loop & VFS**:
   - `kqueue`, `kevent`: High-performance asynchronous kernel event multiplexing (file changes, socket I/O, signals, timers, child process state).
   - `open`, `close`, `read`, `write`, `lseek`, `fstat`, `stat`, `lstat`, `fcntl`, `ftruncate`
   - `unlink`, `rename`, `access`, `readlink`, `mkdir`, `rmdir`, `chdir`, `getcwd`
   - `opendir`, `readdir`, `closedir`

4. **Dynamic Linker (`dyld` / `libdl`)**:
   - `dlopen`, `dlsym`, `dlclose`, `dlerror`
   - `get_executable_path` (`_NSGetExecutablePath`): Resolves the real filesystem path of the current process image.

---

## Component ABI Specification

- **Header**: `#include "binding.h"`
- **Capability Table**: `static const component_api_t* g_component = nullptr;`
- **Entry Point**: `COMPONENT_MODULE(platform_mac, init_platform_mac)`
- **V8 Decoupling**: 100% free of `<v8.h>`, `v8::Isolate*`, or `Local<ObjectTemplate>`. Can run directly in B8G or in Node.js via the Component ABI bridge.
