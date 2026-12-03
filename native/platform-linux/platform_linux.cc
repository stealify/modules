// [Auto-generated bindings by awesome-os-component]




#include <stdlib.h>

#include <unistd.h>

#include <sys/stat.h>

#include <fcntl.h>

#include <dirent.h>

#include <dlfcn.h>

#include <sys/mman.h>

#include <stdio.h>

#include <sys/wait.h>

#include <signal.h>

#include <sys/resource.h>

#include <sys/times.h>

#include <string.h>

#include <time.h>

#include <errno.h>

#include <sys/reboot.h>

#include <sys/types.h>






#include "binding.h"

static const component_api_t* g_component = nullptr;


#ifdef __linux__

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif


static void dlopenSlow(component_args_t* args) {
  size_t v0_len = 0;
  const char* v0 = g_component->arg_string(args, 0, &v0_len);
  int32_t v1 = static_cast<int32_t>(g_component->arg_i32(args, 1));
  void* rc = dlopen(v0, v1);
  g_component->return_pointer(args, (void*)(rc));
}

static void dlopenFast(void* p, component_fast_string* const p0, int32_t p1, uint64_t* p_ret) {
  component_fast_string* const v0 = p0;
  int32_t v1 = p1;
  void* r = dlopen(v0->data, v1);

  p_ret[0] = (uint64_t)r;
}
static const component_type_t dlopen_params[3] = {
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t dlopen_def = {
  "dlopen",
  reinterpret_cast<void*>(&dlopenFast),
  dlopenSlow,
  COMPONENT_TYPE_VOID,
  3,
  dlopen_params,
  true
};

static void dlsymSlow(component_args_t* args) {
  void* v0 = reinterpret_cast<void*>(g_component->arg_pointer(args, 0));
  size_t v1_len = 0;
  const char* v1 = g_component->arg_string(args, 1, &v1_len);
  void* rc = dlsym(v0, v1);
  g_component->return_pointer(args, (void*)(rc));
}

static void dlsymFast(void* p, uint64_t* p0, component_fast_string* const p1, uint64_t* p_ret) {
  void* v0 = reinterpret_cast<void*>(p0);
  component_fast_string* const v1 = p1;
  void* r = dlsym(v0, v1->data);

  p_ret[0] = (uint64_t)r;
}
static const component_type_t dlsym_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t dlsym_def = {
  "dlsym",
  reinterpret_cast<void*>(&dlsymFast),
  dlsymSlow,
  COMPONENT_TYPE_VOID,
  3,
  dlsym_params,
  true
};

static void dlcloseSlow(component_args_t* args) {
  void* v0 = reinterpret_cast<void*>(g_component->arg_pointer(args, 0));
  int32_t rc = dlclose(v0);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t dlcloseFast(void* p, uint64_t* p0) {
  void* v0 = reinterpret_cast<void*>(p0);
  return dlclose(v0);
}
static const component_type_t dlclose_params[1] = {
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t dlclose_def = {
  "dlclose",
  reinterpret_cast<void*>(&dlcloseFast),
  dlcloseSlow,
  COMPONENT_TYPE_I32,
  1,
  dlclose_params,
  true
};

static void dlerrorSlow(component_args_t* args) {

  char* rc = dlerror();
  g_component->return_pointer(args, (void*)(rc));
}

static void dlerrorFast(void* p, uint64_t* p_ret) {

  char* r = dlerror();

  p_ret[0] = (uint64_t)r;
}
static const component_type_t dlerror_params[1] = {
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t dlerror_def = {
  "dlerror",
  reinterpret_cast<void*>(&dlerrorFast),
  dlerrorSlow,
  COMPONENT_TYPE_VOID,
  1,
  dlerror_params,
  true
};

static void readSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  void* v1 = reinterpret_cast<void*>(g_component->arg_pointer(args, 1));
  int32_t v2 = static_cast<int32_t>(g_component->arg_i32(args, 2));
  int32_t rc = read(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t readFast(void* p, int32_t p0, uint64_t* p1, int32_t p2) {
  int32_t v0 = p0;
  void* v1 = reinterpret_cast<void*>(p1);
  int32_t v2 = p2;
  return read(v0, v1, v2);
}
static const component_type_t read_params[3] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_BUFFER,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t read_def = {
  "read",
  reinterpret_cast<void*>(&readFast),
  readSlow,
  COMPONENT_TYPE_I32,
  3,
  read_params,
  true
};

static void read2Slow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  void* v1 = reinterpret_cast<void*>(g_component->arg_pointer(args, 1));
  int32_t v2 = static_cast<int32_t>(g_component->arg_i32(args, 2));
  int32_t rc = read(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t read2Fast(void* p, int32_t p0, uint64_t* p1, int32_t p2) {
  int32_t v0 = p0;
  void* v1 = reinterpret_cast<void*>(p1);
  int32_t v2 = p2;
  return read(v0, v1, v2);
}
static const component_type_t read2_params[3] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t read2_def = {
  "read2",
  reinterpret_cast<void*>(&read2Fast),
  read2Slow,
  COMPONENT_TYPE_I32,
  3,
  read2_params,
  true
};

static void writeSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  void* v1 = reinterpret_cast<void*>(g_component->arg_pointer(args, 1));
  int32_t v2 = static_cast<int32_t>(g_component->arg_i32(args, 2));
  int32_t rc = write(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t writeFast(void* p, int32_t p0, uint64_t* p1, int32_t p2) {
  int32_t v0 = p0;
  void* v1 = reinterpret_cast<void*>(p1);
  int32_t v2 = p2;
  return write(v0, v1, v2);
}
static const component_type_t write_params[3] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_BUFFER,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t write_def = {
  "write",
  reinterpret_cast<void*>(&writeFast),
  writeSlow,
  COMPONENT_TYPE_I32,
  3,
  write_params,
  true
};

static void write2Slow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  void* v1 = reinterpret_cast<void*>(g_component->arg_pointer(args, 1));
  int32_t v2 = static_cast<int32_t>(g_component->arg_i32(args, 2));
  int32_t rc = write(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t write2Fast(void* p, int32_t p0, uint64_t* p1, int32_t p2) {
  int32_t v0 = p0;
  void* v1 = reinterpret_cast<void*>(p1);
  int32_t v2 = p2;
  return write(v0, v1, v2);
}
static const component_type_t write2_params[3] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t write2_def = {
  "write2",
  reinterpret_cast<void*>(&write2Fast),
  write2Slow,
  COMPONENT_TYPE_I32,
  3,
  write2_params,
  true
};

static void write_stringSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  size_t v1_len = 0;
  const char* v1 = g_component->arg_string(args, 1, &v1_len);
  int32_t v2 = static_cast<int32_t>(g_component->arg_i32(args, 2));
  int32_t rc = write(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t write_stringFast(void* p, int32_t p0, component_fast_string* const p1, int32_t p2) {
  int32_t v0 = p0;
  component_fast_string* const v1 = p1;
  int32_t v2 = p2;
  return write(v0, v1->data, v2);
}
static const component_type_t write_string_params[3] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t write_string_def = {
  "write_string",
  reinterpret_cast<void*>(&write_stringFast),
  write_stringSlow,
  COMPONENT_TYPE_I32,
  3,
  write_string_params,
  true
};

static void putcharSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  int32_t rc = putchar(v0);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t putcharFast(void* p, int32_t p0) {
  int32_t v0 = p0;
  return putchar(v0);
}
static const component_type_t putchar_params[1] = {
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t putchar_def = {
  "putchar",
  reinterpret_cast<void*>(&putcharFast),
  putcharSlow,
  COMPONENT_TYPE_I32,
  1,
  putchar_params,
  true
};

static void getcharSlow(component_args_t* args) {

  int32_t rc = getchar();
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t getcharFast(void* p) {

  return getchar();
}
static const component_fast_call_def_t getchar_def = {
  "getchar",
  reinterpret_cast<void*>(&getcharFast),
  getcharSlow,
  COMPONENT_TYPE_I32,
  0,
  nullptr,
  true
};

static void closeSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  int32_t rc = close(v0);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t closeFast(void* p, int32_t p0) {
  int32_t v0 = p0;
  return close(v0);
}
static const component_type_t close_params[1] = {
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t close_def = {
  "close",
  reinterpret_cast<void*>(&closeFast),
  closeSlow,
  COMPONENT_TYPE_I32,
  1,
  close_params,
  true
};

static void readlinkSlow(component_args_t* args) {
  size_t v0_len = 0;
  const char* v0 = g_component->arg_string(args, 0, &v0_len);
  char* v1 = reinterpret_cast<char*>(g_component->arg_pointer(args, 1));
  uint32_t v2 = static_cast<uint32_t>(g_component->arg_u32(args, 2));
  uint32_t rc = readlink(v0, v1, v2);
  g_component->return_u32(args, static_cast<uint32_t>(rc));
}

static uint32_t readlinkFast(void* p, component_fast_string* const p0, uint64_t* p1, uint32_t p2) {
  component_fast_string* const v0 = p0;
  char* v1 = reinterpret_cast<char*>(p1);
  uint32_t v2 = p2;
  return readlink(v0->data, v1, v2);
}
static const component_type_t readlink_params[3] = {
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_BUFFER,
  COMPONENT_TYPE_U32
};
static const component_fast_call_def_t readlink_def = {
  "readlink",
  reinterpret_cast<void*>(&readlinkFast),
  readlinkSlow,
  COMPONENT_TYPE_U32,
  3,
  readlink_params,
  true
};

static void readlink2Slow(component_args_t* args) {
  size_t v0_len = 0;
  const char* v0 = g_component->arg_string(args, 0, &v0_len);
  char* v1 = reinterpret_cast<char*>(g_component->arg_pointer(args, 1));
  uint32_t v2 = static_cast<uint32_t>(g_component->arg_u32(args, 2));
  int32_t rc = readlink(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t readlink2Fast(void* p, component_fast_string* const p0, uint64_t* p1, uint32_t p2) {
  component_fast_string* const v0 = p0;
  char* v1 = reinterpret_cast<char*>(p1);
  uint32_t v2 = p2;
  return readlink(v0->data, v1, v2);
}
static const component_type_t readlink2_params[3] = {
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32
};
static const component_fast_call_def_t readlink2_def = {
  "readlink2",
  reinterpret_cast<void*>(&readlink2Fast),
  readlink2Slow,
  COMPONENT_TYPE_I32,
  3,
  readlink2_params,
  true
};

static void preadSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  void* v1 = reinterpret_cast<void*>(g_component->arg_pointer(args, 1));
  int32_t v2 = static_cast<int32_t>(g_component->arg_i32(args, 2));
  uint32_t v3 = static_cast<uint32_t>(g_component->arg_u32(args, 3));
  int32_t rc = pread(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t preadFast(void* p, int32_t p0, uint64_t* p1, int32_t p2, uint32_t p3) {
  int32_t v0 = p0;
  void* v1 = reinterpret_cast<void*>(p1);
  int32_t v2 = p2;
  uint32_t v3 = p3;
  return pread(v0, v1, v2, v3);
}
static const component_type_t pread_params[4] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_BUFFER,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_U32
};
static const component_fast_call_def_t pread_def = {
  "pread",
  reinterpret_cast<void*>(&preadFast),
  preadSlow,
  COMPONENT_TYPE_I32,
  4,
  pread_params,
  true
};

static void lseekSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  uint32_t v1 = static_cast<uint32_t>(g_component->arg_u32(args, 1));
  int32_t v2 = static_cast<int32_t>(g_component->arg_i32(args, 2));
  uint32_t rc = lseek(v0, v1, v2);
  g_component->return_u32(args, static_cast<uint32_t>(rc));
}

static uint32_t lseekFast(void* p, int32_t p0, uint32_t p1, int32_t p2) {
  int32_t v0 = p0;
  uint32_t v1 = p1;
  int32_t v2 = p2;
  return lseek(v0, v1, v2);
}
static const component_type_t lseek_params[3] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t lseek_def = {
  "lseek",
  reinterpret_cast<void*>(&lseekFast),
  lseekSlow,
  COMPONENT_TYPE_U32,
  3,
  lseek_params,
  true
};

static void fstatSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  struct stat * v1 = reinterpret_cast<struct stat *>(g_component->arg_pointer(args, 1));
  int32_t rc = fstat(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t fstatFast(void* p, int32_t p0, uint64_t* p1) {
  int32_t v0 = p0;
  struct stat * v1 = reinterpret_cast<struct stat *>(p1);
  return fstat(v0, v1);
}
static const component_type_t fstat_params[2] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t fstat_def = {
  "fstat",
  reinterpret_cast<void*>(&fstatFast),
  fstatSlow,
  COMPONENT_TYPE_I32,
  2,
  fstat_params,
  true
};

static void fcntlSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  int32_t v1 = static_cast<int32_t>(g_component->arg_i32(args, 1));
  int32_t v2 = static_cast<int32_t>(g_component->arg_i32(args, 2));
  int32_t rc = fcntl(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t fcntlFast(void* p, int32_t p0, int32_t p1, int32_t p2) {
  int32_t v0 = p0;
  int32_t v1 = p1;
  int32_t v2 = p2;
  return fcntl(v0, v1, v2);
}
static const component_type_t fcntl_params[3] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t fcntl_def = {
  "fcntl",
  reinterpret_cast<void*>(&fcntlFast),
  fcntlSlow,
  COMPONENT_TYPE_I32,
  3,
  fcntl_params,
  true
};

static void ftruncateSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  uint32_t v1 = static_cast<uint32_t>(g_component->arg_u32(args, 1));
  int32_t rc = ftruncate(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t ftruncateFast(void* p, int32_t p0, uint32_t p1) {
  int32_t v0 = p0;
  uint32_t v1 = p1;
  return ftruncate(v0, v1);
}
static const component_type_t ftruncate_params[2] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_U32
};
static const component_fast_call_def_t ftruncate_def = {
  "ftruncate",
  reinterpret_cast<void*>(&ftruncateFast),
  ftruncateSlow,
  COMPONENT_TYPE_I32,
  2,
  ftruncate_params,
  true
};

static void mknodSlow(component_args_t* args) {
  size_t v0_len = 0;
  const char* v0 = g_component->arg_string(args, 0, &v0_len);
  int32_t v1 = static_cast<int32_t>(g_component->arg_i32(args, 1));
  int32_t v2 = static_cast<int32_t>(g_component->arg_i32(args, 2));
  int32_t rc = mknod(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t mknodFast(void* p, component_fast_string* const p0, int32_t p1, int32_t p2) {
  component_fast_string* const v0 = p0;
  int32_t v1 = p1;
  int32_t v2 = p2;
  return mknod(v0->data, v1, v2);
}
static const component_type_t mknod_params[3] = {
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t mknod_def = {
  "mknod",
  reinterpret_cast<void*>(&mknodFast),
  mknodSlow,
  COMPONENT_TYPE_I32,
  3,
  mknod_params,
  true
};

static void statSlow(component_args_t* args) {
  size_t v0_len = 0;
  const char* v0 = g_component->arg_string(args, 0, &v0_len);
  struct stat * v1 = reinterpret_cast<struct stat *>(g_component->arg_pointer(args, 1));
  int32_t rc = stat(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t statFast(void* p, component_fast_string* const p0, uint64_t* p1) {
  component_fast_string* const v0 = p0;
  struct stat * v1 = reinterpret_cast<struct stat *>(p1);
  return stat(v0->data, v1);
}
static const component_type_t stat_params[2] = {
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t stat_def = {
  "stat",
  reinterpret_cast<void*>(&statFast),
  statSlow,
  COMPONENT_TYPE_I32,
  2,
  stat_params,
  true
};

static void lstatSlow(component_args_t* args) {
  size_t v0_len = 0;
  const char* v0 = g_component->arg_string(args, 0, &v0_len);
  struct stat * v1 = reinterpret_cast<struct stat *>(g_component->arg_pointer(args, 1));
  int32_t rc = lstat(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t lstatFast(void* p, component_fast_string* const p0, uint64_t* p1) {
  component_fast_string* const v0 = p0;
  struct stat * v1 = reinterpret_cast<struct stat *>(p1);
  return lstat(v0->data, v1);
}
static const component_type_t lstat_params[2] = {
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t lstat_def = {
  "lstat",
  reinterpret_cast<void*>(&lstatFast),
  lstatSlow,
  COMPONENT_TYPE_I32,
  2,
  lstat_params,
  true
};

static void renameSlow(component_args_t* args) {
  size_t v0_len = 0;
  const char* v0 = g_component->arg_string(args, 0, &v0_len);
  size_t v1_len = 0;
  const char* v1 = g_component->arg_string(args, 1, &v1_len);
  int32_t rc = rename(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t renameFast(void* p, component_fast_string* const p0, component_fast_string* const p1) {
  component_fast_string* const v0 = p0;
  component_fast_string* const v1 = p1;
  return rename(v0->data, v1->data);
}
static const component_type_t rename_params[2] = {
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_STRING
};
static const component_fast_call_def_t rename_def = {
  "rename",
  reinterpret_cast<void*>(&renameFast),
  renameSlow,
  COMPONENT_TYPE_I32,
  2,
  rename_params,
  true
};

static void accessSlow(component_args_t* args) {
  size_t v0_len = 0;
  const char* v0 = g_component->arg_string(args, 0, &v0_len);
  int32_t v1 = static_cast<int32_t>(g_component->arg_i32(args, 1));
  int32_t rc = access(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t accessFast(void* p, component_fast_string* const p0, int32_t p1) {
  component_fast_string* const v0 = p0;
  int32_t v1 = p1;
  return access(v0->data, v1);
}
static const component_type_t access_params[2] = {
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t access_def = {
  "access",
  reinterpret_cast<void*>(&accessFast),
  accessSlow,
  COMPONENT_TYPE_I32,
  2,
  access_params,
  true
};

static void openSlow(component_args_t* args) {
  size_t v0_len = 0;
  const char* v0 = g_component->arg_string(args, 0, &v0_len);
  int32_t v1 = static_cast<int32_t>(g_component->arg_i32(args, 1));
  int32_t v2 = static_cast<int32_t>(g_component->arg_i32(args, 2));
  int32_t rc = open(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t openFast(void* p, component_fast_string* const p0, int32_t p1, int32_t p2) {
  component_fast_string* const v0 = p0;
  int32_t v1 = p1;
  int32_t v2 = p2;
  return open(v0->data, v1, v2);
}
static const component_type_t open_params[3] = {
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t open_def = {
  "open",
  reinterpret_cast<void*>(&openFast),
  openSlow,
  COMPONENT_TYPE_I32,
  3,
  open_params,
  true
};

static void unlinkSlow(component_args_t* args) {
  size_t v0_len = 0;
  const char* v0 = g_component->arg_string(args, 0, &v0_len);
  int32_t rc = unlink(v0);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t unlinkFast(void* p, component_fast_string* const p0) {
  component_fast_string* const v0 = p0;
  return unlink(v0->data);
}
static const component_type_t unlink_params[1] = {
  COMPONENT_TYPE_STRING
};
static const component_fast_call_def_t unlink_def = {
  "unlink",
  reinterpret_cast<void*>(&unlinkFast),
  unlinkSlow,
  COMPONENT_TYPE_I32,
  1,
  unlink_params,
  true
};

static void readdirSlow(component_args_t* args) {
  DIR* v0 = reinterpret_cast<DIR*>(g_component->arg_pointer(args, 0));
  dirent* rc = readdir(v0);
  g_component->return_pointer(args, (void*)(rc));
}

static void readdirFast(void* p, uint64_t* p0, uint64_t* p_ret) {
  DIR* v0 = reinterpret_cast<DIR*>(p0);
  dirent* r = readdir(v0);

  p_ret[0] = (uint64_t)r;
}
static const component_type_t readdir_params[2] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t readdir_def = {
  "readdir",
  reinterpret_cast<void*>(&readdirFast),
  readdirSlow,
  COMPONENT_TYPE_VOID,
  2,
  readdir_params,
  true
};

static void opendirSlow(component_args_t* args) {
  size_t v0_len = 0;
  const char* v0 = g_component->arg_string(args, 0, &v0_len);
  DIR* rc = opendir(v0);
  g_component->return_pointer(args, (void*)(rc));
}

static void opendirFast(void* p, component_fast_string* const p0, uint64_t* p_ret) {
  component_fast_string* const v0 = p0;
  DIR* r = opendir(v0->data);

  p_ret[0] = (uint64_t)r;
}
static const component_type_t opendir_params[2] = {
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t opendir_def = {
  "opendir",
  reinterpret_cast<void*>(&opendirFast),
  opendirSlow,
  COMPONENT_TYPE_VOID,
  2,
  opendir_params,
  true
};

static void fstatatSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  size_t v1_len = 0;
  const char* v1 = g_component->arg_string(args, 1, &v1_len);
  struct stat * v2 = reinterpret_cast<struct stat *>(g_component->arg_pointer(args, 2));
  int32_t v3 = static_cast<int32_t>(g_component->arg_i32(args, 3));
  int32_t rc = fstatat(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t fstatatFast(void* p, int32_t p0, component_fast_string* const p1, uint64_t* p2, int32_t p3) {
  int32_t v0 = p0;
  component_fast_string* const v1 = p1;
  struct stat * v2 = reinterpret_cast<struct stat *>(p2);
  int32_t v3 = p3;
  return fstatat(v0, v1->data, v2, v3);
}
static const component_type_t fstatat_params[4] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_BUFFER,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t fstatat_def = {
  "fstatat",
  reinterpret_cast<void*>(&fstatatFast),
  fstatatSlow,
  COMPONENT_TYPE_I32,
  4,
  fstatat_params,
  true
};

static void mkdirSlow(component_args_t* args) {
  size_t v0_len = 0;
  const char* v0 = g_component->arg_string(args, 0, &v0_len);
  uint32_t v1 = static_cast<uint32_t>(g_component->arg_u32(args, 1));
  int32_t rc = mkdir(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t mkdirFast(void* p, component_fast_string* const p0, uint32_t p1) {
  component_fast_string* const v0 = p0;
  uint32_t v1 = p1;
  return mkdir(v0->data, v1);
}
static const component_type_t mkdir_params[2] = {
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_U32
};
static const component_fast_call_def_t mkdir_def = {
  "mkdir",
  reinterpret_cast<void*>(&mkdirFast),
  mkdirSlow,
  COMPONENT_TYPE_I32,
  2,
  mkdir_params,
  true
};

static void rmdirSlow(component_args_t* args) {
  size_t v0_len = 0;
  const char* v0 = g_component->arg_string(args, 0, &v0_len);
  int32_t rc = rmdir(v0);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t rmdirFast(void* p, component_fast_string* const p0) {
  component_fast_string* const v0 = p0;
  return rmdir(v0->data);
}
static const component_type_t rmdir_params[1] = {
  COMPONENT_TYPE_STRING
};
static const component_fast_call_def_t rmdir_def = {
  "rmdir",
  reinterpret_cast<void*>(&rmdirFast),
  rmdirSlow,
  COMPONENT_TYPE_I32,
  1,
  rmdir_params,
  true
};

static void closedirSlow(component_args_t* args) {
  DIR* v0 = reinterpret_cast<DIR*>(g_component->arg_pointer(args, 0));
  int32_t rc = closedir(v0);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t closedirFast(void* p, uint64_t* p0) {
  DIR* v0 = reinterpret_cast<DIR*>(p0);
  return closedir(v0);
}
static const component_type_t closedir_params[1] = {
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t closedir_def = {
  "closedir",
  reinterpret_cast<void*>(&closedirFast),
  closedirSlow,
  COMPONENT_TYPE_I32,
  1,
  closedir_params,
  true
};

static void chdirSlow(component_args_t* args) {
  size_t v0_len = 0;
  const char* v0 = g_component->arg_string(args, 0, &v0_len);
  int32_t rc = chdir(v0);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t chdirFast(void* p, component_fast_string* const p0) {
  component_fast_string* const v0 = p0;
  return chdir(v0->data);
}
static const component_type_t chdir_params[1] = {
  COMPONENT_TYPE_STRING
};
static const component_fast_call_def_t chdir_def = {
  "chdir",
  reinterpret_cast<void*>(&chdirFast),
  chdirSlow,
  COMPONENT_TYPE_I32,
  1,
  chdir_params,
  true
};

static void fchdirSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  int32_t rc = fchdir(v0);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t fchdirFast(void* p, int32_t p0) {
  int32_t v0 = p0;
  return fchdir(v0);
}
static const component_type_t fchdir_params[1] = {
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t fchdir_def = {
  "fchdir",
  reinterpret_cast<void*>(&fchdirFast),
  fchdirSlow,
  COMPONENT_TYPE_I32,
  1,
  fchdir_params,
  true
};

static void mprotectSlow(component_args_t* args) {
  void* v0 = reinterpret_cast<void*>(g_component->arg_pointer(args, 0));
  uint32_t v1 = static_cast<uint32_t>(g_component->arg_u32(args, 1));
  int32_t v2 = static_cast<int32_t>(g_component->arg_i32(args, 2));
  int32_t rc = mprotect(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t mprotectFast(void* p, uint64_t* p0, uint32_t p1, int32_t p2) {
  void* v0 = reinterpret_cast<void*>(p0);
  uint32_t v1 = p1;
  int32_t v2 = p2;
  return mprotect(v0, v1, v2);
}
static const component_type_t mprotect_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t mprotect_def = {
  "mprotect",
  reinterpret_cast<void*>(&mprotectFast),
  mprotectSlow,
  COMPONENT_TYPE_I32,
  3,
  mprotect_params,
  true
};

static void memcpySlow(component_args_t* args) {
  void* v0 = reinterpret_cast<void*>(g_component->arg_pointer(args, 0));
  void* v1 = reinterpret_cast<void*>(g_component->arg_pointer(args, 1));
  uint32_t v2 = static_cast<uint32_t>(g_component->arg_u32(args, 2));
  void* rc = memcpy(v0, v1, v2);
  g_component->return_pointer(args, (void*)(rc));
}

static void memcpyFast(void* p, uint64_t* p0, uint64_t* p1, uint32_t p2, uint64_t* p_ret) {
  void* v0 = reinterpret_cast<void*>(p0);
  void* v1 = reinterpret_cast<void*>(p1);
  uint32_t v2 = p2;
  void* r = memcpy(v0, v1, v2);

  p_ret[0] = (uint64_t)r;
}
static const component_type_t memcpy_params[4] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t memcpy_def = {
  "memcpy",
  reinterpret_cast<void*>(&memcpyFast),
  memcpySlow,
  COMPONENT_TYPE_VOID,
  4,
  memcpy_params,
  true
};

static void memsetSlow(component_args_t* args) {
  void* v0 = reinterpret_cast<void*>(g_component->arg_pointer(args, 0));
  int32_t v1 = static_cast<int32_t>(g_component->arg_i32(args, 1));
  uint32_t v2 = static_cast<uint32_t>(g_component->arg_u32(args, 2));
  void* rc = memset(v0, v1, v2);
  g_component->return_pointer(args, (void*)(rc));
}

static void memsetFast(void* p, uint64_t* p0, int32_t p1, uint32_t p2, uint64_t* p_ret) {
  void* v0 = reinterpret_cast<void*>(p0);
  int32_t v1 = p1;
  uint32_t v2 = p2;
  void* r = memset(v0, v1, v2);

  p_ret[0] = (uint64_t)r;
}
static const component_type_t memset_params[4] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t memset_def = {
  "memset",
  reinterpret_cast<void*>(&memsetFast),
  memsetSlow,
  COMPONENT_TYPE_VOID,
  4,
  memset_params,
  true
};

static void memmoveSlow(component_args_t* args) {
  void* v0 = reinterpret_cast<void*>(g_component->arg_pointer(args, 0));
  void* v1 = reinterpret_cast<void*>(g_component->arg_pointer(args, 1));
  uint32_t v2 = static_cast<uint32_t>(g_component->arg_u32(args, 2));
  void* rc = memmove(v0, v1, v2);
  g_component->return_pointer(args, (void*)(rc));
}

static void memmoveFast(void* p, uint64_t* p0, uint64_t* p1, uint32_t p2, uint64_t* p_ret) {
  void* v0 = reinterpret_cast<void*>(p0);
  void* v1 = reinterpret_cast<void*>(p1);
  uint32_t v2 = p2;
  void* r = memmove(v0, v1, v2);

  p_ret[0] = (uint64_t)r;
}
static const component_type_t memmove_params[4] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t memmove_def = {
  "memmove",
  reinterpret_cast<void*>(&memmoveFast),
  memmoveSlow,
  COMPONENT_TYPE_VOID,
  4,
  memmove_params,
  true
};

static void shm_openSlow(component_args_t* args) {
  size_t v0_len = 0;
  const char* v0 = g_component->arg_string(args, 0, &v0_len);
  int32_t v1 = static_cast<int32_t>(g_component->arg_i32(args, 1));
  int32_t v2 = static_cast<int32_t>(g_component->arg_i32(args, 2));
  int32_t rc = shm_open(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t shm_openFast(void* p, component_fast_string* const p0, int32_t p1, int32_t p2) {
  component_fast_string* const v0 = p0;
  int32_t v1 = p1;
  int32_t v2 = p2;
  return shm_open(v0->data, v1, v2);
}
static const component_type_t shm_open_params[3] = {
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t shm_open_def = {
  "shm_open",
  reinterpret_cast<void*>(&shm_openFast),
  shm_openSlow,
  COMPONENT_TYPE_I32,
  3,
  shm_open_params,
  true
};

static void shm_unlinkSlow(component_args_t* args) {
  size_t v0_len = 0;
  const char* v0 = g_component->arg_string(args, 0, &v0_len);
  int32_t rc = shm_unlink(v0);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t shm_unlinkFast(void* p, component_fast_string* const p0) {
  component_fast_string* const v0 = p0;
  return shm_unlink(v0->data);
}
static const component_type_t shm_unlink_params[1] = {
  COMPONENT_TYPE_STRING
};
static const component_fast_call_def_t shm_unlink_def = {
  "shm_unlink",
  reinterpret_cast<void*>(&shm_unlinkFast),
  shm_unlinkSlow,
  COMPONENT_TYPE_I32,
  1,
  shm_unlink_params,
  true
};

static void mmapSlow(component_args_t* args) {
  void* v0 = reinterpret_cast<void*>(g_component->arg_pointer(args, 0));
  uint32_t v1 = static_cast<uint32_t>(g_component->arg_u32(args, 1));
  int32_t v2 = static_cast<int32_t>(g_component->arg_i32(args, 2));
  int32_t v3 = static_cast<int32_t>(g_component->arg_i32(args, 3));
  int32_t v4 = static_cast<int32_t>(g_component->arg_i32(args, 4));
  uint32_t v5 = static_cast<uint32_t>(g_component->arg_u32(args, 5));
  void* rc = mmap(v0, v1, v2, v3, v4, v5);
  g_component->return_pointer(args, (void*)(rc));
}

static void mmapFast(void* p, uint64_t* p0, uint32_t p1, int32_t p2, int32_t p3, int32_t p4, uint32_t p5, uint64_t* p_ret) {
  void* v0 = reinterpret_cast<void*>(p0);
  uint32_t v1 = p1;
  int32_t v2 = p2;
  int32_t v3 = p3;
  int32_t v4 = p4;
  uint32_t v5 = p5;
  void* r = mmap(v0, v1, v2, v3, v4, v5);

  p_ret[0] = (uint64_t)r;
}
static const component_type_t mmap_params[7] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t mmap_def = {
  "mmap",
  reinterpret_cast<void*>(&mmapFast),
  mmapSlow,
  COMPONENT_TYPE_VOID,
  7,
  mmap_params,
  true
};

static void munmapSlow(component_args_t* args) {
  void* v0 = reinterpret_cast<void*>(g_component->arg_pointer(args, 0));
  uint32_t v1 = static_cast<uint32_t>(g_component->arg_u32(args, 1));
  int32_t rc = munmap(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t munmapFast(void* p, uint64_t* p0, uint32_t p1) {
  void* v0 = reinterpret_cast<void*>(p0);
  uint32_t v1 = p1;
  return munmap(v0, v1);
}
static const component_type_t munmap_params[2] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32
};
static const component_fast_call_def_t munmap_def = {
  "munmap",
  reinterpret_cast<void*>(&munmapFast),
  munmapSlow,
  COMPONENT_TYPE_I32,
  2,
  munmap_params,
  true
};

static void msyncSlow(component_args_t* args) {
  void* v0 = reinterpret_cast<void*>(g_component->arg_pointer(args, 0));
  uint32_t v1 = static_cast<uint32_t>(g_component->arg_u32(args, 1));
  int32_t v2 = static_cast<int32_t>(g_component->arg_i32(args, 2));
  int32_t rc = msync(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t msyncFast(void* p, uint64_t* p0, uint32_t p1, int32_t p2) {
  void* v0 = reinterpret_cast<void*>(p0);
  uint32_t v1 = p1;
  int32_t v2 = p2;
  return msync(v0, v1, v2);
}
static const component_type_t msync_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t msync_def = {
  "msync",
  reinterpret_cast<void*>(&msyncFast),
  msyncSlow,
  COMPONENT_TYPE_I32,
  3,
  msync_params,
  true
};

static void mallocSlow(component_args_t* args) {
  uint32_t v0 = static_cast<uint32_t>(g_component->arg_u32(args, 0));
  void* rc = malloc(v0);
  g_component->return_pointer(args, (void*)(rc));
}

static void mallocFast(void* p, uint32_t p0, uint64_t* p_ret) {
  uint32_t v0 = p0;
  void* r = malloc(v0);

  p_ret[0] = (uint64_t)r;
}
static const component_type_t malloc_params[2] = {
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t malloc_def = {
  "malloc",
  reinterpret_cast<void*>(&mallocFast),
  mallocSlow,
  COMPONENT_TYPE_VOID,
  2,
  malloc_params,
  true
};

static void callocSlow(component_args_t* args) {
  uint32_t v0 = static_cast<uint32_t>(g_component->arg_u32(args, 0));
  uint32_t v1 = static_cast<uint32_t>(g_component->arg_u32(args, 1));
  void* rc = calloc(v0, v1);
  g_component->return_pointer(args, (void*)(rc));
}

static void callocFast(void* p, uint32_t p0, uint32_t p1, uint64_t* p_ret) {
  uint32_t v0 = p0;
  uint32_t v1 = p1;
  void* r = calloc(v0, v1);

  p_ret[0] = (uint64_t)r;
}
static const component_type_t calloc_params[3] = {
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t calloc_def = {
  "calloc",
  reinterpret_cast<void*>(&callocFast),
  callocSlow,
  COMPONENT_TYPE_VOID,
  3,
  calloc_params,
  true
};

static void reallocSlow(component_args_t* args) {
  void* v0 = reinterpret_cast<void*>(g_component->arg_pointer(args, 0));
  uint32_t v1 = static_cast<uint32_t>(g_component->arg_u32(args, 1));
  void* rc = realloc(v0, v1);
  g_component->return_pointer(args, (void*)(rc));
}

static void reallocFast(void* p, uint64_t* p0, uint32_t p1, uint64_t* p_ret) {
  void* v0 = reinterpret_cast<void*>(p0);
  uint32_t v1 = p1;
  void* r = realloc(v0, v1);

  p_ret[0] = (uint64_t)r;
}
static const component_type_t realloc_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t realloc_def = {
  "realloc",
  reinterpret_cast<void*>(&reallocFast),
  reallocSlow,
  COMPONENT_TYPE_VOID,
  3,
  realloc_params,
  true
};

static void aligned_allocSlow(component_args_t* args) {
  uint32_t v0 = static_cast<uint32_t>(g_component->arg_u32(args, 0));
  uint32_t v1 = static_cast<uint32_t>(g_component->arg_u32(args, 1));
  void* rc = aligned_alloc(v0, v1);
  g_component->return_pointer(args, (void*)(rc));
}

static void aligned_allocFast(void* p, uint32_t p0, uint32_t p1, uint64_t* p_ret) {
  uint32_t v0 = p0;
  uint32_t v1 = p1;
  void* r = aligned_alloc(v0, v1);

  p_ret[0] = (uint64_t)r;
}
static const component_type_t aligned_alloc_params[3] = {
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t aligned_alloc_def = {
  "aligned_alloc",
  reinterpret_cast<void*>(&aligned_allocFast),
  aligned_allocSlow,
  COMPONENT_TYPE_VOID,
  3,
  aligned_alloc_params,
  true
};

static void freeSlow(component_args_t* args) {
  void* v0 = reinterpret_cast<void*>(g_component->arg_pointer(args, 0));
  free(v0);
  g_component->return_void(args);
}

static void freeFast(void* p, uint64_t* p0) {
  void* v0 = reinterpret_cast<void*>(p0);
  free(v0);
}
static const component_type_t free_params[1] = {
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t free_def = {
  "free",
  reinterpret_cast<void*>(&freeFast),
  freeSlow,
  COMPONENT_TYPE_VOID,
  1,
  free_params,
  true
};

static void getenvSlow(component_args_t* args) {
  size_t v0_len = 0;
  const char* v0 = g_component->arg_string(args, 0, &v0_len);
  char* rc = getenv(v0);
  g_component->return_pointer(args, (void*)(rc));
}

static void getenvFast(void* p, component_fast_string* const p0, uint64_t* p_ret) {
  component_fast_string* const v0 = p0;
  char* r = getenv(v0->data);

  p_ret[0] = (uint64_t)r;
}
static const component_type_t getenv_params[2] = {
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t getenv_def = {
  "getenv",
  reinterpret_cast<void*>(&getenvFast),
  getenvSlow,
  COMPONENT_TYPE_VOID,
  2,
  getenv_params,
  true
};

static void setenvSlow(component_args_t* args) {
  size_t v0_len = 0;
  const char* v0 = g_component->arg_string(args, 0, &v0_len);
  size_t v1_len = 0;
  const char* v1 = g_component->arg_string(args, 1, &v1_len);
  int32_t v2 = static_cast<int32_t>(g_component->arg_i32(args, 2));
  int32_t rc = setenv(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t setenvFast(void* p, component_fast_string* const p0, component_fast_string* const p1, int32_t p2) {
  component_fast_string* const v0 = p0;
  component_fast_string* const v1 = p1;
  int32_t v2 = p2;
  return setenv(v0->data, v1->data, v2);
}
static const component_type_t setenv_params[3] = {
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t setenv_def = {
  "setenv",
  reinterpret_cast<void*>(&setenvFast),
  setenvSlow,
  COMPONENT_TYPE_I32,
  3,
  setenv_params,
  true
};

static void getpidSlow(component_args_t* args) {

  int32_t rc = getpid();
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t getpidFast(void* p) {

  return getpid();
}
static const component_fast_call_def_t getpid_def = {
  "getpid",
  reinterpret_cast<void*>(&getpidFast),
  getpidSlow,
  COMPONENT_TYPE_I32,
  0,
  nullptr,
  true
};

static void getppidSlow(component_args_t* args) {

  int32_t rc = getppid();
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t getppidFast(void* p) {

  return getppid();
}
static const component_fast_call_def_t getppid_def = {
  "getppid",
  reinterpret_cast<void*>(&getppidFast),
  getppidSlow,
  COMPONENT_TYPE_I32,
  0,
  nullptr,
  true
};

static void killSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  int32_t v1 = static_cast<int32_t>(g_component->arg_i32(args, 1));
  int32_t rc = kill(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t killFast(void* p, int32_t p0, int32_t p1) {
  int32_t v0 = p0;
  int32_t v1 = p1;
  return kill(v0, v1);
}
static const component_type_t kill_params[2] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t kill_def = {
  "kill",
  reinterpret_cast<void*>(&killFast),
  killSlow,
  COMPONENT_TYPE_I32,
  2,
  kill_params,
  true
};

static void waitpidSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  int* v1 = reinterpret_cast<int*>(g_component->arg_pointer(args, 1));
  int32_t v2 = static_cast<int32_t>(g_component->arg_i32(args, 2));
  int32_t rc = waitpid(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t waitpidFast(void* p, int32_t p0, uint64_t* p1, int32_t p2) {
  int32_t v0 = p0;
  int* v1 = reinterpret_cast<int*>(p1);
  int32_t v2 = p2;
  return waitpid(v0, v1, v2);
}
static const component_type_t waitpid_params[3] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_BUFFER,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t waitpid_def = {
  "waitpid",
  reinterpret_cast<void*>(&waitpidFast),
  waitpidSlow,
  COMPONENT_TYPE_I32,
  3,
  waitpid_params,
  true
};

static void exitSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  exit(v0);
  g_component->return_void(args);
}

static void exitFast(void* p, int32_t p0) {
  int32_t v0 = p0;
  exit(v0);
}
static const component_type_t exit_params[1] = {
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t exit_def = {
  "exit",
  reinterpret_cast<void*>(&exitFast),
  exitSlow,
  COMPONENT_TYPE_VOID,
  1,
  exit_params,
  true
};

static void usleepSlow(component_args_t* args) {
  uint32_t v0 = static_cast<uint32_t>(g_component->arg_u32(args, 0));
  int32_t rc = usleep(v0);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t usleepFast(void* p, uint32_t p0) {
  uint32_t v0 = p0;
  return usleep(v0);
}
static const component_type_t usleep_params[1] = {
  COMPONENT_TYPE_U32
};
static const component_fast_call_def_t usleep_def = {
  "usleep",
  reinterpret_cast<void*>(&usleepFast),
  usleepSlow,
  COMPONENT_TYPE_I32,
  1,
  usleep_params,
  true
};

static void sleepSlow(component_args_t* args) {
  uint32_t v0 = static_cast<uint32_t>(g_component->arg_u32(args, 0));
  uint32_t rc = sleep(v0);
  g_component->return_u32(args, static_cast<uint32_t>(rc));
}

static uint32_t sleepFast(void* p, uint32_t p0) {
  uint32_t v0 = p0;
  return sleep(v0);
}
static const component_type_t sleep_params[1] = {
  COMPONENT_TYPE_U32
};
static const component_fast_call_def_t sleep_def = {
  "sleep",
  reinterpret_cast<void*>(&sleepFast),
  sleepSlow,
  COMPONENT_TYPE_U32,
  1,
  sleep_params,
  true
};

static void forkSlow(component_args_t* args) {

  int32_t rc = fork();
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t forkFast(void* p) {

  return fork();
}
static const component_fast_call_def_t fork_def = {
  "fork",
  reinterpret_cast<void*>(&forkFast),
  forkSlow,
  COMPONENT_TYPE_I32,
  0,
  nullptr,
  true
};

static void getrusageSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  struct rusage* v1 = reinterpret_cast<struct rusage*>(g_component->arg_pointer(args, 1));
  int32_t rc = getrusage(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t getrusageFast(void* p, int32_t p0, uint64_t* p1) {
  int32_t v0 = p0;
  struct rusage* v1 = reinterpret_cast<struct rusage*>(p1);
  return getrusage(v0, v1);
}
static const component_type_t getrusage_params[2] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t getrusage_def = {
  "getrusage",
  reinterpret_cast<void*>(&getrusageFast),
  getrusageSlow,
  COMPONENT_TYPE_I32,
  2,
  getrusage_params,
  true
};

static void clock_gettimeSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  struct timespec* v1 = reinterpret_cast<struct timespec*>(g_component->arg_pointer(args, 1));
  int32_t rc = clock_gettime(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t clock_gettimeFast(void* p, int32_t p0, uint64_t* p1) {
  int32_t v0 = p0;
  struct timespec* v1 = reinterpret_cast<struct timespec*>(p1);
  return clock_gettime(v0, v1);
}
static const component_type_t clock_gettime_params[2] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t clock_gettime_def = {
  "clock_gettime",
  reinterpret_cast<void*>(&clock_gettimeFast),
  clock_gettimeSlow,
  COMPONENT_TYPE_I32,
  2,
  clock_gettime_params,
  true
};

#ifdef __linux__

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif


static int init_platform_linux(component_env_t* env, component_module_t* target, const component_api_t* component) {
  g_component = component;
  component_module_t* mod = component->create_module(env, "platform_linux");
  component->set_fast_method(mod, &dlopen_def);
  component->set_fast_method(mod, &dlsym_def);
  component->set_fast_method(mod, &dlclose_def);
  component->set_fast_method(mod, &dlerror_def);
  component->set_fast_method(mod, &read_def);
  component->set_fast_method(mod, &read2_def);
  component->set_fast_method(mod, &write_def);
  component->set_fast_method(mod, &write2_def);
  component->set_fast_method(mod, &write_string_def);
  component->set_fast_method(mod, &putchar_def);
  component->set_fast_method(mod, &getchar_def);
  component->set_fast_method(mod, &close_def);
  component->set_fast_method(mod, &readlink_def);
  component->set_fast_method(mod, &readlink2_def);
  component->set_fast_method(mod, &pread_def);
  component->set_fast_method(mod, &lseek_def);
  component->set_fast_method(mod, &fstat_def);
  component->set_fast_method(mod, &fcntl_def);
  component->set_fast_method(mod, &ftruncate_def);
  component->set_fast_method(mod, &mknod_def);
  component->set_fast_method(mod, &stat_def);
  component->set_fast_method(mod, &lstat_def);
  component->set_fast_method(mod, &rename_def);
  component->set_fast_method(mod, &access_def);
  component->set_fast_method(mod, &open_def);
  component->set_fast_method(mod, &unlink_def);
  component->set_fast_method(mod, &readdir_def);
  component->set_fast_method(mod, &opendir_def);
  component->set_fast_method(mod, &fstatat_def);
  component->set_fast_method(mod, &mkdir_def);
  component->set_fast_method(mod, &rmdir_def);
  component->set_fast_method(mod, &closedir_def);
  component->set_fast_method(mod, &chdir_def);
  component->set_fast_method(mod, &fchdir_def);
  component->set_fast_method(mod, &mprotect_def);
  component->set_fast_method(mod, &memcpy_def);
  component->set_fast_method(mod, &memset_def);
  component->set_fast_method(mod, &memmove_def);
  component->set_fast_method(mod, &shm_open_def);
  component->set_fast_method(mod, &shm_unlink_def);
  component->set_fast_method(mod, &mmap_def);
  component->set_fast_method(mod, &munmap_def);
  component->set_fast_method(mod, &msync_def);
  component->set_fast_method(mod, &malloc_def);
  component->set_fast_method(mod, &calloc_def);
  component->set_fast_method(mod, &realloc_def);
  component->set_fast_method(mod, &aligned_alloc_def);
  component->set_fast_method(mod, &free_def);
  component->set_fast_method(mod, &getenv_def);
  component->set_fast_method(mod, &setenv_def);
  component->set_fast_method(mod, &getpid_def);
  component->set_fast_method(mod, &getppid_def);
  component->set_fast_method(mod, &kill_def);
  component->set_fast_method(mod, &waitpid_def);
  component->set_fast_method(mod, &exit_def);
  component->set_fast_method(mod, &usleep_def);
  component->set_fast_method(mod, &sleep_def);
  component->set_fast_method(mod, &fork_def);
  component->set_fast_method(mod, &getrusage_def);
  component->set_fast_method(mod, &clock_gettime_def);

#ifdef __linux__

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif
  component->set_constant_i32(mod, "S_IFBLK", (int32_t)(S_IFBLK));
  component->set_constant_i32(mod, "S_IFCHR", (int32_t)(S_IFCHR));
  component->set_constant_i32(mod, "S_IFIFO", (int32_t)(S_IFIFO));
  component->set_constant_i32(mod, "S_IRUSR", (int32_t)(S_IRUSR));
  component->set_constant_i32(mod, "S_IWUSR", (int32_t)(S_IWUSR));
  component->set_constant_i32(mod, "S_IRGRP", (int32_t)(S_IRGRP));
  component->set_constant_i32(mod, "S_IWGRP", (int32_t)(S_IWGRP));
  component->set_constant_i32(mod, "S_IROTH", (int32_t)(S_IROTH));
  component->set_constant_i32(mod, "S_IWOTH", (int32_t)(S_IWOTH));
  component->set_constant_i32(mod, "O_RDONLY", (int32_t)(O_RDONLY));
  component->set_constant_i32(mod, "O_WRONLY", (int32_t)(O_WRONLY));
  component->set_constant_i32(mod, "O_CREAT", (int32_t)(O_CREAT));
  component->set_constant_i32(mod, "S_IXOTH", (int32_t)(S_IXOTH));
  component->set_constant_i32(mod, "S_IXUSR", (int32_t)(S_IXUSR));
  component->set_constant_i32(mod, "S_IXGRP", (int32_t)(S_IXGRP));
  component->set_constant_i32(mod, "S_IRWXU", (int32_t)(S_IRWXU));
  component->set_constant_i32(mod, "S_IRWXG", (int32_t)(S_IRWXG));
  component->set_constant_i32(mod, "O_TRUNC", (int32_t)(O_TRUNC));
  component->set_constant_i64(mod, "STDIN", static_cast<int64_t>(0));
  component->set_constant_i64(mod, "STDOUT", static_cast<int64_t>(1));
  component->set_constant_i64(mod, "STDERR", static_cast<int64_t>(2));
  component->set_constant_i32(mod, "O_CLOEXEC", (int32_t)(O_CLOEXEC));
  component->set_constant_i32(mod, "RUSAGE_SELF", (int32_t)(RUSAGE_SELF));
  component->set_constant_i32(mod, "SEEK_SET", (int32_t)(SEEK_SET));
  component->set_constant_i32(mod, "SEEK_CUR", (int32_t)(SEEK_CUR));
  component->set_constant_i32(mod, "SEEK_END", (int32_t)(SEEK_END));
  component->set_constant_i32(mod, "S_IRWXO", (int32_t)(S_IRWXO));
  component->set_constant_i32(mod, "F_OK", (int32_t)(F_OK));
  component->set_constant_i32(mod, "S_IFMT", (int32_t)(S_IFMT));
  component->set_constant_i32(mod, "S_IFDIR", (int32_t)(S_IFDIR));
  component->set_constant_i32(mod, "S_IFREG", (int32_t)(S_IFREG));
  component->set_constant_u32(mod, "NAME_MAX", (uint32_t)(NAME_MAX));
  component->set_constant_i32(mod, "O_RDWR", (int32_t)(O_RDWR));
  component->set_constant_i32(mod, "O_SYNC", (int32_t)(O_SYNC));
  component->set_constant_i32(mod, "O_DIRECTORY", (int32_t)(O_DIRECTORY));
  component->set_constant_i32(mod, "F_SETFL", (int32_t)(F_SETFL));
  component->set_constant_i32(mod, "O_NONBLOCK", (int32_t)(O_NONBLOCK));
  component->set_constant_i32(mod, "EAGAIN", (int32_t)(EAGAIN));
  component->set_constant_i32(mod, "WNOHANG", (int32_t)(WNOHANG));
  component->set_constant_i32(mod, "SIGTERM", (int32_t)(SIGTERM));
  component->set_constant_i32(mod, "SIGHUP", (int32_t)(SIGHUP));
  component->set_constant_i32(mod, "SIGUSR1", (int32_t)(SIGUSR1));
  component->set_constant_i32(mod, "MAP_SHARED", (int32_t)(MAP_SHARED));
  component->set_constant_i32(mod, "MAP_ANONYMOUS", (int32_t)(MAP_ANONYMOUS));
  component->set_constant_i32(mod, "MAP_PRIVATE", (int32_t)(MAP_PRIVATE));
  component->set_constant_i32(mod, "MS_ASYNC", (int32_t)(MS_ASYNC));
  component->set_constant_i32(mod, "MS_SYNC", (int32_t)(MS_SYNC));
  component->set_constant_i32(mod, "MS_INVALIDATE", (int32_t)(MS_INVALIDATE));
  component->set_constant_i32(mod, "_SC_CLK_TCK", (int32_t)(_SC_CLK_TCK));
  component->set_constant_i32(mod, "F_GETFL", (int32_t)(F_GETFL));
  component->set_constant_i32(mod, "RTLD_NOW", (int32_t)(RTLD_NOW));
  component->set_constant_i32(mod, "RTLD_LAZY", (int32_t)(RTLD_LAZY));
  component->set_constant_i32(mod, "RTLD_GLOBAL", (int32_t)(RTLD_GLOBAL));
  component->set_constant_i32(mod, "RTLD_LOCAL", (int32_t)(RTLD_LOCAL));
  component->set_constant_i32(mod, "RTLD_NODELETE", (int32_t)(RTLD_NODELETE));
  component->set_constant_i32(mod, "RTLD_NOLOAD", (int32_t)(RTLD_NOLOAD));
  component->set_constant_u64(mod, "RTLD_DEFAULT", (uint64_t)(RTLD_DEFAULT));
  component->set_constant_u64(mod, "RTLD_NEXT", (uint64_t)(RTLD_NEXT));
  component->set_constant_i32(mod, "PROT_READ", (int32_t)(PROT_READ));
  component->set_constant_i32(mod, "PROT_WRITE", (int32_t)(PROT_WRITE));
  component->set_constant_i32(mod, "PROT_EXEC", (int32_t)(PROT_EXEC));
  component->set_constant_i32(mod, "_SC_PAGESIZE", (int32_t)(_SC_PAGESIZE));
  component->set_constant_i32(mod, "DT_BLK", (int32_t)(DT_BLK));
  component->set_constant_i32(mod, "DT_CHR", (int32_t)(DT_CHR));
  component->set_constant_i32(mod, "DT_DIR", (int32_t)(DT_DIR));
  component->set_constant_i32(mod, "DT_FIFO", (int32_t)(DT_FIFO));
  component->set_constant_i32(mod, "DT_LNK", (int32_t)(DT_LNK));
  component->set_constant_i32(mod, "DT_REG", (int32_t)(DT_REG));
  component->set_constant_i32(mod, "DT_SOCK", (int32_t)(DT_SOCK));
  component->set_constant_i32(mod, "DT_UNKNOWN", (int32_t)(DT_UNKNOWN));
  component->set_constant_i64(mod, "CLOCK_REALTIME", static_cast<int64_t>(0));
  component->set_constant_i64(mod, "CLOCK_MONOTONIC", static_cast<int64_t>(1));

#ifdef __linux__

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif



#ifdef __MACH__
  component->set_constant_u32(mod, "struct_clock_t_size", static_cast<uint32_t>(sizeof(clock_t)));
  component->set_constant_u32(mod, "struct_struct stat_size", static_cast<uint32_t>(sizeof(struct stat)));
  component->set_constant_u32(mod, "struct_struct timespec_size", static_cast<uint32_t>(sizeof(struct timespec)));
  component->set_constant_u32(mod, "struct_struct rusage_size", static_cast<uint32_t>(sizeof(struct rusage)));
  component->set_constant_u32(mod, "struct_dev_t_size", static_cast<uint32_t>(sizeof(dev_t)));
  component->set_constant_u32(mod, "struct_ino_t_size", static_cast<uint32_t>(sizeof(ino_t)));
  component->set_constant_u32(mod, "struct_mode_t_size", static_cast<uint32_t>(sizeof(mode_t)));
  component->set_constant_u32(mod, "struct_nlink_t_size", static_cast<uint32_t>(sizeof(nlink_t)));
  component->set_constant_u32(mod, "struct_uid_t_size", static_cast<uint32_t>(sizeof(uid_t)));
  component->set_constant_u32(mod, "struct_gid_t_size", static_cast<uint32_t>(sizeof(gid_t)));
  component->set_constant_u32(mod, "struct_off_t_size", static_cast<uint32_t>(sizeof(off_t)));
  component->set_constant_u32(mod, "struct_blksize_t_size", static_cast<uint32_t>(sizeof(blksize_t)));
  component->set_constant_u32(mod, "struct_blkcnt_t_size", static_cast<uint32_t>(sizeof(blkcnt_t)));

#endif
#ifdef __linux__
  component->set_constant_u32(mod, "struct_clock_t_size", static_cast<uint32_t>(sizeof(clock_t)));
  component->set_constant_u32(mod, "struct_struct stat_size", static_cast<uint32_t>(sizeof(struct stat)));
  component->set_constant_u32(mod, "struct_struct timespec_size", static_cast<uint32_t>(sizeof(struct timespec)));
  component->set_constant_u32(mod, "struct_struct rusage_size", static_cast<uint32_t>(sizeof(struct rusage)));
  component->set_constant_u32(mod, "struct_dev_t_size", static_cast<uint32_t>(sizeof(dev_t)));
  component->set_constant_u32(mod, "struct_ino_t_size", static_cast<uint32_t>(sizeof(ino_t)));
  component->set_constant_u32(mod, "struct_mode_t_size", static_cast<uint32_t>(sizeof(mode_t)));
  component->set_constant_u32(mod, "struct_nlink_t_size", static_cast<uint32_t>(sizeof(nlink_t)));
  component->set_constant_u32(mod, "struct_uid_t_size", static_cast<uint32_t>(sizeof(uid_t)));
  component->set_constant_u32(mod, "struct_gid_t_size", static_cast<uint32_t>(sizeof(gid_t)));
  component->set_constant_u32(mod, "struct_off_t_size", static_cast<uint32_t>(sizeof(off_t)));
  component->set_constant_u32(mod, "struct_blksize_t_size", static_cast<uint32_t>(sizeof(blksize_t)));
  component->set_constant_u32(mod, "struct_blkcnt_t_size", static_cast<uint32_t>(sizeof(blkcnt_t)));

#endif
#ifdef _WIN64
  component->set_constant_u32(mod, "struct_clock_t_size", static_cast<uint32_t>(sizeof(clock_t)));
  component->set_constant_u32(mod, "struct_struct stat_size", static_cast<uint32_t>(sizeof(struct stat)));
  component->set_constant_u32(mod, "struct_struct timespec_size", static_cast<uint32_t>(sizeof(struct timespec)));
  component->set_constant_u32(mod, "struct_struct rusage_size", static_cast<uint32_t>(sizeof(struct rusage)));
  component->set_constant_u32(mod, "struct_dev_t_size", static_cast<uint32_t>(sizeof(dev_t)));
  component->set_constant_u32(mod, "struct_ino_t_size", static_cast<uint32_t>(sizeof(ino_t)));
  component->set_constant_u32(mod, "struct_mode_t_size", static_cast<uint32_t>(sizeof(mode_t)));
  component->set_constant_u32(mod, "struct_nlink_t_size", static_cast<uint32_t>(sizeof(nlink_t)));
  component->set_constant_u32(mod, "struct_uid_t_size", static_cast<uint32_t>(sizeof(uid_t)));
  component->set_constant_u32(mod, "struct_gid_t_size", static_cast<uint32_t>(sizeof(gid_t)));
  component->set_constant_u32(mod, "struct_off_t_size", static_cast<uint32_t>(sizeof(off_t)));
  component->set_constant_u32(mod, "struct_blksize_t_size", static_cast<uint32_t>(sizeof(blksize_t)));
  component->set_constant_u32(mod, "struct_blkcnt_t_size", static_cast<uint32_t>(sizeof(blkcnt_t)));

#endif
  component->set_submodule(target, "platform_linux", mod);

  return 0;
}

COMPONENT_MODULE(platform_linux, init_platform_linux)


