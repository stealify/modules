/*
 * snapshot.h - Universal Snapshot Engine for lo & External Runtimes
 *
 * Provides standalone snapshot creation, serialization, hot checkpointing,
 * and microsecond inflation for V8 and JavaScript runtimes.
 *
 * Can be linked statically, compiled as a shared library (lo-snapshot),
 * or directly embedded into PID 1 hosts and bare-metal runtimes.
 */

#ifndef V8_SNAPSHOT_H
#define V8_SNAPSHOT_H

#include <stddef.h>
#include <stdint.h>

#if __has_include("b8g-abi/b8g_abi.h")
#include "b8g-abi/b8g_abi.h"
#elif __has_include("b8g_abi.h")
#include "b8g_abi.h"
#elif __has_include("binding.h")
#include "binding.h"
#endif

#ifndef DLL_PUBLIC
#if defined(_WIN32) || defined(__CYGWIN__)
#define DLL_PUBLIC __declspec(dllexport)
#else
#define DLL_PUBLIC __attribute__((visibility("default")))
#endif
#endif
#define SNAPSHOT_EXPORT DLL_PUBLIC

#ifdef __cplusplus
extern "C" {
#endif

/* Magic bytes for LOSNAP format: "LOSNAP\x01\x00" */
#define V8_SNAPSHOT_MAGIC_BYTES "\x4c\x4f\x53\x4e\x41\x50\x01\x00"
#define V8_SNAPSHOT_MAGIC_LEN 8

typedef enum v8_snapshot_format {
  V8_SNAPSHOT_FORMAT_RAW_V8 = 0, /* Raw V8 StartupData blob */
  V8_SNAPSHOT_FORMAT_LOSNAP =
      1, /* AwesomeOS framed snapshot with header & checksum */
  V8_SNAPSHOT_FORMAT_BYTECODE = 2 /* Precompiled script bytecode bundle */
} v8_snapshot_format_t;

typedef struct v8_snapshot_blob {
  char *data;    /* Pointer to snapshot payload */
  size_t size;   /* Size in bytes */
  uint64_t hash; /* 64-bit FNV-1a checksum of data */
  uint64_t
      parent_hash; /* 64-bit FNV-1a checksum of parent snapshot (0 = root) */
  uint64_t timestamp_us; /* Timestamp of creation in microseconds */
  uint32_t generation;   /* 0 = root baseline, 1+ = branched/child, 2 = hot
                            checkpoint */
  int is_hot;            /* 1 if hot state checkpoint, 0 if baseline */
  int is_owned;          /* 1 if memory must be freed via v8_snapshot_free */
  char name[64];         /* Descriptive snapshot identifier */
  char parent_name[64];  /* Parent snapshot identifier */
} v8_snapshot_blob_t;

typedef struct v8_snapshot_options {
  const char *name;              /* Snapshot identifier name */
  const char *entry_script_name; /* Script filename (default: "main.js") */
  const char *global_obj_name; /* Global runtime object name (default: "lo") */
  int include_builtins;        /* 1 to initialize lo builtins into snapshot */
  int optimize_for_startup; /* 1 to precompile functions with keep handling */
  v8_snapshot_format_t format;         /* Target serialization format */
  const intptr_t *external_references; /* Null-terminated table of C++ function
                                          pointers for native bindings */
  const v8_snapshot_blob_t
      *parent_snapshot; /* Parent snapshot to branch from (stacking) */
} v8_snapshot_options_t;

/* --- Lifecycle & Creation API --- */

/**
 * Creates a cold baseline snapshot from JavaScript source code.
 */
SNAPSHOT_EXPORT int v8_snapshot_create(const char *script_src,
                                       size_t script_len,
                                       const v8_snapshot_options_t *options,
                                       v8_snapshot_blob_t *out_blob);

/**
 * Branches a new snapshot from an existing parent snapshot with delta
 * JavaScript. Stacks child heap state on top of the parent.
 */
SNAPSHOT_EXPORT int v8_snapshot_branch(const v8_snapshot_blob_t *parent,
                                       const char *delta_src, size_t delta_len,
                                       const v8_snapshot_options_t *options,
                                       v8_snapshot_blob_t *out_blob);

/**
 * Reads a script file from disk and creates a snapshot.
 */
SNAPSHOT_EXPORT int
v8_snapshot_create_from_file(const char *script_path,
                             const v8_snapshot_options_t *options,
                             v8_snapshot_blob_t *out_blob);

/**
 * Captures an updated hot snapshot checkpoint from an active context/isolate
 * before it is torn down.
 */
SNAPSHOT_EXPORT int v8_snapshot_capture_hot(const char *name,
                                            const void *context_or_isolate,
                                            v8_snapshot_blob_t *out_blob);

/* --- Serialization & File I/O --- */

/**
 * Serializes a snapshot blob to disk.
 */
SNAPSHOT_EXPORT int v8_snapshot_save_file(const v8_snapshot_blob_t *blob,
                                          const char *file_path);

/**
 * Loads a snapshot blob from disk. Validates magic header and checksum.
 */
SNAPSHOT_EXPORT int v8_snapshot_load_file(const char *file_path,
                                          v8_snapshot_blob_t *out_blob);

/**
 * Frees any memory allocated for a snapshot blob.
 */
SNAPSHOT_EXPORT void v8_snapshot_free(v8_snapshot_blob_t *blob);

/**
 * Validates whether a memory buffer is a valid snapshot blob.
 */
SNAPSHOT_EXPORT int v8_snapshot_is_valid(const v8_snapshot_blob_t *blob);

/**
 * Computes 64-bit FNV-1a hash over a buffer.
 */
SNAPSHOT_EXPORT uint64_t v8_snapshot_hash(const void *data, size_t len);

/**
 * Accesses or registers into the engine-wide V8 external references table.
 */
SNAPSHOT_EXPORT const intptr_t *v8_get_external_references(void);
SNAPSHOT_EXPORT void v8_register_external_reference(intptr_t ref);

#ifdef __cplusplus
}
#endif

#endif /* V8_SNAPSHOT_H */
