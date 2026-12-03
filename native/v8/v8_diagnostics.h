/*
 * v8.h - V8 Engine Diagnostics, Serialization, and Heap Introspection
 *
 * Exposes V8 internal diagnostics, heap profiler, ValueSerializer, and
 * flag tuning to the lo runtime via standard C/C++ linkage.
 */

#ifndef V8_DIAGNOSTICS_ADDON_H
#define V8_DIAGNOSTICS_ADDON_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#if __has_include("b8g-abi/b8g_abi.h")
#include "b8g-abi/b8g_abi.h"
#elif __has_include("b8g_abi.h")
#include "b8g_abi.h"
#elif __has_include("binding.h")
#include "binding.h"
#endif

#if defined(__cplusplus) && defined(__has_include)
#if __has_include(<v8-isolate.h>)
#include <v8-initialization.h>
#include <v8-isolate.h>
#include <v8-profiler.h>
#include <v8-script.h>
#include <v8-statistics.h>
#define V8_HAS_V8 1
#define LO_HAS_V8 1
#elif __has_include(<v8/include/v8.h>)
#include <v8/include/v8-profiler.h>
#include <v8/include/v8.h>
#define V8_HAS_V8 1
#define LO_HAS_V8 1
#endif
#endif

#include "v8_snapshot.h"

#ifdef __cplusplus
extern "C" {
#endif

#if defined(_WIN32)
#define V8_DIAGNOSTICS_EXPORT __declspec(dllexport)
#else
#define V8_DIAGNOSTICS_EXPORT __attribute__((visibility("default")))
#endif

typedef struct v8_heap_statistics {
  size_t total_heap_size;
  size_t total_heap_size_executable;
  size_t total_physical_size;
  size_t total_available_size;
  size_t used_heap_size;
  size_t heap_size_limit;
  size_t malloced_memory;
  size_t peak_malloced_memory;
  size_t does_zap_garbage;
  size_t number_of_native_contexts;
  size_t number_of_detached_contexts;
  size_t total_global_handles_size;
  size_t used_global_handles_size;
  size_t external_memory;
} v8_heap_statistics_t;

typedef struct v8_heap_space_statistics {
  char space_name[32];
  size_t space_size;
  size_t space_used_size;
  size_t space_available_size;
  size_t physical_space_size;
} v8_heap_space_statistics_t;

typedef struct v8_serialized_data {
  uint8_t *data;
  size_t size;
} v8_serialized_data_t;

/**
 * Collects top-level V8 heap statistics for the active isolate.
 */
V8_DIAGNOSTICS_EXPORT int
v8_get_heap_statistics(v8_heap_statistics_t *out_stats);

/**
 * Collects statistics for each individual heap space (new, old, code, etc.).
 * Returns the number of spaces populated (up to max_spaces).
 */
V8_DIAGNOSTICS_EXPORT int
v8_get_heap_space_statistics(v8_heap_space_statistics_t *out_spaces,
                             int max_spaces);

/**
 * Captures a Chrome DevTools compatible heap snapshot and writes it to disk.
 * Returns 0 on success, or errno on failure.
 */
V8_DIAGNOSTICS_EXPORT int v8_write_heap_snapshot(const char *file_path);

/**
 * Sets V8 command line flags dynamically at runtime (e.g., "--trace-gc",
 * "--max-old-space-size=512").
 */
V8_DIAGNOSTICS_EXPORT void v8_set_flags_from_string(const char *flags);

/**
 * Returns the V8 version tag used to validate cached bytecode compatibility.
 */
V8_DIAGNOSTICS_EXPORT uint32_t v8_cached_data_version_tag(void);

/**
 * Triggers a manual garbage collection cycle if GC is exposed or permitted.
 */
V8_DIAGNOSTICS_EXPORT void v8_request_garbage_collection(void);

/**
 * Frees a serialized data buffer allocated by v8_serialize.
 */
V8_DIAGNOSTICS_EXPORT void
v8_free_serialized_data(v8_serialized_data_t *ser);

#ifdef __cplusplus
}
#endif

#endif /* V8_DIAGNOSTICS_ADDON_H */
