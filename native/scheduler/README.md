# ⚡ Multi-Core Unified Scheduler (`lo/lib/scheduler`)

> **Unified Network, I/O Multiplexing & Threading Engine**  
> **Target Subsystems:** [packages/@awesome-os/b8g/b8g-abi/b8g_abi.h](file:///e:/awesome-os/packages/@awesome-os/b8g/b8g-abi/b8g_abi.h) | [MASTER_PLAN.md](file:///e:/awesome-os/MASTER_PLAN.md)  
> **Core Architecture:** 1 Event Loop + 1 V8 Isolate per CPU core, pinned to physical hardware.

---

## 🧭 1. Architectural Philosophy

Traditional cloud architectures separate networking, I/O polling, and worker execution across disjoint layers: an external reverse proxy (NGINX/Envoy) forwards to a cluster orchestrator, which forwards to a multi-threaded daemon, which dispatches into runtime worker pools. Each step introduces context switching, socket buffering, and cache invalidation.

`lo/lib/scheduler` combines the three lowest system primitives into a **single, unified C++ codebase**:

1. **Networking (`net`):** Non-blocking socket listener and direct TCP/UDP accept pipeline.
2. **I/O Multiplexing (`io`):** Kernel-bypass asynchronous I/O (`io_uring`/`epoll` on Linux, `IOCP` on Windows).
3. **Threading & Affinity (`threading`):** Enumerates online hardware cores and binds each worker thread to a dedicated physical CPU core (`SetThreadAffinityMask` on Windows, `pthread_setaffinity_np` on Linux).

---

## 🔄 2. Dual-Role Design: Standalone Runtime Entrypoint vs. Native Addon

The scheduler is intentionally engineered with a **dual-personality interface**:

```mermaid
flowchart TD
    SchedulerCore["lo/lib/scheduler (Unified C++ Engine: Net + I/O + Threading)"]

    subgraph Mode1["Role 1: Standalone Bare-Metal PID 1 Entrypoint (main.cc)"]
        PID1["PID 1 Bare-Metal Init Process"]
        Signals["Signal Traps (SIGCHLD Zombie Reaping, SIGTERM ACPI)"]
        Supervise["Always-Alive Master Supervisor Loop"]
    end

    subgraph Mode2["Role 2: Dynamically Loadable Native Addon (LO-ABI)"]
        SingleThread["Single-Threaded Host Runtime (lo / Node.js)"]
        JSConfig["Configured via JavaScript (import { Scheduler })"]
        Telem["Real-Time Synchronous Telemetry Tracking"]
    end

    SchedulerCore --> Mode1
    SchedulerCore --> Mode2
    PID1 --> Signals
    Signals --> Supervise
    SingleThread --> JSConfig
    JSConfig --> Telem
```

### Role 1: Standalone `PID 1` Entrypoint (`main.cc`)

In bare-metal cloud OS appliances (e.g. built via [lo/t2-migration.md](file:///e:/awesome-os/lo/t2-migration.md)), the AwesomeOS binary runs directly as `PID 1` (init).

- **Process Immortality:** `PID 1` can never terminate; if it exits, the kernel panics. `main.cc` provides an always-alive supervisory loop.
- **Kernel Signal Trapping:** Reaps orphaned child processes via `SIGCHLD` and handles ACPI power-down events.
- **Hardware Direct Control:** Instantiates one isolate and hardware queue per core immediately upon kernel boot.

### Role 2: Dynamically Loadable Native Addon (LO-ABI)

When running on existing hosts or single-threaded runtimes (like standard `lo` or Node.js):

- The entire multi-core scheduler compiles into a dynamic shared module (`scheduler.so` / `scheduler.dll`).
- A single-threaded runtime loads the module via the universal LO-ABI:

  ```javascript
  import { Scheduler } from 'lo/lib/scheduler.js';

  const s = new Scheduler({ port: 3000, pinThreads: true });
  s.start();

  // Query real-time per-core telemetry
  console.log(s.getStats());
  ```

- The outer runtime controls configuration, dynamic scaling, and telemetry tracking, while the inner scheduler runs the high-throughput multi-core event loops independently.

---

## 📊 3. 1 Isolate Per Core Execution Model

```text
CPU Core 0  ──► [ Pinned Thread 0 ] ──► [ Event Loop (epoll/IOCP) ] ──► [ V8 Isolate 0 (Lean Pool) ]
CPU Core 1  ──► [ Pinned Thread 1 ] ──► [ Event Loop (epoll/IOCP) ] ──► [ V8 Isolate 1 (Lean Pool) ]
CPU Core 2  ──► [ Pinned Thread 2 ] ──► [ Event Loop (epoll/IOCP) ] ──► [ V8 Isolate 2 (Lean Pool) ]
CPU Core N  ──► [ Pinned Thread N ] ──► [ Event Loop (epoll/IOCP) ] ──► [ V8 Isolate N (Lean Pool) ]
```

- **Zero Core-Hopping Overhead:** Threads never migrate across cores, preserving L1/L2 CPU cache lines.
- **Shared-Nothing Ingress:** Connections accepted on the listener are handed directly to the local core’s event loop without global locks.
- **Work-Stealing Fallback:** If a core's queue depth exceeds thresholds, peer cores steal tasks from the tail of the ring buffer.

---

## 📈 4. Real-Time Telemetry Interface

The scheduler exposes real-time telemetry per core via `scheduler_get_telemetry`:

- `core_id`: Core index.
- `tasks_processed`: Total tasks/requests handled.
- `active_tasks`: Current inflight execution count.
- `cpu_time_us`: Precise userland CPU time in microseconds.
- `queue_depth`: Backlog depth of the work-stealing queue.

This telemetry feeds directly into the **AwesomeOS Empirical Ledger**, enabling autonomous AI agents to evaluate code performance and dynamically adjust core allocations.

---

## 🌐 5. Zero-Context-Switch Native HTTP & HTTPS Host

Traditional cloud stacks incur massive performance penalties due to multi-layer context switching:

```text
[External Proxy / Nginx / Envoy]
       │  (TCP Socket hop + Context Switch)
       ▼
[Container / VM Network Namespace]
       │  (Kernel Bridge + Context Switch)
       ▼
[Node.js / Go / Rust HTTP Server]
       │  (Thread Dispatch / IPC Context Switch)
       ▼
[Worker Thread / Process]
```

Every hop flushes CPU L1/L2 caches, triggers kernel scheduler interruptions, and copies memory buffers.

### The AwesomeOS In-Core Solution

By integrating the HTTP/HTTPS host **directly inside the scheduler core loop**, all operations occur in a single execution context on the same physical CPU core:

```mermaid
sequenceDiagram
    autonumber
    participant Client as Client TCP Stream
    participant Core as Pinned CPU Core (Thread X)
    participant Parser as In-Place HTTP Parser
    participant Isolate as Core V8 Isolate (Lean Pool)

    Client->>Core: Inbound TCP SYN (SO_REUSEPORT)
    Note over Core: Direct accept() on pinned core
    Client->>Core: HTTP Request Packet
    Core->>Parser: In-place buffer parse (method, path, headers)
    Parser->>Isolate: Direct function invocation (Zero Context Switch!)
    Isolate->>Isolate: Execute synchronous business logic / route
    Isolate->>Core: Zero-copy response buffer
    Core->>Client: Send HTTP Response (Single syscall on same core)
```

1. **Direct Per-Core Listeners (`SO_REUSEPORT` / IOCP):**
   - Each CPU core owns its own listening socket handle on the target HTTP port (e.g. `8080`) and HTTPS port (`8443`).
   - The OS kernel network stack routes incoming TCP connections directly to the accepting core without inter-thread wakeups.
2. **In-Place Zero-Copy Parsing:**
   - Raw packet bytes read into the thread-local buffer are parsed directly using fast, zero-copy pointer offsets (method, URI path, headers, body).
3. **Immediate Isolate Execution:**
   - The parsed `http_request_t` is passed directly to the local core’s V8 Isolate context. No queue serialization, no thread handover, no IPC pipe.
4. **Immediate Response Streaming:**
   - The HTTP response header and payload are written directly back to the socket using the current thread’s socket descriptor.
   - Total latency: **sub-microsecond request-to-response turnarounds** at line rate.

---

## 🔥 6. Ephemeral Lean Pool & Hot Snapshot Lifecycle ([MASTER.md](file:///e:/awesome-os/MASTER.md))

In traditional platforms (AWS Lambda, Cloudflare Workers, Node.js clusters), long-lived workers suffer from **heap fragmentation, non-deterministic GC scavenge pauses, and memory leaks**. If workers are restarted frequently, they suffer cold-start penalties ($50\text{ ms} - 2\text{ s}$).

AwesomeOS implements the **Second-Generation Hot Snapshot Lifecycle**:

```mermaid
flowchart LR
    ColdSnap["1. Cold Baseline Snapshot (Runtime Builtins & Libs)"]
    Inflate["2. Ephemeral Context Inflation (< 2ms)"]
    Exec["3. Execute Request / Task (JIT feedback & cache warming)"]
    HotSnap["4. Capture 2nd Generation HOT Snapshot (Warmed State)"]
    Teardown["5. Throw Away Context in O(1) Memory Reset"]
    NextReq["6. Next Request Inflates from HOT Snapshot (< 500µs)"]

    ColdSnap --> Inflate
    Inflate --> Exec
    Exec --> HotSnap
    HotSnap --> Teardown
    HotSnap -.-> NextReq
```

### The 5-Stage Hot Snapshot Lifecycle

1. **Cold Baseline Snapshot (`generation = 0`):**
   - Contains pre-parsed standard libraries, runtime builtins, and tenant routing definitions.
   - Sits dormant at **0 bytes of RAM** when idle.
2. **Microsecond Inflation:**
   - On incoming HTTP request, the pinned core instantiates an ephemeral V8 context from the snapshot in **$< 2\text{ ms}$** without reparsing JavaScript.
3. **In-Flight JIT & State Optimization:**
   - As the request executes, V8 generates optimized TurboFan machine code, pre-populates IC (inline caches), and creates tenant connection states.
4. **Capturing the 2nd Updated HOT Snapshot:**
   - **Crucial Invariant:** *Before* the ephemeral context is destroyed, `scheduler_capture_hot_snapshot` serializes the warmed heap state into a **second-generation hot snapshot** (`generation = 2`, `is_hot = true`).
   - The hot snapshot is cached in high-speed local RAM / NVMe Content-Addressable Storage (CAS).
5. **$O(1)$ Context Teardown (Zero-GC Discard):**
   - The active execution context is immediately discarded via an $O(1)$ memory reset (`context.Clear()`).
   - **Why Discard?** Bypasses all V8 Garbage Collection scavenge/mark-sweep cycles and eliminates memory fragmentation completely.
6. **Subsequent Invocations:**
   - Future incoming requests for this tenant inflate from the **2nd-generation hot snapshot in $< 500\ \mu\text{s}$**, running pre-compiled hot machine code from the very first instruction.

---

## 🔌 7. Phase 2 Protocol Engines & Edge Proxies ([MASTER.md](file:///e:/awesome-os/MASTER.md))

The scheduler directly integrates **unified protocol demultiplexing**, a **Serverless Git Smart-HTTP engine**, and a **MySQL Wire Protocol interceptor** inside the pinned per-core event loop.

```mermaid
flowchart TD
    Client["Client Request (TCP Socket)"]
    Demux["Unified Demuxer (Magic Bytes Peeker)"]
    HTTP["HTTP / HTTPS Engine (Static/REST)"]
    Git["Serverless Git Smart-HTTP (0000 pkt-line / CAS)"]
    MySQL["MySQL Wire Protocol Interceptor (Handshake V10 / COM_QUERY)"]
    V8Gate["V8 Snapshot Auth Gate (< 2ms)"]
    CASStore["NVMe CAS / Git Bare Object Store"]
    EdgeCache["Tenant Query Router & Edge Cache"]

    Client --> Demux
    Demux -->|"GET/POST /info/refs..."| Git
    Demux -->|"GET/POST /api/..."| HTTP
    Demux -->|"0x03 COM_QUERY"| MySQL
    Git --> V8Gate
    V8Gate -->|"Authorized"| CASStore
    MySQL --> EdgeCache
```

### 1. Unified Protocol Demultiplexer (Over `io_uring` and `IOCP`)

- Rather than forcing dedicated listener ports or running external proxies, `lo/lib/scheduler` inspects the initial 4-16 inbound bytes (`recv(MSG_PEEK)`):
  - `GET /`, `POST /`: Evaluated as HTTP or Git Smart-HTTP (if `/info/refs` or `*-pack` URI).
  - `0x16 0x03`: TLS ClientHello handshake (routes to TLS engine).
  - MySQL Handshake Response / Query packet structure: Handled by MySQL wire parser.
- **Zero-Context-Switch Invariant:** The connection remains pinned to the local CPU core that accepted it; no thread hops or IPC pipes are traversed.

### 2. Serverless Git Smart-HTTP Wire Parser with V8 Snapshot Gate

- Eliminates `git-receive-pack` and `git-upload-pack` subprocess forks entirely.
- In-place Git packet-line (`pkt-line`) framing parser handles 4-hex-length prefix chunks (`001f# service=git-receive-pack\n0000`).
- **V8 Snapshot Authorization Gate:** Before accepting pushes (`receive-pack`), an ephemeral V8 context inflates from a pre-warmed snapshot in $< 2\text{ ms}$ to evaluate repository policies, branch permissions, and signatures.
- **Direct CAS Streaming:** Push packfile streams are ingested directly into memory and verified against NVMe Content-Addressable Storage (CAS) with zero disk staging.

### 3. MySQL Wire Protocol Interceptor

- Implements the MySQL Client/Server Protocol:
  - **Handshake V10:** Emits protocol version `0x0A`, auth salt, and capability flags (`CLIENT_LONG_PASSWORD`, `CLIENT_PROTOCOL_41`, `CLIENT_SECURE_CONNECTION`).
  - **Command Processing:** Intercepts `COM_QUERY` (`0x03`), `COM_PING` (`0x0E`), `COM_INIT_DB` (`0x02`), and `COM_QUIT` (`0x01`).
- **Transparent Query Rewriting & Tenant Routing:**
  - SQL statements are intercepted synchronously without context switching.
  - Read queries can be served directly from local NVMe/in-memory edge cache.
  - Queries can be transparently rewritten or routed to tenant-isolated storage backends.
- **Zero-Copy Responses:** Sends binary `OK_Packet`, `ERR_Packet`, or synthetic MySQL text result sets directly back onto the socket.
