/*
 * v8_diagnostics.cc - Implementation of V8 Diagnostics & Engine Addon
 */

#include "v8_diagnostics.h"

#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#if defined(LO_HAS_V8)
namespace {
class FileOutputStream : public v8::OutputStream {
public:
  explicit FileOutputStream(FILE *stream) : stream_(stream) {}

  int GetChunkSize() override { return 65536; }

  void EndOfStream() override {}

  WriteResult WriteAsciiChunk(char *data, int size) override {
    const size_t len = static_cast<size_t>(size);
    size_t off = 0;
    while (off < len && !feof(stream_) && !ferror(stream_)) {
      off += fwrite(data + off, 1, len - off, stream_);
    }
    return off == len ? kContinue : kAbort;
  }

private:
  FILE *stream_;
};
} // namespace
#endif

extern "C" {

V8_DIAGNOSTICS_EXPORT int
v8_get_heap_statistics(v8_heap_statistics_t *out_stats) {
  if (!out_stats)
    return -1;
  std::memset(out_stats, 0, sizeof(v8_heap_statistics_t));
#if defined(LO_HAS_V8)
  v8::Isolate *isolate = v8::Isolate::GetCurrent();
  if (!isolate)
    return -2;

  v8::HeapStatistics s;
  isolate->GetHeapStatistics(&s);

  out_stats->total_heap_size = s.total_heap_size();
  out_stats->total_heap_size_executable = s.total_heap_size_executable();
  out_stats->total_physical_size = s.total_physical_size();
  out_stats->total_available_size = s.total_available_size();
  out_stats->used_heap_size = s.used_heap_size();
  out_stats->heap_size_limit = s.heap_size_limit();
  out_stats->malloced_memory = s.malloced_memory();
  out_stats->peak_malloced_memory = s.peak_malloced_memory();
  out_stats->does_zap_garbage = s.does_zap_garbage();
  out_stats->number_of_native_contexts = s.number_of_native_contexts();
  out_stats->number_of_detached_contexts = s.number_of_detached_contexts();
  out_stats->total_global_handles_size = s.total_global_handles_size();
  out_stats->used_global_handles_size = s.used_global_handles_size();
  out_stats->external_memory = s.external_memory();
  return 0;
#else
  return -3;
#endif
}

V8_DIAGNOSTICS_EXPORT int
v8_get_heap_space_statistics(v8_heap_space_statistics_t *out_spaces,
                             int max_spaces) {
  if (!out_spaces || max_spaces <= 0)
    return 0;
#if defined(LO_HAS_V8)
  v8::Isolate *isolate = v8::Isolate::GetCurrent();
  if (!isolate)
    return 0;

  size_t count = isolate->NumberOfHeapSpaces();
  if (static_cast<int>(count) > max_spaces)
    count = static_cast<size_t>(max_spaces);

  for (size_t i = 0; i < count; ++i) {
    v8::HeapSpaceStatistics s;
    isolate->GetHeapSpaceStatistics(&s, i);
    std::strncpy(out_spaces[i].space_name, s.space_name(),
                 sizeof(out_spaces[i].space_name) - 1);
    out_spaces[i].space_size = s.space_size();
    out_spaces[i].space_used_size = s.space_used_size();
    out_spaces[i].space_available_size = s.space_available_size();
    out_spaces[i].physical_space_size = s.physical_space_size();
  }
  return static_cast<int>(count);
#else
  return 0;
#endif
}

V8_DIAGNOSTICS_EXPORT int v8_write_heap_snapshot(const char *file_path) {
  if (!file_path)
    return EINVAL;
#if defined(LO_HAS_V8)
  v8::Isolate *isolate = v8::Isolate::GetCurrent();
  if (!isolate)
    return EFAULT;

  FILE *fp = std::fopen(file_path, "wb");
  if (!fp)
    return errno ? errno : EIO;

  const v8::HeapSnapshot *snap = isolate->GetHeapProfiler()->TakeHeapSnapshot();
  if (!snap) {
    std::fclose(fp);
    return EFAULT;
  }

  FileOutputStream stream(fp);
  snap->Serialize(&stream, v8::HeapSnapshot::kJSON);
  const_cast<v8::HeapSnapshot *>(snap)->Delete();
  std::fclose(fp);
  return 0;
#else
  return ENOTSUP;
#endif
}

V8_DIAGNOSTICS_EXPORT void v8_set_flags_from_string(const char *flags) {
  if (!flags)
    return;
#if defined(LO_HAS_V8)
  v8::V8::SetFlagsFromString(flags, static_cast<int>(std::strlen(flags)));
#endif
}

V8_DIAGNOSTICS_EXPORT uint32_t v8_cached_data_version_tag(void) {
#if defined(LO_HAS_V8)
  return v8::ScriptCompiler::CachedDataVersionTag();
#else
  return 0x56383031; /* "V801" */
#endif
}

V8_DIAGNOSTICS_EXPORT void v8_request_garbage_collection(void) {
#if defined(LO_HAS_V8)
  v8::Isolate *isolate = v8::Isolate::GetCurrent();
  if (isolate) {
    isolate->RequestGarbageCollectionForTesting(
        v8::Isolate::kFullGarbageCollection);
  }
#endif
}

V8_DIAGNOSTICS_EXPORT void
v8_free_serialized_data(v8_serialized_data_t *ser) {
  if (ser && ser->data) {
    std::free(ser->data);
    ser->data = nullptr;
    ser->size = 0;
  }
}

} // extern "C"
