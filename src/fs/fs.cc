/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * stealify/modules/native/fs/fs.cc — Zero-Copy Filesystem Module (`stealify-fs.dll`).
 * 4-symbol `B8G_STEALIFY_ABI`: op=1 STAT, 2 READ, 3 WRITE, 4 MKDIR, 5 UNLINK, 6 READDIR.
 */

#include "b8g-stealify-abi.h"
#include <cstdint>
#include <cstdio>
#include <cstring>

#if defined(_WIN32)
  #define WIN32_LEAN_AND_MEAN
  #include <windows.h>
#endif

struct stealify_fs_arena_t {
  uint32_t magic;        /* [0] */
  uint32_t status;       /* [4] */
  uint32_t size_lo;      /* [8] */
  uint32_t size_hi;      /* [12] */
  uint32_t is_dir;       /* [16] */
  uint32_t data_len;     /* [20] */
  uint32_t reserved[2];  /* [24..31] */
  char     path[512];     /* [32..543] */
  char     path2[512];    /* [544..1055] */
  uint8_t  data[1048576]; /* [1056..1049631] 1 MiB zero-copy I/O buffer */
};

static stealify_fs_arena_t *g_a = nullptr;

static const b8g_lo_info_t g_info = {
  B8G_STEALIFY_ABI_MAGIC, B8G_STEALIFY_ABI_VER, 1u,
  static_cast<uint32_t>(sizeof(stealify_fs_arena_t)),
  "stealify-fs", "oci://stealify/modules/fs:1.0.0"
};

extern "C" {

B8G_STEALIFY_EXPORT const b8g_lo_info_t *b8g_mod_info(void) { return &g_info; }

B8G_STEALIFY_EXPORT int32_t b8g_mod_init(void *p, uint64_t n) {
  if (!p || n < sizeof(stealify_fs_arena_t)) return -1;
  g_a = static_cast<stealify_fs_arena_t *>(p);
  g_a->magic = B8G_STEALIFY_ABI_MAGIC;
  g_a->status = 0;
  return 0;
}

B8G_STEALIFY_EXPORT int64_t b8g_mod_step(uint32_t op, uint64_t arg) {
  (void)arg;
  if (!g_a) return -1;
#if defined(_WIN32)
  if (op == 1u) { /* STAT */
    WIN32_FILE_ATTRIBUTE_DATA fad{};
    if (!GetFileAttributesExA(g_a->path, GetFileExInfoStandard, &fad)) return -1;
    g_a->size_lo = fad.nFileSizeLow;
    g_a->size_hi = fad.nFileSizeHigh;
    g_a->is_dir = (fad.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) ? 1u : 0u;
    return 0;
  }
  if (op == 2u) { /* READ */
    FILE *f = std::fopen(g_a->path, "rb");
    if (!f) return -1;
    size_t n = std::fread(g_a->data, 1, sizeof(g_a->data), f);
    std::fclose(f);
    g_a->data_len = static_cast<uint32_t>(n);
    return static_cast<int64_t>(n);
  }
  if (op == 3u) { /* WRITE */
    uint32_t len = g_a->data_len <= sizeof(g_a->data) ? g_a->data_len : static_cast<uint32_t>(sizeof(g_a->data));
    FILE *f = std::fopen(g_a->path, "wb");
    if (!f) return -1;
    size_t n = std::fwrite(g_a->data, 1, len, f);
    std::fclose(f);
    return static_cast<int64_t>(n);
  }
  if (op == 4u) { /* MKDIR */
    if (CreateDirectoryA(g_a->path, nullptr) || GetLastError() == ERROR_ALREADY_EXISTS) return 0;
    return -1;
  }
  if (op == 5u) { /* UNLINK */
    if (DeleteFileA(g_a->path) || RemoveDirectoryA(g_a->path)) return 0;
    return -1;
  }
  if (op == 6u) { /* READDIR */
    char pat[520];
    std::snprintf(pat, sizeof(pat), "%s\\*", g_a->path[0] ? g_a->path : ".");
    WIN32_FIND_DATAA fd{};
    HANDLE h = FindFirstFileA(pat, &fd);
    if (h == INVALID_HANDLE_VALUE) return -1;
    uint32_t pos = 0, count = 0;
    do {
      if (std::strcmp(fd.cFileName, ".") == 0 || std::strcmp(fd.cFileName, "..") == 0) continue;
      size_t nl = std::strlen(fd.cFileName);
      if (pos + nl + 2 >= sizeof(g_a->data)) break;
      std::memcpy(g_a->data + pos, fd.cFileName, nl);
      pos += static_cast<uint32_t>(nl);
      g_a->data[pos++] = '\n';
      count++;
    } while (FindNextFileA(h, &fd));
    FindClose(h);
    g_a->data[pos] = 0;
    g_a->data_len = pos;
    return static_cast<int64_t>(count);
  }
#endif
  return -2;
}

B8G_STEALIFY_EXPORT void b8g_mod_close(void) { g_a = nullptr; }

} /* extern "C" */
