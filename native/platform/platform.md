# 🌐 Unified Platform API (`lo/lib/platform.js`)

The **Unified Platform API** provides a standardized, isomorphic operating system contract for the `lo` runtime and AwesomeOS. It bridges the gap between raw, kernel-specific syscalls and application code, allowing developers to write **100% cross-platform systems code** without branching on `isWin` or `process.platform`.

---

## 1. Architectural Overview

```
┌─────────────────────────────────────────────────────────────────────────┐
│              Applications & lo Libraries (fs.js, repl.js)               │
│                                                                         │
│             import platform, { O_RDONLY, O_CREAT, PROT_READ }           │
│                         from 'lo::platform.js';                      │
└────────────────────────────────────┬────────────────────────────────────┘
                                     │ Standard Calls: open(), mmap(), hrtime()
                                     ▼
┌─────────────────────────────────────────────────────────────────────────┐
│                     lo/lib/platform.js (Unified API)                    │
├────────────────────────────┬─────────────────────────────┬──────────────┤
│  Linux / POSIX Translation │   Win32 / CRT Translation   │ macOS Darwin │
└─────────────┬──────────────┴──────────────┬──────────────┴───────┬──────┘
              │                             │                      │
              ▼                             ▼                      ▼
┌────────────────────────────┐┌────────────────────────────┐┌─────────────┐
│   lo/lib/platform-linux    ││   lo/lib/platform-windows  ││platform-mac │
│                            ││                            ││             │
│ • open, read, write, close ││ • _open, _read, _close     ││• POSIX VFS  │
│ • mmap, munmap, mprotect   ││ • VirtualAlloc, VFree      ││• MAP_JIT    │
│ • dlopen, dlsym, dlclose   ││ • LoadLibraryA, GetProc    ││• libdl/dyld │
│ • clock_gettime (Monotonic)││ • QPC / QPF (Monotonic)    ││• kqueue     │
│ • vfork, sched_affinity    ││ • Console VT Processing    ││• Mach tasks │
└────────────────────────────┘└────────────────────────────┘└─────────────┘
```

---

## 2. Core Subsystems & Normalization

### 2.1 File & Descriptor I/O (VFS)

The unified VFS layer abstracts the differences across POSIX file descriptors, Darwin BSD descriptors, and Windows CRT file handles:

| Unified Method | POSIX / Linux Backend | Windows Backend | macOS (Darwin) Backend | Semantics |
| :--- | :--- | :--- | :--- | :--- |
| `platform.open(path, flags, mode)` | `open(path, flags, mode)` | Translates flags $\to$ `_open(path, flags, mode)` | `open(path, flags, mode)` | Returns non-negative integer fd on success, `-1` on error. |
| `platform.read(fd, buf, len, off)` | `read(fd, ptr, len)` | `_read(fd, ptr, len)` | `read(fd, ptr, len)` | Reads up to `len` bytes into typed buffer. |
| `platform.write(fd, buf, len, off)` | `write(fd, ptr, len)` | `_write(fd, ptr, len)` | `write(fd, ptr, len)` | Writes up to `len` bytes from typed buffer. |
| `platform.close(fd)` | `close(fd)` | `_close(fd)` | `close(fd)` | Closes the file descriptor. |
| `platform.lseek(fd, off, whence)` | `lseek(fd, off, whence)` | `_lseek(fd, off, whence)` | `lseek(fd, off, whence)` | Repositions file offset (`SEEK_SET`, `SEEK_CUR`, `SEEK_END`). |
| `platform.unlink(path)` | `unlink(path)` | `_unlink(path)` | `unlink(path)` | Deletes a filesystem path. |
| `platform.rename(old, new)` | `rename(old, new)` | `rename(old, new)` | `rename(old, new)` | Renames or moves a file. |
| `platform.mkdir(path, mode)` | `mkdir(path, mode)` | `_mkdir(path)` | `mkdir(path, mode)` | Creates directory (Windows ignores mode). |
| `platform.rmdir(path)` | `rmdir(path)` | `_rmdir(path)` | `rmdir(path)` | Removes an empty directory. |
| `platform.chdir(path)` | `chdir(path)` | `_chdir(path)` | `chdir(path)` | Changes active working directory. |
| `platform.getcwd(buf, len)` | `getcwd(buf, len)` | `_getcwd(buf, len)` | `getcwd(buf, len)` | Returns current working directory string. |

### 2.2 Virtual Memory Subsystem

Direct kernel page-level allocation without userland heap fragmentation:

| Unified Method | POSIX / Linux Backend | Windows Backend | macOS Backend | Semantics |
| :--- | :--- | :--- | :--- | :--- |
| `platform.mmap(addr, len, prot, flags)` | `mmap(addr, len, prot, flags, -1, 0)` | `VirtualAlloc(addr, len, MEM_COMMIT \| MEM_RESERVE, winProt)` | `mmap(addr, len, prot, flags \| (prot & PROT_EXEC ? MAP_JIT : 0), -1, 0)` | Allocates anonymous page-aligned virtual memory. Automatically applies `MAP_JIT` on Apple Silicon. |
| `platform.munmap(addr, len)` | `munmap(addr, len)` | `VirtualFree(addr, 0, MEM_RELEASE)` | `munmap(addr, len)` | Releases virtual memory pages back to OS. |
| `platform.mprotect(addr, len, prot)` | `mprotect(addr, len, prot)` | `VirtualProtect(addr, len, winProt, &oldProt)` | `mprotect(addr, len, prot)` | Changes page access permissions. |

**Protection Mapping Matrix**:

* `PROT_NONE` $\longleftrightarrow$ `PAGE_NOACCESS` (0x01)
* `PROT_READ` $\longleftrightarrow$ `PAGE_READONLY` (0x02)
* `PROT_READ | PROT_WRITE` $\longleftrightarrow$ `PAGE_READWRITE` (0x04)
* `PROT_READ | PROT_EXEC` $\longleftrightarrow$ `PAGE_EXECUTE_READ` (0x20)
* `PROT_READ | PROT_WRITE | PROT_EXEC` $\longleftrightarrow$ `PAGE_EXECUTE_READWRITE` (0x40)

### 2.3 Dynamic Linker (`libdl` / `dyld`)

Runtime loading of foreign C/C++ shared libraries and symbol extraction:

| Unified Method | POSIX / Linux Backend | Windows Backend | macOS Backend | Semantics |
| :--- | :--- | :--- | :--- | :--- |
| `platform.dlopen(path, flags)` | `dlopen(path, flags)` | `LoadLibraryA(path)` | `dlopen(path, flags)` | Loads `.so`, `.dylib`, or `.dll`. Returns opaque handle pointer. |
| `platform.dlsym(handle, sym)` | `dlsym(handle, sym)` | `GetProcAddress(handle, sym)` | `dlsym(handle, sym)` | Resolves exported function or variable pointer. |
| `platform.dlclose(handle)` | `dlclose(handle)` | `FreeLibrary(handle)` | `dlclose(handle)` | Unloads the dynamic library. |
| `platform.dlerror()` | `dlerror()` | Formats Win32 `GetLastError()` | `dlerror()` | Returns human-readable error string if last operation failed. |

### 2.4 Process & High-Resolution Clocks

| Unified Method | POSIX / Linux Backend | Windows Backend | macOS Backend | Output / Semantics |
| :--- | :--- | :--- | :--- | :--- |
| `platform.getpid()` | `getpid()` | `GetCurrentProcessId()` | `getpid()` | Returns current OS process ID integer. |
| `platform.hrtime()` | `clock_gettime(CLOCK_MONOTONIC)` | `QueryPerformanceCounter / Frequency` | `clock_gettime(CLOCK_MONOTONIC [6])` | Returns **monotonic nanoseconds** as a `BigInt`. Zero drift across sleep cycles. |
| `platform.sleep(ms)` | `usleep(ms * 1000)` | `Sleep(ms)` | `usleep(ms * 1000)` | Synchronous sub-millisecond thread sleep. |
| `platform.exit(code)` | `exit(code)` | `ExitProcess(code)` | `exit(code)` | Terminates current process with status code. |

---

## 3. Unified Constants Reference

```javascript
import {
  O_RDONLY, O_WRONLY, O_RDWR, O_CREAT, O_TRUNC, O_APPEND,
  PROT_READ, PROT_WRITE, PROT_EXEC,
  MAP_SHARED, MAP_PRIVATE, MAP_ANONYMOUS, MAP_JIT,
  SEEK_SET, SEEK_CUR, SEEK_END,
  STDIN_FILENO, STDOUT_FILENO, STDERR_FILENO
} from 'lo::platform.js';
```

| Constant Group | Identifier | Value | Description |
| :--- | :--- | :---: | :--- |
| **Open Flags** | `O_RDONLY` | `0x0000` | Open for reading only |
| | `O_WRONLY` | `0x01` | Open for writing only |
| | `O_RDWR` | `0x02` | Open for reading and writing |
| | `O_CREAT` | `0x0040` | Create file if it does not exist |
| | `O_TRUNC` | `0x0200` | Truncate size to 0 bytes upon open |
| | `O_APPEND` | `0x0400` | Append data to end of file |
| **Memory Prot** | `PROT_NONE` | `0x00` | Pages cannot be accessed |
| | `PROT_READ` | `0x01` | Pages may be read |
| | `PROT_WRITE` | `0x02` | Pages may be written |
| | `PROT_EXEC` | `0x04` | Pages may be executed as machine code |
| **Memory Flags** | `MAP_SHARED` | `0x01` | Share changes across processes |
| | `MAP_PRIVATE` | `0x02` | Copy-on-write mapping |
| | `MAP_ANONYMOUS` | `0x20` | Memory not backed by any file |
| | `MAP_JIT` | `0x0800` | Apple Silicon JIT executable memory page allocation |
| **Seek Modes** | `SEEK_SET` | `0` | Offset relative to beginning of file |
| | `SEEK_CUR` | `1` | Offset relative to current position |
| | `SEEK_END` | `2` | Offset relative to end of file |

---

## 4. Usage Examples

### 4.1 Cross-Platform File Creation and Reading

```javascript
import platform, { O_CREAT, O_WRONLY, O_TRUNC, O_RDONLY } from 'lo::platform.js';

// 1. Create and Write
const writeFd = platform.open('data.bin', O_CREAT | O_WRONLY | O_TRUNC, 0o644);
const payload = Buffer.from('AwesomeOS Unified Storage');
platform.write(writeFd, payload, payload.length);
platform.close(writeFd);

// 2. Open and Read
const readFd = platform.open('data.bin', O_RDONLY);
const readBuf = Buffer.alloc(payload.length);
platform.read(readFd, readBuf, readBuf.length);
platform.close(readFd);

console.log('Read data:', readBuf.toString());
platform.unlink('data.bin');
```

### 4.2 High-Resolution Micro-Benchmarking

```javascript
import platform from 'lo::platform.js';

const start = platform.hrtime();

// Perform compute-intensive workload
let sum = 0;
for (let i = 0; i < 1_000_000; i++) sum += i;

const elapsedNs = platform.hrtime() - start;
const elapsedMs = Number(elapsedNs) / 1e6;

console.log(`Workload finished in ${elapsedMs.toFixed(3)} ms (${elapsedNs} ns)`);
```

### 4.3 Virtual Memory Allocation (`mmap`) with Apple Silicon JIT Support

```javascript
import platform, { PROT_READ, PROT_WRITE, PROT_EXEC, MAP_ANONYMOUS } from 'lo::platform.js';

// Allocate 64 KB of page-aligned executable memory (MAP_JIT applied automatically on macOS)
const pageSize = 64 * 1024;
const codeAddress = platform.mmap(0, pageSize, PROT_READ | PROT_WRITE | PROT_EXEC, MAP_ANONYMOUS);

console.log(`Allocated executable memory at address: 0x${codeAddress.toString(16)}`);

// Free memory when done
platform.munmap(codeAddress, pageSize);
```

---

## 5. T2 SDE Packaging & Build Alignment

The unified platform layer cleanly decouples application code from OS packages. The build orchestrator resolves dependencies as follows:

* On Linux target builds: T2 SDE includes [`lo-lib-platform-linux`](file:///e:/awesome-os/lo/t2/package/lo-lib/lo-lib-platform-linux).
* On Windows target builds: T2 SDE includes [`lo-lib-platform-windows`](file:///e:/awesome-os/lo/t2/package/lo-lib/lo-lib-platform-windows).
* On macOS target builds: T2 SDE includes [`lo-lib-platform-mac`](file:///e:/awesome-os/lo/t2/package/lo-lib/lo-lib-platform-mac).
* Rollup and `ts-morph` AST rewriters treat `lo::platform.js` as an isomorphic runtime builtin.
