// lib/platform-windows/api.js - Native Windows (Win32 & CRT) Kernel Binding Specification
// Unifies Win32 native APIs with a dedicated 'posix' submodule for CRT POSIX compliance.

const preamble = `
#include <windows.h>
#include <io.h>
#include <psapi.h>
#include <direct.h>
#include <process.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static inline void* win_create_file(const char* path, uint32_t access, uint32_t mode) {
  HANDLE h = CreateFileA(path, access, 0, NULL, mode, FILE_ATTRIBUTE_NORMAL, NULL);
  if (h == INVALID_HANDLE_VALUE) return (void*)(uintptr_t)-1;
  return (void*)h;
}

static inline int32_t win_read_file(void* handle, void* buffer, uint32_t len) {
  HANDLE hFile = (HANDLE)handle;
  DWORD bytesRead = 0;
  if (ReadFile(hFile, buffer, len, &bytesRead, NULL)) return bytesRead;
  return -1;
}

static inline int32_t win_write_file(void* handle, const void* buffer, uint32_t len) {
  HANDLE hFile = (HANDLE)handle;
  DWORD bytesWritten = 0;
  if (WriteFile(hFile, buffer, len, &bytesWritten, NULL)) return bytesWritten;
  return -1;
}

static inline bool win_close_handle(void* handle) {
  return CloseHandle((HANDLE)handle) != 0;
}

static inline uint64_t win_get_file_size(void* handle) {
  DWORD sz = GetFileSize((HANDLE)handle, NULL);
  if (sz == INVALID_FILE_SIZE) return (uint64_t)-1;
  return (uint64_t)sz;
}

static inline uint32_t win_get_file_type(void* handle) {
  return GetFileType((HANDLE)handle);
}

static inline bool win_copy_file(const char* src, const char* dest, bool failIfExists) {
  return CopyFileA(src, dest, failIfExists ? TRUE : FALSE) != 0;
}

static inline bool win_move_file(const char* src, const char* dest) {
  return MoveFileExA(src, dest, MOVEFILE_REPLACE_EXISTING) != 0;
}

static inline bool win_set_file_time(const char* path, double atimeMs, double mtimeMs) {
  HANDLE hFile = CreateFileA(path, FILE_WRITE_ATTRIBUTES,
                             FILE_SHARE_READ | FILE_SHARE_WRITE, NULL,
                             OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, NULL);
  if (hFile == INVALID_HANDLE_VALUE) return false;
  ULARGE_INTEGER ullA, ullM;
  ullA.QuadPart = (uint64_t)(atimeMs * 10000.0) + 116444736000000000ULL;
  ullM.QuadPart = (uint64_t)(mtimeMs * 10000.0) + 116444736000000000ULL;
  FILETIME ftA, ftM;
  ftA.dwLowDateTime = ullA.LowPart;
  ftA.dwHighDateTime = ullA.HighPart;
  ftM.dwLowDateTime = ullM.LowPart;
  ftM.dwHighDateTime = ullM.HighPart;
  BOOL ok = SetFileTime(hFile, NULL, &ftA, &ftM);
  CloseHandle(hFile);
  return ok != 0;
}

static inline int32_t win_create_process(const char* cmdline) {
  STARTUPINFOA si;
  PROCESS_INFORMATION pi;
  ZeroMemory(&si, sizeof(si));
  si.cb = sizeof(si);
  ZeroMemory(&pi, sizeof(pi));
  char* szCmdline = _strdup(cmdline ? cmdline : "");
  if (!CreateProcessA(NULL, szCmdline, NULL, NULL, TRUE, 0, NULL, NULL, &si, &pi)) {
    DWORD err = GetLastError();
    free(szCmdline);
    return -(int32_t)err;
  }
  WaitForSingleObject(pi.hProcess, INFINITE);
  DWORD exitCode = 0;
  GetExitCodeProcess(pi.hProcess, &exitCode);
  CloseHandle(pi.hProcess);
  CloseHandle(pi.hThread);
  free(szCmdline);
  return exitCode;
}

static inline bool win_get_file_attributes_ex(const char* path, uint32_t* out) {
  WIN32_FILE_ATTRIBUTE_DATA data;
  if (!GetFileAttributesExA(path, GetFileExInfoStandard, &data)) return false;
  if (out) {
    out[0] = data.dwFileAttributes;
    out[1] = data.nFileSizeLow;
    out[2] = data.nFileSizeHigh;
    out[3] = data.ftLastWriteTime.dwLowDateTime;
    out[4] = data.ftLastWriteTime.dwHighDateTime;
  }
  return true;
}

static inline bool win_get_process_memory_info(void* counter, uint32_t size) {
  return GetProcessMemoryInfo(GetCurrentProcess(), (PROCESS_MEMORY_COUNTERS*)counter, size) != 0;
}

static inline bool win_create_directory(const char* path) {
  return CreateDirectoryA(path, NULL) != 0;
}

static inline void* win_load_library(const char* path) {
  return (void*)LoadLibraryA(path);
}

static inline void* win_get_proc_address(void* h, const char* name) {
  return (void*)GetProcAddress((HMODULE)h, name);
}

static inline int32_t win_free_library(void* h) {
  return FreeLibrary((HMODULE)h) ? 0 : -1;
}

static inline void* win_dlopen(const char* path, int flags) {
  return (void*)LoadLibraryA(path);
}

static inline void* win_dlsym(void* h, const char* name) {
  return (void*)GetProcAddress((HMODULE)h, name);
}

static inline int32_t win_dlclose(void* h) {
  return FreeLibrary((HMODULE)h) ? 0 : -1;
}

// === Win32 I/O Completion Port (IOCP) Kernel Queue ===

static inline void* win_iocp_create(uint32_t concurrency) {
  HANDLE h = CreateIoCompletionPort(INVALID_HANDLE_VALUE, NULL, 0, (DWORD)concurrency);
  if (!h) return (void*)(uintptr_t)0;
  return (void*)h;
}

static inline bool win_iocp_associate(void* iocp_handle, void* file_handle, uint64_t completion_key) {
  HANDLE h = CreateIoCompletionPort((HANDLE)file_handle, (HANDLE)iocp_handle, (ULONG_PTR)completion_key, 0);
  return h != NULL;
}

static inline bool win_iocp_post(void* iocp_handle, uint32_t bytes, uint64_t completion_key, void* overlapped) {
  return PostQueuedCompletionStatus((HANDLE)iocp_handle, (DWORD)bytes, (ULONG_PTR)completion_key, (LPOVERLAPPED)overlapped) != 0;
}

static inline int32_t win_iocp_get(void* iocp_handle, uint32_t timeout_ms, uint64_t* out_tuple) {
  DWORD bytes = 0;
  ULONG_PTR key = 0;
  LPOVERLAPPED ov = NULL;
  BOOL ok = GetQueuedCompletionStatus((HANDLE)iocp_handle, &bytes, &key, &ov, (DWORD)timeout_ms);
  if (out_tuple) {
    out_tuple[0] = (uint64_t)bytes;
    out_tuple[1] = (uint64_t)key;
    out_tuple[2] = (uint64_t)(uintptr_t)ov;
  }
  if (ok) return 1;
  DWORD err = GetLastError();
  if (err == WAIT_TIMEOUT) return 0;
  return -(int32_t)err;
}

static inline int32_t win_iocp_get_ex(void* iocp_handle, void* entries, uint32_t max_entries, uint32_t* out_count, uint32_t timeout_ms, bool alertable) {
  ULONG removed = 0;
  BOOL ok = GetQueuedCompletionStatusEx(
    (HANDLE)iocp_handle,
    (LPOVERLAPPED_ENTRY)entries,
    (ULONG)max_entries,
    &removed,
    (DWORD)timeout_ms,
    alertable ? TRUE : FALSE
  );
  if (out_count) *out_count = (uint32_t)removed;
  if (ok) return (int32_t)removed;
  DWORD err = GetLastError();
  if (err == WAIT_TIMEOUT) return 0;
  return -(int32_t)err;
}

// === Win32 Memory-Mapped File (Zero-Copy Snapshot Sharing) ===

static inline void* win_mmap_file(const char* path, uint64_t* out_size, void** out_handles) {
  HANDLE hFile = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
  if (hFile == INVALID_HANDLE_VALUE) return NULL;
  LARGE_INTEGER sz;
  if (!GetFileSizeEx(hFile, &sz)) {
    CloseHandle(hFile);
    return NULL;
  }
  HANDLE hMap = CreateFileMappingA(hFile, NULL, PAGE_READONLY, 0, 0, NULL);
  if (!hMap) {
    CloseHandle(hFile);
    return NULL;
  }
  void* addr = MapViewOfFile(hMap, FILE_MAP_READ, 0, 0, 0);
  if (!addr) {
    CloseHandle(hMap);
    CloseHandle(hFile);
    return NULL;
  }
  if (out_size) *out_size = (uint64_t)sz.QuadPart;
  if (out_handles) {
    out_handles[0] = (void*)hFile;
    out_handles[1] = (void*)hMap;
  }
  return addr;
}

static inline bool win_munmap_file(void* addr, void* hMap, void* hFile) {
  BOOL ok = TRUE;
  if (addr) ok = UnmapViewOfFile(addr) && ok;
  if (hMap) ok = CloseHandle((HANDLE)hMap) && ok;
  if (hFile) ok = CloseHandle((HANDLE)hFile) && ok;
  return ok != 0;
}

// === Win32 Native Thread Spawning ===

static inline void* win_create_thread(void* start_routine, void* param, uint32_t stack_size, uint32_t flags, uint32_t* out_thread_id) {
  DWORD tid = 0;
  HANDLE h = CreateThread(NULL, (SIZE_T)stack_size, (LPTHREAD_START_ROUTINE)start_routine, param, (DWORD)flags, &tid);
  if (out_thread_id) *out_thread_id = (uint32_t)tid;
  return (void*)h;
}

static inline uint32_t win_wait_for_single_object(void* handle, uint32_t ms) {
  return (uint32_t)WaitForSingleObject((HANDLE)handle, (DWORD)ms);
}

static inline int32_t win_get_executable_path(char* buf, uint32_t len) {
  return (int32_t)GetModuleFileNameA(NULL, buf, (DWORD)len);
}

// === Win32 Frameless Transparent Topmost Window Overlay ===

static const wchar_t* WIDGET_CLASS_NAME = L"B8G_TransparentWidgetWindow";

struct TransparentWidgetData {
  wchar_t* text;
  COLORREF textColor;
  int fontSize;
  int fontWeight;
};

static LRESULT CALLBACK TransparentWidgetWndProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
  TransparentWidgetData* data = (TransparentWidgetData*)GetWindowLongPtrW(hwnd, GWLP_USERDATA);

  switch (uMsg) {
    case WM_PAINT: {
      PAINTSTRUCT ps;
      HDC hdc = BeginPaint(hwnd, &ps);

      RECT rect;
      GetClientRect(hwnd, &rect);

      // Transparent key color: RGB(0,0,0). If textColor is pure black, use RGB(0,0,1).
      COLORREF keyColor = (data && data->textColor == RGB(0, 0, 0)) ? RGB(0, 0, 1) : RGB(0, 0, 0);
      HBRUSH bgBrush = CreateSolidBrush(keyColor);
      FillRect(hdc, &rect, bgBrush);
      DeleteObject(bgBrush);

      if (data && data->text) {
        HFONT hFont = CreateFontW(
          data->fontSize,
          0, 0, 0,
          data->fontWeight,
          FALSE, FALSE, FALSE,
          DEFAULT_CHARSET,
          OUT_DEFAULT_PRECIS,
          CLIP_DEFAULT_PRECIS,
          CLEARTYPE_QUALITY,
          DEFAULT_PITCH | FF_DONTCARE,
          L"Segoe UI"
        );

        HFONT hOldFont = (HFONT)SelectObject(hdc, hFont);
        SetBkMode(hdc, TRANSPARENT);
        SetTextColor(hdc, data->textColor);

        DrawTextW(hdc, data->text, -1, &rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

        SelectObject(hdc, hOldFont);
        DeleteObject(hFont);
      }

      EndPaint(hwnd, &ps);
      return 0;
    }

    case WM_LBUTTONDOWN:
    case WM_RBUTTONDOWN:
    case WM_MBUTTONDOWN:
    case WM_KEYDOWN: {
      DestroyWindow(hwnd);
      return 0;
    }

    case WM_DESTROY: {
      PostQuitMessage(0);
      return 0;
    }
  }

  return DefWindowProcW(hwnd, uMsg, wParam, lParam);
}

static inline int32_t win_show_transparent_window(
  const char* utf8Text,
  int32_t fontSize,
  uint32_t textColor,
  int32_t fontWeight,
  int32_t timeoutMs
) {
  HINSTANCE hInstance = GetModuleHandleW(NULL);

  WNDCLASSEXW wc;
  ZeroMemory(&wc, sizeof(wc));
  wc.cbSize = sizeof(WNDCLASSEXW);
  wc.lpfnWndProc = TransparentWidgetWndProc;
  wc.hInstance = hInstance;
  wc.lpszClassName = WIDGET_CLASS_NAME;
  wc.hCursor = LoadCursorW(NULL, (LPCWSTR)IDC_HAND);
  COLORREF keyColor = (textColor == RGB(0, 0, 0)) ? RGB(0, 0, 1) : RGB(0, 0, 0);
  wc.hbrBackground = CreateSolidBrush(keyColor);

  RegisterClassExW(&wc);

  int wlen = MultiByteToWideChar(CP_UTF8, 0, utf8Text ? utf8Text : "HELLO", -1, NULL, 0);
  wchar_t* wtext = (wchar_t*)malloc((wlen > 0 ? wlen : 1) * sizeof(wchar_t));
  if (wlen > 0) {
    MultiByteToWideChar(CP_UTF8, 0, utf8Text ? utf8Text : "HELLO", -1, wtext, wlen);
  } else {
    wtext[0] = 0;
  }

  if (fontSize <= 0) fontSize = 120; // ~90pt
  if (fontWeight <= 0) fontWeight = 800; // FW_ULTRABOLD

  TransparentWidgetData data;
  data.text = wtext;
  data.textColor = textColor != 0 ? (COLORREF)textColor : RGB(255, 0, 0);
  data.fontSize = fontSize;
  data.fontWeight = fontWeight;

  HDC hdcScreen = GetDC(NULL);
  HFONT hFont = CreateFontW(
    fontSize, 0, 0, 0, fontWeight, FALSE, FALSE, FALSE,
    DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
    CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI"
  );
  HFONT hOldFont = (HFONT)SelectObject(hdcScreen, hFont);

  RECT calcRect = {0, 0, 0, 0};
  DrawTextW(hdcScreen, data.text, -1, &calcRect, DT_CALCRECT | DT_SINGLELINE);

  SelectObject(hdcScreen, hOldFont);
  DeleteObject(hFont);
  ReleaseDC(NULL, hdcScreen);

  int padX = 60;
  int padY = 40;
  int winW = (calcRect.right - calcRect.left) + padX * 2;
  int winH = (calcRect.bottom - calcRect.top) + padY * 2;

  int screenW = GetSystemMetrics(SM_CXSCREEN);
  int screenH = GetSystemMetrics(SM_CYSCREEN);
  int posX = (screenW - winW) / 2;
  int posY = (screenH - winH) / 2;

  HWND hwnd = CreateWindowExW(
    WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
    WIDGET_CLASS_NAME,
    L"TransparentWidget",
    WS_POPUP,
    posX, posY, winW, winH,
    NULL, NULL, hInstance, NULL
  );

  if (!hwnd) {
    free(wtext);
    return -1;
  }

  SetWindowLongPtrW(hwnd, GWLP_USERDATA, (LONG_PTR)&data);
  SetLayeredWindowAttributes(hwnd, keyColor, 0, LWA_COLORKEY);

  ShowWindow(hwnd, SW_SHOW);
  UpdateWindow(hwnd);
  SetForegroundWindow(hwnd);

  if (timeoutMs > 0) {
    SetTimer(hwnd, 1, (UINT)timeoutMs, NULL);
  }

  MSG msg;
  while (GetMessageW(&msg, NULL, 0, 0)) {
    if (msg.message == WM_TIMER && msg.hwnd == hwnd) {
      DestroyWindow(hwnd);
      break;
    }
    TranslateMessage(&msg);
    DispatchMessageW(&msg);
  }

  UnregisterClassW(WIDGET_CLASS_NAME, hInstance);
  free(wtext);
  return 0;
}

static inline void* win_create_transparent_window(
  const char* utf8Text,
  int32_t fontSize,
  uint32_t textColor,
  int32_t fontWeight
) {
  HINSTANCE hInstance = GetModuleHandleW(NULL);

  WNDCLASSEXW wc;
  ZeroMemory(&wc, sizeof(wc));
  wc.cbSize = sizeof(WNDCLASSEXW);
  wc.lpfnWndProc = TransparentWidgetWndProc;
  wc.hInstance = hInstance;
  wc.lpszClassName = WIDGET_CLASS_NAME;
  wc.hCursor = LoadCursorW(NULL, (LPCWSTR)IDC_HAND);
  COLORREF keyColor = (textColor == RGB(0, 0, 0)) ? RGB(0, 0, 1) : RGB(0, 0, 0);
  wc.hbrBackground = CreateSolidBrush(keyColor);

  RegisterClassExW(&wc);

  int wlen = MultiByteToWideChar(CP_UTF8, 0, utf8Text ? utf8Text : "HELLO", -1, NULL, 0);
  wchar_t* wtext = (wchar_t*)malloc((wlen > 0 ? wlen : 1) * sizeof(wchar_t));
  if (wlen > 0) {
    MultiByteToWideChar(CP_UTF8, 0, utf8Text ? utf8Text : "HELLO", -1, wtext, wlen);
  } else {
    wtext[0] = 0;
  }

  if (fontSize <= 0) fontSize = 120;
  if (fontWeight <= 0) fontWeight = 800;

  TransparentWidgetData* data = (TransparentWidgetData*)malloc(sizeof(TransparentWidgetData));
  data->text = wtext;
  data->textColor = textColor != 0 ? (COLORREF)textColor : RGB(255, 0, 0);
  data->fontSize = fontSize;
  data->fontWeight = fontWeight;

  HDC hdcScreen = GetDC(NULL);
  HFONT hFont = CreateFontW(
    fontSize, 0, 0, 0, fontWeight, FALSE, FALSE, FALSE,
    DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
    CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI"
  );
  HFONT hOldFont = (HFONT)SelectObject(hdcScreen, hFont);

  RECT calcRect = {0, 0, 0, 0};
  DrawTextW(hdcScreen, data->text, -1, &calcRect, DT_CALCRECT | DT_SINGLELINE);

  SelectObject(hdcScreen, hOldFont);
  DeleteObject(hFont);
  ReleaseDC(NULL, hdcScreen);

  int padX = 60;
  int padY = 40;
  int winW = (calcRect.right - calcRect.left) + padX * 2;
  int winH = (calcRect.bottom - calcRect.top) + padY * 2;

  int screenW = GetSystemMetrics(SM_CXSCREEN);
  int screenH = GetSystemMetrics(SM_CYSCREEN);
  int posX = (screenW - winW) / 2;
  int posY = (screenH - winH) / 2;

  HWND hwnd = CreateWindowExW(
    WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
    WIDGET_CLASS_NAME,
    L"TransparentWidget",
    WS_POPUP,
    posX, posY, winW, winH,
    NULL, NULL, hInstance, NULL
  );

  if (!hwnd) {
    free(wtext);
    free(data);
    return NULL;
  }

  SetWindowLongPtrW(hwnd, GWLP_USERDATA, (LONG_PTR)data);
  SetLayeredWindowAttributes(hwnd, keyColor, 0, LWA_COLORKEY);

  ShowWindow(hwnd, SW_SHOW);
  UpdateWindow(hwnd);
  SetForegroundWindow(hwnd);

  return (void*)hwnd;
}

static inline bool win_close_window(void* hwnd) {
  if (!hwnd) return false;
  return DestroyWindow((HWND)hwnd) != 0;
}

static inline int32_t win_message_box(const char* text, const char* title, uint32_t type) {
  return (int32_t)MessageBoxA(NULL, text ? text : "", title ? title : "", (UINT)type);
}
`

const api = {
  // === Win32 Executable & Process Identification ===
  getExecutablePath: {
    parameters: ['buffer', 'u32'],
    pointers: ['char*'],
    result: 'i32',
    name: 'win_get_executable_path'
  },
  getExecutablePath2: {
    parameters: ['pointer', 'u32'],
    pointers: ['char*'],
    result: 'i32',
    name: 'win_get_executable_path'
  },

  // === Win32 Native Handle & Filesystem APIs ===
  createFile: {
    parameters: ['string', 'u32', 'u32'],
    pointers: ['const char*'],
    result: 'pointer',
    name: 'win_create_file'
  },
  readFile: {
    parameters: ['pointer', 'pointer', 'u32'],
    pointers: ['HANDLE', 'char*'],
    result: 'i32',
    name: 'win_read_file'
  },
  writeFile: {
    parameters: ['pointer', 'pointer', 'u32'],
    pointers: ['HANDLE', 'const char*'],
    result: 'i32',
    name: 'win_write_file'
  },
  closeHandle: {
    parameters: ['pointer'],
    pointers: ['HANDLE'],
    result: 'bool',
    name: 'win_close_handle'
  },
  getFileSize: {
    parameters: ['pointer'],
    pointers: ['HANDLE'],
    result: 'u64',
    name: 'win_get_file_size'
  },
  getFileType: {
    parameters: ['pointer'],
    pointers: ['HANDLE'],
    result: 'u32',
    name: 'win_get_file_type'
  },
  copyFile: {
    parameters: ['string', 'string', 'bool'],
    pointers: ['const char*', 'const char*'],
    result: 'bool',
    name: 'win_copy_file'
  },
  moveFile: {
    parameters: ['string', 'string'],
    pointers: ['const char*', 'const char*'],
    result: 'bool',
    name: 'win_move_file'
  },
  deleteFile: {
    parameters: ['string'],
    pointers: ['const char*'],
    result: 'bool',
    name: 'DeleteFileA'
  },
  createDirectory: {
    parameters: ['string'],
    pointers: ['const char*'],
    result: 'bool',
    name: 'win_create_directory'
  },
  removeDirectory: {
    parameters: ['string'],
    pointers: ['const char*'],
    result: 'bool',
    name: 'RemoveDirectoryA'
  },
  getFileAttributes: {
    parameters: ['string'],
    pointers: ['const char*'],
    result: 'u32',
    name: 'GetFileAttributesA'
  },
  getFileAttributesEx: {
    parameters: ['string', 'pointer'],
    pointers: ['const char*', 'uint32_t*'],
    result: 'bool',
    name: 'win_get_file_attributes_ex'
  },
  setFileTime: {
    parameters: ['string', 'f64', 'f64'],
    pointers: ['const char*'],
    result: 'bool',
    name: 'win_set_file_time'
  },

  // === Win32 Process, Thread & Diagnostics ===
  createProcess: {
    parameters: ['string'],
    pointers: ['const char*'],
    result: 'i32',
    name: 'win_create_process'
  },
  getCurrentProcess: {
    parameters: [],
    result: 'pointer',
    name: 'GetCurrentProcess'
  },
  getProcessMemoryInfo: {
    parameters: ['pointer', 'u32'],
    pointers: ['void*'],
    result: 'bool',
    name: 'win_get_process_memory_info'
  },
  GetCurrentProcessId: {
    parameters: [],
    result: 'u32'
  },
  ExitProcess: {
    parameters: ['u32'],
    result: 'void'
  },
  Sleep: {
    parameters: ['u32'],
    result: 'void'
  },
  QueryPerformanceCounter: {
    parameters: ['pointer'],
    pointers: ['LARGE_INTEGER*'],
    result: 'i32'
  },
  QueryPerformanceFrequency: {
    parameters: ['pointer'],
    pointers: ['LARGE_INTEGER*'],
    result: 'i32'
  },

  // === Win32 Virtual Memory (Kernel32) ===
  VirtualAlloc: {
    parameters: ['pointer', 'u32', 'u32', 'u32'],
    result: 'pointer'
  },
  VirtualFree: {
    parameters: ['pointer', 'u32', 'u32'],
    result: 'i32'
  },
  VirtualProtect: {
    parameters: ['pointer', 'u32', 'u32', 'pointer'],
    pointers: [, , , 'DWORD*'],
    result: 'i32'
  },
  virtualAlloc: {
    parameters: ['pointer', 'u32', 'u32', 'u32'],
    result: 'pointer',
    name: 'VirtualAlloc'
  },
  virtualFree: {
    parameters: ['pointer', 'u32', 'u32'],
    result: 'i32',
    name: 'VirtualFree'
  },
  virtualProtect: {
    parameters: ['pointer', 'u32', 'u32', 'pointer'],
    pointers: [, , , 'DWORD*'],
    result: 'i32',
    name: 'VirtualProtect'
  },

  // === Dynamic Linker ===
  LoadLibraryA: {
    parameters: ['string'],
    pointers: ['const char*'],
    result: 'pointer',
    name: 'win_load_library'
  },
  GetProcAddress: {
    parameters: ['pointer', 'string'],
    pointers: ['void*', 'const char*'],
    result: 'pointer',
    name: 'win_get_proc_address'
  },
  FreeLibrary: {
    parameters: ['pointer'],
    pointers: ['void*'],
    result: 'i32',
    name: 'win_free_library'
  },
  GetLastError: {
    parameters: [],
    result: 'u32'
  },
  loadLibrary: {
    parameters: ['string'],
    pointers: ['const char*'],
    result: 'pointer',
    name: 'win_load_library'
  },
  getProcAddress: {
    parameters: ['pointer', 'string'],
    pointers: ['void*', 'const char*'],
    result: 'pointer',
    name: 'win_get_proc_address'
  },
  freeLibrary: {
    parameters: ['pointer'],
    pointers: ['void*'],
    result: 'i32',
    name: 'win_free_library'
  },
  dlopen: {
    parameters: ['string', 'i32'],
    pointers: ['const char*'],
    result: 'pointer',
    name: 'win_dlopen'
  },
  dlsym: {
    parameters: ['pointer', 'string'],
    pointers: ['void*', 'const char*'],
    result: 'pointer',
    name: 'win_dlsym'
  },
  dlclose: {
    parameters: ['pointer'],
    pointers: ['void*'],
    result: 'i32',
    name: 'win_dlclose'
  },

  // === Win32 I/O Completion Port (IOCP) Kernel Queue ===
  iocpCreate: {
    parameters: ['u32'],
    result: 'pointer',
    name: 'win_iocp_create'
  },
  iocpAssociate: {
    parameters: ['pointer', 'pointer', 'u64'],
    pointers: ['HANDLE', 'HANDLE'],
    result: 'bool',
    name: 'win_iocp_associate'
  },
  iocpPost: {
    parameters: ['pointer', 'u32', 'u64', 'pointer'],
    pointers: ['HANDLE', , , 'void*'],
    result: 'bool',
    name: 'win_iocp_post'
  },
  iocpGet: {
    parameters: ['pointer', 'u32', 'pointer'],
    pointers: ['HANDLE', , 'uint64_t*'],
    result: 'i32',
    name: 'win_iocp_get'
  },
  iocpGetEx: {
    parameters: ['pointer', 'pointer', 'u32', 'pointer', 'u32', 'bool'],
    pointers: ['HANDLE', 'void*', , 'uint32_t*'],
    result: 'i32',
    name: 'win_iocp_get_ex'
  },

  // === Win32 Memory Mapping (Zero-Copy Snapshot Sharing) ===
  mmapFile: {
    parameters: ['string', 'pointer', 'pointer'],
    pointers: ['const char*', 'uint64_t*', 'void**'],
    result: 'pointer',
    name: 'win_mmap_file'
  },
  munmapFile: {
    parameters: ['pointer', 'pointer', 'pointer'],
    pointers: ['void*', 'HANDLE', 'HANDLE'],
    result: 'bool',
    name: 'win_munmap_file'
  },

  // === Win32 Native Thread Spawning & Synchronization ===
  createThread: {
    parameters: ['pointer', 'pointer', 'u32', 'u32', 'pointer'],
    pointers: ['void*', 'void*', , , 'uint32_t*'],
    result: 'pointer',
    name: 'win_create_thread'
  },
  waitForSingleObject: {
    parameters: ['pointer', 'u32'],
    pointers: ['HANDLE'],
    result: 'u32',
    name: 'win_wait_for_single_object'
  },

  // === Standard CRT Memory Management ===
  calloc: {
    parameters: ['u32', 'u32'],
    result: 'pointer'
  },
  malloc: {
    parameters: ['u32'],
    result: 'pointer'
  },
  realloc: {
    parameters: ['pointer', 'u32'],
    result: 'pointer'
  },
  free: {
    parameters: ['pointer'],
    result: 'void'
  },
  memcpy: {
    parameters: ['pointer', 'pointer', 'u32'],
    result: 'pointer'
  },
  memset: {
    parameters: ['pointer', 'i32', 'u32'],
    result: 'pointer'
  },
  memmove: {
    parameters: ['pointer', 'pointer', 'u32'],
    result: 'pointer'
  },

  // === Console & Terminal ===
  GetStdHandle: {
    parameters: ['i32'],
    result: 'pointer'
  },
  GetConsoleMode: {
    parameters: ['pointer', 'pointer'],
    pointers: ['HANDLE', 'DWORD*'],
    result: 'i32'
  },
  SetConsoleMode: {
    parameters: ['pointer', 'u32'],
    pointers: ['HANDLE'],
    result: 'i32'
  },
  isatty: {
    parameters: ['i32'],
    result: 'i32',
    name: '_isatty'
  },

  // === CRT Top-Level Convenience Aliases ===
  read: {
    parameters: ['i32', 'pointer', 'i32'],
    result: 'i32',
    name: '_read'
  },
  write: {
    parameters: ['i32', 'pointer', 'i32'],
    result: 'i32',
    name: '_write'
  },
  write_string: {
    parameters: ['i32', 'string', 'i32'],
    pointers: [, 'const char*'],
    result: 'i32',
    name: '_write'
  },
  close: {
    parameters: ['i32'],
    result: 'i32',
    name: '_close'
  },
  open: {
    parameters: ['string', 'i32', 'i32'],
    pointers: ['const char*'],
    result: 'i32',
    name: '_open'
  },
  lseek: {
    parameters: ['i32', 'u32', 'i32'],
    result: 'u32',
    name: '_lseek'
  },
  chdir: {
    parameters: ['string'],
    pointers: ['const char*'],
    result: 'i32',
    name: 'SetCurrentDirectoryA'
  },
  getenv: {
    parameters: ['string'],
    pointers: ['const char*'],
    result: 'pointer',
    rpointer: 'char*',
    name: 'getenv'
  },
  setenv: {
    parameters: ['string', 'string'],
    pointers: ['const char*', 'const char*'],
    result: 'i32',
    name: '_putenv_s'
  },

  // === Win32 Windowing & Transparent Overlay APIs ===
  showTransparentWindow: {
    parameters: ['string', 'i32', 'u32', 'i32', 'i32'],
    pointers: ['const char*'],
    result: 'i32',
    name: 'win_show_transparent_window'
  },
  createTransparentWindow: {
    parameters: ['string', 'i32', 'u32', 'i32'],
    pointers: ['const char*'],
    result: 'pointer',
    name: 'win_create_transparent_window'
  },
  closeWindow: {
    parameters: ['pointer'],
    pointers: ['HWND'],
    result: 'bool',
    name: 'win_close_window'
  },
  messageBox: {
    parameters: ['string', 'string', 'u32'],
    pointers: ['const char*', 'const char*'],
    result: 'i32',
    name: 'win_message_box'
  }
}

// === Dedicated 'posix' submodule for CRT POSIX compliance on Windows ===
const submodules = {
  posix: {
    api: {
      read: {
        parameters: ['i32', 'pointer', 'i32'],
        result: 'i32',
        name: '_read'
      },
      write: {
        parameters: ['i32', 'pointer', 'i32'],
        result: 'i32',
        name: '_write'
      },
      write_string: {
        parameters: ['i32', 'string', 'i32'],
        pointers: [, 'const char*'],
        result: 'i32',
        name: '_write'
      },
      close: {
        parameters: ['i32'],
        result: 'i32',
        name: '_close'
      },
      open: {
        parameters: ['string', 'i32', 'i32'],
        pointers: ['const char*'],
        result: 'i32',
        name: '_open'
      },
      lseek: {
        parameters: ['i32', 'u32', 'i32'],
        result: 'u32',
        name: '_lseek'
      },
      stat: {
        parameters: ['string', 'pointer'],
        pointers: ['const char*', 'struct _stat *'],
        result: 'i32',
        name: '_stat'
      },
      fstat: {
        parameters: ['i32', 'pointer'],
        pointers: [, 'struct _stat *'],
        result: 'i32',
        name: '_fstat'
      },
      rename: {
        parameters: ['string', 'string'],
        result: 'i32'
      },
      unlink: {
        parameters: ['string'],
        result: 'i32',
        name: '_unlink'
      },
      mkdir: {
        parameters: ['string'],
        result: 'i32',
        name: '_mkdir'
      },
      rmdir: {
        parameters: ['string'],
        result: 'i32',
        name: '_rmdir'
      },
      chdir: {
        parameters: ['string'],
        result: 'i32',
        name: '_chdir'
      },
      getcwd: {
        parameters: ['buffer', 'i32'],
        pointers: ['char*'],
        result: 'pointer',
        rpointer: ['char*'],
        name: '_getcwd'
      }
    },
    constants: {
      O_RDONLY: 0x0000,
      O_WRONLY: 0x0001,
      O_RDWR: 0x0002,
      O_APPEND: 0x0008,
      O_CREAT: 0x0100,
      O_TRUNC: 0x0200,
      O_BINARY: 0x8000,
      _S_IREAD: 0x0100,
      _S_IWRITE: 0x0080,
      S_IRUSR: 0x0100,
      S_IWUSR: 0x0080,
      S_IFREG: 0x8000,
      S_IFDIR: 0x4000,
      S_IFCHR: 0x2000,
      S_IFMT: 0xF000,
      SEEK_SET: 0,
      SEEK_CUR: 1,
      SEEK_END: 2,
      STDIN: 0,
      STDOUT: 1,
      STDERR: 2,
      EAGAIN: 11
    }
  }
}

const constants = {
  // Win32 Access & File Share Modes
  GENERIC_READ: 0x80000000,
  GENERIC_WRITE: 0x40000000,
  FILE_SHARE_READ: 1,
  FILE_SHARE_WRITE: 2,
  CREATE_NEW: 1,
  CREATE_ALWAYS: 2,
  OPEN_EXISTING: 3,
  OPEN_ALWAYS: 4,
  TRUNCATE_EXISTING: 5,

  // Win32 File Attributes
  FILE_ATTRIBUTE_READONLY: 1,
  FILE_ATTRIBUTE_DIRECTORY: 16,
  FILE_ATTRIBUTE_NORMAL: 128,
  FILE_ATTRIBUTE_TEMPORARY: 256,

  // Win32 File Types
  FILE_TYPE_UNKNOWN: 0,
  FILE_TYPE_DISK: 1,
  FILE_TYPE_CHAR: 2,
  FILE_TYPE_PIPE: 3,
  FILE_TYPE_REMOTE: 0x8000,

  // Standard Handles & Error Sentinels
  INVALID_HANDLE_VALUE: -1,
  STDIN: 0,
  STDOUT: 1,
  STDERR: 2,
  STD_INPUT_HANDLE: -10,
  STD_OUTPUT_HANDLE: -11,
  STD_ERROR_HANDLE: -12,

  // Win32 Virtual Memory Constants
  MEM_COMMIT: 0x1000,
  MEM_RESERVE: 0x2000,
  MEM_RELEASE: 0x8000,
  PAGE_NOACCESS: 1,
  PAGE_READONLY: 2,
  PAGE_READWRITE: 4,
  PAGE_EXECUTE: 16,
  PAGE_EXECUTE_READ: 32,
  PAGE_EXECUTE_READWRITE: 64,

  // Console Modes
  ENABLE_PROCESSED_INPUT: 1,
  ENABLE_LINE_INPUT: 2,
  ENABLE_ECHO_INPUT: 4,
  ENABLE_VIRTUAL_TERMINAL_INPUT: 512,
  ENABLE_PROCESSED_OUTPUT: 1,
  ENABLE_WRAP_AT_EOL_OUTPUT: 2,
  ENABLE_VIRTUAL_TERMINAL_PROCESSING: 4,

  // Dynamic Linker Modes
  RTLD_LAZY: 1,
  RTLD_NOW: 2,

  // IOCP & Synchronization Sentinels
  INFINITE: 0xFFFFFFFF,
  WAIT_OBJECT_0: 0,
  WAIT_TIMEOUT: 258,
  WAIT_FAILED: 0xFFFFFFFF,

  // Win32 Font Weights & Windowing Constants
  FW_DONTCARE: 0,
  FW_THIN: 100,
  FW_EXTRALIGHT: 200,
  FW_LIGHT: 300,
  FW_NORMAL: 400,
  FW_MEDIUM: 500,
  FW_SEMIBOLD: 600,
  FW_BOLD: 700,
  FW_EXTRABOLD: 800,
  FW_ULTRABOLD: 800,
  FW_HEAVY: 900,
  FW_BLACK: 900,

  WS_POPUP: 0x80000000,
  WS_EX_LAYERED: 0x00080000,
  WS_EX_TOPMOST: 0x00000008,
  WS_EX_TOOLWINDOW: 0x00000080,

  LWA_COLORKEY: 1,
  LWA_ALPHA: 2,

  MB_OK: 0x00000000,
  MB_OKCANCEL: 0x00000001,
  MB_YESNO: 0x00000004,
  MB_ICONINFORMATION: 0x00000040,
  MB_ICONEXCLAMATION: 0x00000030,
  MB_ICONERROR: 0x00000010
}

const structs = [
  'struct _stat',
  'LARGE_INTEGER',
  'PROCESS_MEMORY_COUNTERS',
  'OVERLAPPED_ENTRY'
]

const includes = [
  'windows.h',
  'io.h',
  'psapi.h',
  'direct.h',
  'process.h',
  'sys/stat.h',
  'fcntl.h',
  'stdio.h',
  'stdlib.h',
  'string.h'
]

const name = 'platform_windows'
const aliases = ['win', 'core', 'platform']
const libs = ['kernel32', 'psapi', 'user32', 'gdi32']
const obj = []

export {
  api, submodules, aliases, includes, name, libs, obj, constants, structs, preamble
}

export default {
  api, submodules, aliases, includes, name, libs, obj, constants, structs, preamble
}
