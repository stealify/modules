# `lo/lib/platform-windows` — Native Windows (Win32 / CRT) Kernel Subsystem

This module contains the native Windows kernel and CRT syscall bindings for the `lo` runtime, fully refactored to the pure **LO-ABI** standard.

It consolidates Windows filesystem, memory, console VT handling, process, and dynamic library loader syscalls formerly distributed across `lib/core2` and `lib/win`.

---

## Key Subsystems

1. **CRT Memory Management**:
   - `malloc`, `calloc`, `realloc`, `free`
   - `memcpy`, `memset`, `memmove`

2. **CRT File I/O & Filesystem**:
   - `_open`, `_close`, `_read`, `_write`, `_lseek`
   - `_stat`, `_fstat`, `_unlink`, `rename`
   - `_mkdir`, `_rmdir`, `_chdir`, `_getcwd`

3. **Win32 Virtual Memory (Kernel32)**:
   - `VirtualAlloc`, `VirtualFree`, `VirtualProtect`

4. **Win32 Dynamic Linker (Kernel32)**:
   - `LoadLibraryA`, `GetProcAddress`, `FreeLibrary`, `GetLastError`

5. **Win32 Process & High-Resolution Timing**:
   - `GetCurrentProcessId`, `ExitProcess`, `Sleep`
   - `QueryPerformanceCounter`, `QueryPerformanceFrequency`

6. **Win32 Console & VT Processing**:
   - `GetStdHandle`, `GetConsoleMode`, `SetConsoleMode`
   - `ENABLE_VIRTUAL_TERMINAL_PROCESSING` (native ANSI escape parsing)

7. **Win32 Windowing, Transparent Overlays & GUI (User32 / Gdi32)**:
   - `showTransparentWindow`: Frameless, topmost, transparent text overlay (pure C++ replacement for WPF/C# scripts)
   - `createTransparentWindow`, `closeWindow`: Window creation and lifecycle control
   - `messageBox`: Native Win32 modal message dialog
   - `TransparentWindow.show(...)` helper entity

---

## Component ABI Specification

- **Header**: `#include "binding.h"`
- **Capability Table**: `static const component_api_t* g_component = nullptr;`
- **Entry Point**: `COMPONENT_MODULE(platform_windows, init_platform_windows)` (with `platform`, `core` aliases)
- **V8 Decoupling**: 100% free of `<v8.h>`, `v8::Isolate*`, or `Local<ObjectTemplate>`.
