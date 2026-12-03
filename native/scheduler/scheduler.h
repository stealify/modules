/*
 * scheduler.h - Unified Multi-Protocol Core Scheduler for lo & AwesomeOS
 *
 * Implements:
 * 1. Unified Protocol Demultiplexer in C++ over io_uring / IOCP:
 *    Inspects wire magic bytes to demux HTTP/HTTPS, Git Wire, and MySQL Wire in-place.
 * 2. Serverless Git Smart-HTTP & SSH Wire Parser with V8 Snapshot Authorization:
 *    Zero-fork Git push/clone/fetch streaming directly to NVMe CAS.
 * 3. MySQL Wire Protocol Interceptor:
 *    Transparent SQL query rewriting, tenant routing, and edge caching.
 * 4. 1 Event Loop + 1 V8 Isolate per CPU core with hardware affinity pinning.
 * 5. Ephemeral V8 Lean Pool & Second Updated Hot Snapshot Engine.
 */

#ifndef LO_SCHEDULER_H
#define LO_SCHEDULER_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

#if defined(_WIN32) || defined(__CYGWIN__)
  #define SCHEDULER_EXPORT __declspec(dllexport)
#else
  #define SCHEDULER_EXPORT __attribute__((visibility("default")))
#endif

/* Forward Declarations */
typedef struct http_request http_request_t;
typedef struct git_request git_request_t;
typedef struct mysql_request mysql_request_t;
typedef struct scheduler_context scheduler_context_t;

/* --- Protocol Types --- */
typedef enum protocol_type {
  PROTO_UNKNOWN = 0,
  PROTO_HTTP = 1,
  PROTO_HTTPS_TLS = 2,
  PROTO_GIT_SMART_HTTP = 3,
  PROTO_GIT_PACKET_WIRE = 4,
  PROTO_MYSQL_WIRE = 5
} protocol_type_t;

/* --- Snapshot Architecture --- */
typedef struct scheduler_snapshot {
  const uint8_t* data;          /* Raw serialized snapshot binary blob */
  size_t size;                  /* Blob length in bytes */
  uint64_t hash;                /* Cryptographic content hash (SHA256 / FNV-1a) */
  uint64_t timestamp_us;        /* Snapshot generation timestamp */
  uint32_t generation;          /* 0 = cold baseline, 1 = warm, 2+ = hot updated */
  bool is_hot;                  /* True if captured from live context before teardown */
  char name[64];                /* Identifier tag (e.g. "auth_handler", "git_gate") */
} scheduler_snapshot_t;

/* ============================================================================
 * HTTP & HTTPS Types
 * ============================================================================ */

typedef int (*http_response_send_fn)(
  http_request_t* req,
  int status_code,
  const char* status_text,
  const char* content_type,
  const char* body,
  size_t body_len
);

typedef struct http_header {
  const char* name;
  size_t name_len;
  const char* value;
  size_t value_len;
} http_header_t;

struct http_request {
  const char* method;           /* "GET", "POST", "PUT" */
  size_t method_len;
  const char* path;             /* Request URI path */
  size_t path_len;
  int minor_version;            /* HTTP/1.0 or HTTP/1.1 */
  const http_header_t* headers; /* Array of parsed headers */
  size_t num_headers;
  const char* body;             /* Request body pointer (zero-copy buffer) */
  size_t body_len;
  uint32_t core_id;             /* Physical core executing this request */
  intptr_t client_fd;           /* Underlying socket handle */
  bool is_ssl;                  /* True if terminated over TLS/HTTPS */
  void* internal_state;         /* Internal connection handle */
};

typedef void (*http_request_handler_fn)(
  http_request_t* req,
  http_response_send_fn send_fn,
  void* user_data
);

/* ============================================================================
 * Serverless Git Wire Protocol Types (MASTER.md)
 * ============================================================================ */

typedef enum git_service_type {
  GIT_SERVICE_UNKNOWN = 0,
  GIT_SERVICE_UPLOAD_PACK = 1,  /* git fetch / clone */
  GIT_SERVICE_RECEIVE_PACK = 2  /* git push */
} git_service_type_t;

struct git_request {
  const char* repo_path;        /* e.g. "awesome-os.git" or "org/repo" */
  size_t repo_path_len;
  git_service_type_t service;   /* upload-pack or receive-pack */
  const char* command;          /* "push", "fetch", "advertisement" */
  const char* ref_name;         /* e.g. "refs/heads/main" */
  size_t ref_name_len;
  const char* old_oid;          /* 40-hex SHA or null */
  const char* new_oid;          /* 40-hex SHA or null */
  const uint8_t* packfile_data; /* Direct zero-copy packfile stream */
  size_t packfile_len;
  uint32_t core_id;             /* Physical CPU core processing this */
  intptr_t client_fd;
  bool authorized;              /* Validated via V8 snapshot */
  void* internal_state;
};

typedef int (*git_request_handler_fn)(
  git_request_t* req,
  void* user_data
);

/* ============================================================================
 * MySQL Wire Protocol Interceptor Types (MASTER.md)
 * ============================================================================ */

typedef enum mysql_command {
  MYSQL_COM_SLEEP = 0x00,
  MYSQL_COM_QUIT = 0x01,
  MYSQL_COM_INIT_DB = 0x02,
  MYSQL_COM_QUERY = 0x03,
  MYSQL_COM_PING = 0x0e
} mysql_command_t;

struct mysql_request {
  mysql_command_t command;      /* COM_QUERY, COM_PING, etc. */
  const char* query;            /* Raw SQL statement (zero-copy pointer) */
  size_t query_len;
  const char* user;             /* Authenticated MySQL username */
  const char* database;         /* Selected database name */
  uint32_t connection_id;       /* Monotonic connection id */
  uint32_t core_id;             /* Physical CPU core processing this */
  intptr_t client_fd;
  void* internal_state;
};

typedef int (*mysql_request_handler_fn)(
  mysql_request_t* req,
  void* user_data
);

/* ============================================================================
 * Scheduler Configuration & Telemetry
 * ============================================================================ */

typedef struct scheduler_config {
  uint32_t num_cores;           /* Number of worker cores (0 = autodetect) */
  const char* bind_address;     /* Network bind address (e.g. "0.0.0.0") */
  uint16_t port;                /* Unified demux port (0 = disabled) */
  uint16_t http_port;           /* HTTP listening port (e.g. 80 / 8080) */
  uint16_t https_port;          /* HTTPS listening port (e.g. 443 / 8443) */
  uint16_t mysql_port;          /* MySQL wire listening port (e.g. 3306) */
  uint16_t git_port;            /* Git daemon listening port (e.g. 9418) */
  bool enable_auto_demux;       /* Auto-detect protocol on shared port via magic bytes */
  const char* ssl_cert_path;    /* Optional TLS certificate PEM file */
  const char* ssl_key_path;     /* Optional TLS private key PEM file */
  uint32_t backlog;             /* Listen backlog */
  uint32_t ring_size;           /* Event queue depth per core */
  bool pin_threads;             /* Pin each worker thread to dedicated CPU core */
  const char* worker_script;    /* Optional JS worker script path */
  http_request_handler_fn http_handler;   /* Synchronous in-core HTTP handler */
  void* http_user_data;
  git_request_handler_fn git_handler;     /* Synchronous in-core Git handler */
  void* git_user_data;
  mysql_request_handler_fn mysql_handler; /* Synchronous in-core MySQL handler */
  void* mysql_user_data;
  const scheduler_snapshot_t* default_snapshot; /* Baseline snapshot for all cores */
} scheduler_config_t;

typedef struct core_telemetry {
  uint32_t core_id;             /* Physical / logical core index */
  uint64_t tasks_processed;     /* Total tasks or requests processed */
  uint64_t active_tasks;        /* Currently active tasks */
  uint64_t http_requests;       /* Total HTTP/HTTPS requests served */
  uint64_t git_operations;      /* Total Git operations served */
  uint64_t mysql_queries;       /* Total MySQL queries intercepted */
  uint64_t snapshots_created;   /* Total snapshots generated on this core */
  uint64_t hot_snapshots_saved; /* Second updated hot snapshots captured before teardown */
  uint64_t snapshots_restored;  /* Fast context inflations from snapshot (< 2ms) */
  uint64_t bytes_read;          /* Network/storage bytes received */
  uint64_t bytes_written;       /* Network/storage bytes written */
  uint64_t cpu_time_us;         /* User CPU runtime in microseconds */
  uint32_t queue_depth;         /* Current event loop backlog depth */
} core_telemetry_t;

typedef struct scheduler_telemetry {
  uint32_t num_workers;         /* Total active worker threads */
  uint64_t total_tasks;         /* Cluster-wide tasks completed */
  uint64_t total_http_requests; /* Cluster-wide HTTP requests served */
  uint64_t total_git_operations;/* Cluster-wide Git pushes/fetches served */
  uint64_t total_mysql_queries; /* Cluster-wide MySQL queries served */
  uint64_t total_hot_snapshots; /* Total hot snapshots captured before context teardown */
  uint64_t uptime_ms;           /* Milliseconds since scheduler started */
  core_telemetry_t* cores;      /* Array of per-core telemetry */
} scheduler_telemetry_t;

/* --- Lifecycle & Control API --- */

SCHEDULER_EXPORT scheduler_context_t* scheduler_create(const scheduler_config_t* config);
SCHEDULER_EXPORT int scheduler_start(scheduler_context_t* ctx);
SCHEDULER_EXPORT int scheduler_stop(scheduler_context_t* ctx);
SCHEDULER_EXPORT void scheduler_destroy(scheduler_context_t* ctx);
SCHEDULER_EXPORT uint32_t scheduler_cpu_count(void);
SCHEDULER_EXPORT int scheduler_get_telemetry(scheduler_context_t* ctx, scheduler_telemetry_t* out_telem);
SCHEDULER_EXPORT int scheduler_dispatch(scheduler_context_t* ctx, uint32_t target_core, void (*task_fn)(void* arg), void* arg);

/* --- Protocol Handler Setters --- */
SCHEDULER_EXPORT int scheduler_set_http_handler(scheduler_context_t* ctx, http_request_handler_fn handler, void* user_data);
SCHEDULER_EXPORT int scheduler_set_git_handler(scheduler_context_t* ctx, git_request_handler_fn handler, void* user_data);
SCHEDULER_EXPORT int scheduler_set_mysql_handler(scheduler_context_t* ctx, mysql_request_handler_fn handler, void* user_data);

/* --- Protocol Response Writers --- */
SCHEDULER_EXPORT int scheduler_send_response(
  http_request_t* req,
  int status_code,
  const char* status_text,
  const char* content_type,
  const char* body,
  size_t body_len
);

SCHEDULER_EXPORT int scheduler_send_git_pkt_line(git_request_t* req, const char* line, size_t len);
SCHEDULER_EXPORT int scheduler_send_git_flush(git_request_t* req);

SCHEDULER_EXPORT int scheduler_send_mysql_ok(mysql_request_t* req, uint64_t affected_rows, uint64_t last_insert_id);
SCHEDULER_EXPORT int scheduler_send_mysql_error(mysql_request_t* req, uint16_t error_code, const char* sql_state, const char* message);
SCHEDULER_EXPORT int scheduler_send_mysql_text_result(mysql_request_t* req, const char** col_names, size_t num_cols, const char*** rows, size_t num_rows);

/* --- Snapshot & Context Teardown APIs (MASTER.md) --- */
SCHEDULER_EXPORT int scheduler_snapshot_create(
  scheduler_context_t* ctx,
  const char* name,
  const char* script_src,
  size_t script_len,
  scheduler_snapshot_t* out_snapshot
);

SCHEDULER_EXPORT int scheduler_snapshot_load(
  scheduler_context_t* ctx,
  const scheduler_snapshot_t* snapshot
);

SCHEDULER_EXPORT int scheduler_capture_hot_snapshot(
  scheduler_context_t* ctx,
  uint32_t core_id,
  const char* name,
  scheduler_snapshot_t* out_hot_snapshot
);

SCHEDULER_EXPORT int scheduler_context_teardown(
  scheduler_context_t* ctx,
  uint32_t core_id,
  bool capture_hot_snapshot,
  scheduler_snapshot_t* out_hot_snapshot
);

SCHEDULER_EXPORT void scheduler_snapshot_free(scheduler_snapshot_t* snapshot);

#ifdef __cplusplus
}
#endif

#endif /* LO_SCHEDULER_H */
