// [Auto-generated bindings by awesome-os-component]




#include <unistd.h>

#include <sys/stat.h>

#include <fcntl.h>

#include <dirent.h>

#include <dlfcn.h>

#include <sys/mman.h>

#include <stdio.h>

#include <stdlib.h>

#include <sys/wait.h>

#include <signal.h>

#include <time.h>

#include <sys/event.h>

#include <mach/mach.h>

#include <mach-o/dyld.h>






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

static void get_executable_pathSlow(component_args_t* args) {
  char* v0 = reinterpret_cast<char*>(g_component->arg_pointer(args, 0));
  uint32_t* v1 = reinterpret_cast<uint32_t*>(g_component->arg_pointer(args, 1));
  int32_t rc = _NSGetExecutablePath(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t get_executable_pathFast(void* p, uint64_t* p0, uint64_t* p1) {
  char* v0 = reinterpret_cast<char*>(p0);
  uint32_t* v1 = reinterpret_cast<uint32_t*>(p1);
  return _NSGetExecutablePath(v0, v1);
}
static const component_type_t get_executable_path_params[2] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t get_executable_path_def = {
  "get_executable_path",
  reinterpret_cast<void*>(&get_executable_pathFast),
  get_executable_pathSlow,
  COMPONENT_TYPE_I32,
  2,
  get_executable_path_params,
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

static void getcwdSlow(component_args_t* args) {
  char* v0 = reinterpret_cast<char*>(g_component->arg_pointer(args, 0));
  int32_t v1 = static_cast<int32_t>(g_component->arg_i32(args, 1));
  char* rc = getcwd(v0, v1);
  g_component->return_pointer(args, (void*)(rc));
}

static void getcwdFast(void* p, uint64_t* p0, int32_t p1, uint64_t* p_ret) {
  char* v0 = reinterpret_cast<char*>(p0);
  int32_t v1 = p1;
  char* r = getcwd(v0, v1);

  p_ret[0] = (uint64_t)r;
}
static const component_type_t getcwd_params[3] = {
  COMPONENT_TYPE_BUFFER,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t getcwd_def = {
  "getcwd",
  reinterpret_cast<void*>(&getcwdFast),
  getcwdSlow,
  COMPONENT_TYPE_VOID,
  3,
  getcwd_params,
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

static void kqueueSlow(component_args_t* args) {

  int32_t rc = kqueue();
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t kqueueFast(void* p) {

  return kqueue();
}
static const component_fast_call_def_t kqueue_def = {
  "kqueue",
  reinterpret_cast<void*>(&kqueueFast),
  kqueueSlow,
  COMPONENT_TYPE_I32,
  0,
  nullptr,
  true
};

static void keventSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  const struct kevent * v1 = reinterpret_cast<const struct kevent *>(g_component->arg_pointer(args, 1));
  int32_t v2 = static_cast<int32_t>(g_component->arg_i32(args, 2));
  struct kevent * v3 = reinterpret_cast<struct kevent *>(g_component->arg_pointer(args, 3));
  int32_t v4 = static_cast<int32_t>(g_component->arg_i32(args, 4));
  const struct timespec * v5 = reinterpret_cast<const struct timespec *>(g_component->arg_pointer(args, 5));
  int32_t rc = kevent(v0, v1, v2, v3, v4, v5);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t keventFast(void* p, int32_t p0, uint64_t* p1, int32_t p2, uint64_t* p3, int32_t p4, uint64_t* p5) {
  int32_t v0 = p0;
  const struct kevent * v1 = reinterpret_cast<const struct kevent *>(p1);
  int32_t v2 = p2;
  struct kevent * v3 = reinterpret_cast<struct kevent *>(p3);
  int32_t v4 = p4;
  const struct timespec * v5 = reinterpret_cast<const struct timespec *>(p5);
  return kevent(v0, v1, v2, v3, v4, v5);
}
static const component_type_t kevent_params[6] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t kevent_def = {
  "kevent",
  reinterpret_cast<void*>(&keventFast),
  keventSlow,
  COMPONENT_TYPE_I32,
  6,
  kevent_params,
  true
};

static void task_selfSlow(component_args_t* args) {

  uint32_t rc = mach_task_self();
  g_component->return_u32(args, static_cast<uint32_t>(rc));
}

static uint32_t task_selfFast(void* p) {

  return mach_task_self();
}
static const component_fast_call_def_t task_self_def = {
  "task_self",
  reinterpret_cast<void*>(&task_selfFast),
  task_selfSlow,
  COMPONENT_TYPE_U32,
  0,
  nullptr,
  true
};

static void task_infoSlow(component_args_t* args) {
  uint32_t v0 = static_cast<uint32_t>(g_component->arg_u32(args, 0));
  int32_t v1 = static_cast<int32_t>(g_component->arg_i32(args, 1));
  task_info_t v2 = reinterpret_cast<task_info_t>(g_component->arg_pointer(args, 2));
  mach_msg_type_number_t* v3 = reinterpret_cast<mach_msg_type_number_t*>(g_component->arg_pointer(args, 3));
  int32_t rc = task_info(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t task_infoFast(void* p, uint32_t p0, int32_t p1, uint64_t* p2, uint64_t* p3) {
  uint32_t v0 = p0;
  int32_t v1 = p1;
  task_info_t v2 = reinterpret_cast<task_info_t>(p2);
  mach_msg_type_number_t* v3 = reinterpret_cast<mach_msg_type_number_t*>(p3);
  return task_info(v0, v1, v2, v3);
}
static const component_type_t task_info_params[4] = {
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t task_info_def = {
  "task_info",
  reinterpret_cast<void*>(&task_infoFast),
  task_infoSlow,
  COMPONENT_TYPE_I32,
  4,
  task_info_params,
  true
};

#ifdef __linux__

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif


static int init_platform_mac(component_env_t* env, component_module_t* target, const component_api_t* component) {
  g_component = component;
  component_module_t* mod = component->create_module(env, "platform_mac");
  component->set_fast_method(mod, &dlopen_def);
  component->set_fast_method(mod, &dlsym_def);
  component->set_fast_method(mod, &dlclose_def);
  component->set_fast_method(mod, &dlerror_def);
  component->set_fast_method(mod, &get_executable_path_def);
  component->set_fast_method(mod, &read_def);
  component->set_fast_method(mod, &read2_def);
  component->set_fast_method(mod, &write_def);
  component->set_fast_method(mod, &write2_def);
  component->set_fast_method(mod, &write_string_def);
  component->set_fast_method(mod, &close_def);
  component->set_fast_method(mod, &lseek_def);
  component->set_fast_method(mod, &fstat_def);
  component->set_fast_method(mod, &fcntl_def);
  component->set_fast_method(mod, &ftruncate_def);
  component->set_fast_method(mod, &stat_def);
  component->set_fast_method(mod, &lstat_def);
  component->set_fast_method(mod, &rename_def);
  component->set_fast_method(mod, &access_def);
  component->set_fast_method(mod, &open_def);
  component->set_fast_method(mod, &unlink_def);
  component->set_fast_method(mod, &readdir_def);
  component->set_fast_method(mod, &readlink_def);
  component->set_fast_method(mod, &opendir_def);
  component->set_fast_method(mod, &closedir_def);
  component->set_fast_method(mod, &mkdir_def);
  component->set_fast_method(mod, &rmdir_def);
  component->set_fast_method(mod, &chdir_def);
  component->set_fast_method(mod, &getcwd_def);
  component->set_fast_method(mod, &mmap_def);
  component->set_fast_method(mod, &munmap_def);
  component->set_fast_method(mod, &mprotect_def);
  component->set_fast_method(mod, &msync_def);
  component->set_fast_method(mod, &malloc_def);
  component->set_fast_method(mod, &calloc_def);
  component->set_fast_method(mod, &realloc_def);
  component->set_fast_method(mod, &free_def);
  component->set_fast_method(mod, &getpid_def);
  component->set_fast_method(mod, &getppid_def);
  component->set_fast_method(mod, &kill_def);
  component->set_fast_method(mod, &waitpid_def);
  component->set_fast_method(mod, &exit_def);
  component->set_fast_method(mod, &usleep_def);
  component->set_fast_method(mod, &clock_gettime_def);
  component->set_fast_method(mod, &kqueue_def);
  component->set_fast_method(mod, &kevent_def);
  component->set_fast_method(mod, &task_self_def);
  component->set_fast_method(mod, &task_info_def);

#ifdef __linux__

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif
  component->set_constant_i64(mod, "O_RDONLY", static_cast<int64_t>(0));
  component->set_constant_i64(mod, "O_WRONLY", static_cast<int64_t>(1));
  component->set_constant_i64(mod, "O_RDWR", static_cast<int64_t>(2));
  component->set_constant_i64(mod, "O_CREAT", static_cast<int64_t>(512));
  component->set_constant_i64(mod, "O_TRUNC", static_cast<int64_t>(1024));
  component->set_constant_i64(mod, "O_APPEND", static_cast<int64_t>(8));
  component->set_constant_i64(mod, "O_NONBLOCK", static_cast<int64_t>(4));
  component->set_constant_i64(mod, "S_IFMT", static_cast<int64_t>(61440));
  component->set_constant_i64(mod, "S_IFDIR", static_cast<int64_t>(16384));
  component->set_constant_i64(mod, "S_IFREG", static_cast<int64_t>(32768));
  component->set_constant_i64(mod, "S_IFLNK", static_cast<int64_t>(40960));
  component->set_constant_i64(mod, "S_IFSOCK", static_cast<int64_t>(49152));
  component->set_constant_i64(mod, "S_IFIFO", static_cast<int64_t>(4096));
  component->set_constant_i64(mod, "S_IRWXU", static_cast<int64_t>(448));
  component->set_constant_i64(mod, "S_IRUSR", static_cast<int64_t>(256));
  component->set_constant_i64(mod, "S_IWUSR", static_cast<int64_t>(128));
  component->set_constant_i64(mod, "S_IXUSR", static_cast<int64_t>(64));
  component->set_constant_i64(mod, "S_IRWXG", static_cast<int64_t>(56));
  component->set_constant_i64(mod, "S_IRGRP", static_cast<int64_t>(32));
  component->set_constant_i64(mod, "S_IWGRP", static_cast<int64_t>(16));
  component->set_constant_i64(mod, "S_IXGRP", static_cast<int64_t>(8));
  component->set_constant_i64(mod, "S_IRWXO", static_cast<int64_t>(7));
  component->set_constant_i64(mod, "S_IROTH", static_cast<int64_t>(4));
  component->set_constant_i64(mod, "S_IWOTH", static_cast<int64_t>(2));
  component->set_constant_i64(mod, "S_IXOTH", static_cast<int64_t>(1));
  component->set_constant_i64(mod, "PROT_NONE", static_cast<int64_t>(0));
  component->set_constant_i64(mod, "PROT_READ", static_cast<int64_t>(1));
  component->set_constant_i64(mod, "PROT_WRITE", static_cast<int64_t>(2));
  component->set_constant_i64(mod, "PROT_EXEC", static_cast<int64_t>(4));
  component->set_constant_i64(mod, "MAP_SHARED", static_cast<int64_t>(1));
  component->set_constant_i64(mod, "MAP_PRIVATE", static_cast<int64_t>(2));
  component->set_constant_i64(mod, "MAP_ANONYMOUS", static_cast<int64_t>(4096));
  component->set_constant_i64(mod, "MAP_JIT", static_cast<int64_t>(2048));
  component->set_constant_i64(mod, "RTLD_LAZY", static_cast<int64_t>(1));
  component->set_constant_i64(mod, "RTLD_NOW", static_cast<int64_t>(2));
  component->set_constant_i64(mod, "RTLD_GLOBAL", static_cast<int64_t>(8));
  component->set_constant_i64(mod, "RTLD_LOCAL", static_cast<int64_t>(4));
  component->set_constant_i64(mod, "EVFILT_READ", static_cast<int64_t>(-1));
  component->set_constant_i64(mod, "EVFILT_WRITE", static_cast<int64_t>(-2));
  component->set_constant_i64(mod, "EVFILT_AIO", static_cast<int64_t>(-3));
  component->set_constant_i64(mod, "EVFILT_VNODE", static_cast<int64_t>(-4));
  component->set_constant_i64(mod, "EVFILT_PROC", static_cast<int64_t>(-5));
  component->set_constant_i64(mod, "EVFILT_SIGNAL", static_cast<int64_t>(-6));
  component->set_constant_i64(mod, "EVFILT_TIMER", static_cast<int64_t>(-7));
  component->set_constant_i64(mod, "EV_ADD", static_cast<int64_t>(1));
  component->set_constant_i64(mod, "EV_DELETE", static_cast<int64_t>(2));
  component->set_constant_i64(mod, "EV_ENABLE", static_cast<int64_t>(4));
  component->set_constant_i64(mod, "EV_DISABLE", static_cast<int64_t>(8));
  component->set_constant_i64(mod, "EV_ONESHOT", static_cast<int64_t>(16));
  component->set_constant_i64(mod, "EV_CLEAR", static_cast<int64_t>(32));
  component->set_constant_i64(mod, "EV_EOF", static_cast<int64_t>(32768));
  component->set_constant_i64(mod, "EV_ERROR", static_cast<int64_t>(16384));
  component->set_constant_i64(mod, "TASK_BASIC_INFO", static_cast<int64_t>(4));
  component->set_constant_i64(mod, "TASK_BASIC_INFO_COUNT", static_cast<int64_t>(10));
  component->set_constant_i64(mod, "KERN_SUCCESS", static_cast<int64_t>(0));
  component->set_constant_i64(mod, "CLOCK_REALTIME", static_cast<int64_t>(0));
  component->set_constant_i64(mod, "CLOCK_MONOTONIC", static_cast<int64_t>(6));

#ifdef __linux__

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif



#ifdef __MACH__
  component->set_constant_u32(mod, "struct_struct stat_size", static_cast<uint32_t>(sizeof(struct stat)));
  component->set_constant_u32(mod, "struct_struct timespec_size", static_cast<uint32_t>(sizeof(struct timespec)));
  component->set_constant_u32(mod, "struct_struct kevent_size", static_cast<uint32_t>(sizeof(struct kevent)));
  component->set_constant_u32(mod, "struct_task_basic_info_size", static_cast<uint32_t>(sizeof(task_basic_info)));
  component->set_constant_u32(mod, "struct_mach_msg_type_number_t_size", static_cast<uint32_t>(sizeof(mach_msg_type_number_t)));

#endif
#ifdef __linux__
  component->set_constant_u32(mod, "struct_struct stat_size", static_cast<uint32_t>(sizeof(struct stat)));
  component->set_constant_u32(mod, "struct_struct timespec_size", static_cast<uint32_t>(sizeof(struct timespec)));
  component->set_constant_u32(mod, "struct_struct kevent_size", static_cast<uint32_t>(sizeof(struct kevent)));
  component->set_constant_u32(mod, "struct_task_basic_info_size", static_cast<uint32_t>(sizeof(task_basic_info)));
  component->set_constant_u32(mod, "struct_mach_msg_type_number_t_size", static_cast<uint32_t>(sizeof(mach_msg_type_number_t)));

#endif
#ifdef _WIN64
  component->set_constant_u32(mod, "struct_struct stat_size", static_cast<uint32_t>(sizeof(struct stat)));
  component->set_constant_u32(mod, "struct_struct timespec_size", static_cast<uint32_t>(sizeof(struct timespec)));
  component->set_constant_u32(mod, "struct_struct kevent_size", static_cast<uint32_t>(sizeof(struct kevent)));
  component->set_constant_u32(mod, "struct_task_basic_info_size", static_cast<uint32_t>(sizeof(task_basic_info)));
  component->set_constant_u32(mod, "struct_mach_msg_type_number_t_size", static_cast<uint32_t>(sizeof(mach_msg_type_number_t)));

#endif
  component->set_submodule(target, "platform_mac", mod);

  return 0;
}

COMPONENT_MODULE(platform_mac, init_platform_mac)


