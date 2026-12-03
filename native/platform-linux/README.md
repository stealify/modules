# `lo/lib/platform-linux` — Native Linux / POSIX Kernel Syscall Subsystem

This module contains the native Linux and POSIX kernel syscall bindings for the `lo` runtime, fully refactored to the pure **LO-ABI** standard.

It consolidates POSIX filesystem, memory, task management, dynamic loading, and scheduler syscalls formerly distributed across `lib/core` and `lib/system`.

---

## Key Subsystems

1. **Process & CPU Management**:
   - `vfork`, `vexecve`, `vfexecve`, `execve`
   - `sched_setaffinity`, `sched_getaffinity` (hardware CPU core affinity pinning)
   - `waitpid`, `kill`, `exit`, `reboot`
   - `getpid`, `getppid`, `getrusage`, `clock_gettime`

2. **Virtual Memory & Kernel IPC**:
   - `mmap`, `munmap`, `mprotect`, `madvise` (`MADV_HUGEPAGE`)
   - `memfd_create` (in-memory anonymous file descriptors)
   - `shm_open`, `shm_unlink` (POSIX shared memory)
   - `msync`, `malloc`, `calloc`, `realloc`, `free`

3. **VFS File Descriptors & Device I/O**:
   - `open`, `close`, `read`, `write`, `pread`, `lseek`, `fstat`, `stat`, `lstat`, `fstatat`
   - `copy_file_range` (zero-copy kernel file copying)
   - `getdents64` (raw kernel directory iteration)
   - `ioctl` (device and socket control)
   - `mknod`, `unlink`, `rename`, `access`, `readlink`, `mkdir`, `rmdir`, `chdir`, `fchdir`

4. **Dynamic Linker (`libdl`)**:
   - `dlopen`, `dlsym`, `dlclose`, `dlerror`

---

## Component ABI Specification

- **Header**: `#include "binding.h"`
- **Capability Table**: `static const component_api_t* g_component = nullptr;`
- **Entry Point**: `COMPONENT_MODULE(platform_linux, init_platform_linux)`
- **V8 Decoupling**: 100% free of `<v8.h>`, `v8::Isolate*`, or `Local<ObjectTemplate>`. Can run directly in B8G or in Node.js via the Component ABI bridge.
