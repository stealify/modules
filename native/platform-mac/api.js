// lib/platform-mac/api.js - Native macOS (Darwin / Mach / BSD) Kernel Binding Specification

const api = {
  // dynamic loader (libdl / dyld)
  dlopen: {
    parameters: ['string', 'i32'],
    pointers: ['const char*'],
    result: 'pointer'
  },
  dlsym: {
    parameters: ['pointer', 'string'],
    pointers: ['void*', 'const char*'],
    result: 'pointer'
  },
  dlclose: {
    parameters: ['pointer'],
    pointers: ['void*'],
    result: 'i32'
  },
  dlerror: {
    parameters: [],
    rpointer: 'char*',
    result: 'pointer'
  },
  get_executable_path: {
    parameters: ['pointer', 'pointer'],
    pointers: ['char*', 'uint32_t*'],
    result: 'i32',
    name: '_NSGetExecutablePath'
  },

  // file descriptor operations
  read: {
    parameters: ['i32', 'buffer', 'i32'],
    result: 'i32'
  },
  read2: {
    parameters: ['i32', 'pointer', 'i32'],
    result: 'i32',
    name: 'read'
  },
  write: {
    parameters: ['i32', 'buffer', 'i32'],
    result: 'i32'
  },
  write2: {
    parameters: ['i32', 'pointer', 'i32'],
    result: 'i32',
    name: 'write'
  },
  write_string: {
    parameters: ['i32', 'string', 'i32'],
    pointers: [, 'const char*'],
    result: 'i32',
    name: 'write'
  },
  close: {
    parameters: ['i32'],
    result: 'i32'
  },
  lseek: {
    parameters: ['i32', 'u32', 'i32'],
    result: 'u32'
  },
  fstat: {
    parameters: ['i32', 'buffer'],
    pointers: [, 'struct stat *'],
    result: 'i32'
  },
  fcntl: {
    parameters: ['i32', 'i32', 'i32'],
    result: 'i32'
  },
  ftruncate: {
    parameters: ['i32', 'u32'],
    result: 'i32'
  },

  // file system operations
  stat: {
    parameters: ['string', 'buffer'],
    pointers: [, 'struct stat *'],
    result: 'i32'
  },
  lstat: {
    parameters: ['string', 'buffer'],
    pointers: [, 'struct stat *'],
    result: 'i32'
  },
  rename: {
    parameters: ['string', 'string'],
    result: 'i32'
  },
  access: {
    parameters: ['string', 'i32'],
    result: 'i32'
  },
  open: {
    parameters: ['string', 'i32', 'i32'],
    pointers: ['const char*'],
    result: 'i32'
  },
  unlink: {
    parameters: ['string'],
    result: 'i32'
  },
  readdir: {
    parameters: ['pointer'],
    result: 'pointer',
    pointers: ['DIR*'],
    rpointer: 'dirent*'
  },
  readlink: {
    parameters: ['string', 'buffer', 'u32'],
    pointers: ['const char*', 'char*'],
    result: 'u32'
  },
  opendir: {
    parameters: ['string'],
    result: 'pointer',
    pointers: ['const char*'],
    rpointer: 'DIR*'
  },
  closedir: {
    parameters: ['pointer'],
    pointers: ['DIR*'],
    result: 'i32'
  },
  mkdir: {
    parameters: ['string', 'u32'],
    result: 'i32'
  },
  rmdir: {
    parameters: ['string'],
    result: 'i32'
  },
  chdir: {
    parameters: ['string'],
    result: 'i32'
  },
  getcwd: {
    parameters: ['buffer', 'i32'],
    pointers: ['char*'],
    result: 'pointer',
    rpointer: ['char*']
  },

  // virtual memory operations (with MAP_JIT support for Apple Silicon)
  mmap: {
    parameters: ['pointer', 'u32', 'i32', 'i32', 'i32', 'u32'],
    result: 'pointer'
  },
  munmap: {
    parameters: ['pointer', 'u32'],
    result: 'i32'
  },
  mprotect: {
    parameters: ['pointer', 'u32', 'i32'],
    result: 'i32'
  },
  msync: {
    parameters: ['pointer', 'u32', 'i32'],
    result: 'i32'
  },
  malloc: {
    parameters: ['u32'],
    result: 'pointer'
  },
  calloc: {
    parameters: ['u32', 'u32'],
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

  // process & task management
  getpid: {
    parameters: [],
    result: 'i32'
  },
  getppid: {
    parameters: [],
    result: 'i32'
  },
  kill: {
    parameters: ['i32', 'i32'],
    result: 'i32'
  },
  waitpid: {
    parameters: ['i32', 'buffer', 'i32'],
    pointers: [, 'int*'],
    result: 'i32'
  },
  exit: {
    parameters: ['i32'],
    result: 'void'
  },
  usleep: {
    parameters: ['u32'],
    result: 'i32'
  },
  clock_gettime: {
    parameters: ['i32', 'buffer'],
    pointers: [, 'struct timespec*'],
    result: 'i32'
  },

  // BSD kqueue event notifications
  kqueue: {
    parameters: [],
    result: 'i32'
  },
  kevent: {
    parameters: ['i32', 'pointer', 'i32', 'pointer', 'i32', 'pointer'],
    pointers: [, 'const struct kevent *', , 'struct kevent *', , 'const struct timespec *'],
    result: 'i32'
  },

  // Mach kernel task info
  task_self: {
    parameters: [],
    result: 'u32',
    name: 'mach_task_self'
  },
  task_info: {
    parameters: ['u32', 'i32', 'pointer', 'pointer'],
    pointers: [, , 'task_info_t', 'mach_msg_type_number_t*'],
    result: 'i32'
  }
};

const constants = {
  // Open Flags
  O_RDONLY: 0x0000,
  O_WRONLY: 0x0001,
  O_RDWR:   0x0002,
  O_CREAT:  0x0200,
  O_TRUNC:  0x0400,
  O_APPEND: 0x0008,
  O_NONBLOCK: 0x0004,

  // File Types
  S_IFMT:   0xf000,
  S_IFDIR:  0x4000,
  S_IFREG:  0x8000,
  S_IFLNK:  0xa000,
  S_IFSOCK: 0xc000,
  S_IFIFO:  0x1000,

  // File Modes
  S_IRWXU: 0x01c0,
  S_IRUSR: 0x0100,
  S_IWUSR: 0x0080,
  S_IXUSR: 0x0040,
  S_IRWXG: 0x0038,
  S_IRGRP: 0x0020,
  S_IWGRP: 0x0010,
  S_IXGRP: 0x0008,
  S_IRWXO: 0x0007,
  S_IROTH: 0x0004,
  S_IWOTH: 0x0002,
  S_IXOTH: 0x0001,

  // Memory Protection
  PROT_NONE:  0x00,
  PROT_READ:  0x01,
  PROT_WRITE: 0x02,
  PROT_EXEC:  0x04,

  // Memory Mapping
  MAP_SHARED:    0x0001,
  MAP_PRIVATE:   0x0002,
  MAP_ANONYMOUS: 0x1000,
  MAP_JIT:       0x0800, // Apple Silicon JIT Code Execution

  // Dynamic Loader
  RTLD_LAZY:   0x1,
  RTLD_NOW:    0x2,
  RTLD_GLOBAL: 0x8,
  RTLD_LOCAL:  0x4,

  // Kqueue filters & flags
  EVFILT_READ:   -1,
  EVFILT_WRITE:  -2,
  EVFILT_AIO:    -3,
  EVFILT_VNODE:  -4,
  EVFILT_PROC:   -5,
  EVFILT_SIGNAL: -6,
  EVFILT_TIMER:  -7,
  EV_ADD:     0x0001,
  EV_DELETE:  0x0002,
  EV_ENABLE:  0x0004,
  EV_DISABLE: 0x0008,
  EV_ONESHOT: 0x0010,
  EV_CLEAR:   0x0020,
  EV_EOF:     0x8000,
  EV_ERROR:   0x4000,

  // Mach task info
  TASK_BASIC_INFO: 4,
  TASK_BASIC_INFO_COUNT: 10,
  KERN_SUCCESS: 0,

  // Clock
  CLOCK_REALTIME: 0,
  CLOCK_MONOTONIC: 6
};

const structs = [
  'struct stat',
  'struct timespec',
  'struct kevent',
  'task_basic_info',
  'mach_msg_type_number_t'
];

const includes = [
  'unistd.h',
  'sys/stat.h',
  'fcntl.h',
  'dirent.h',
  'dlfcn.h',
  'sys/mman.h',
  'stdio.h',
  'stdlib.h',
  'sys/wait.h',
  'signal.h',
  'time.h',
  'sys/event.h',
  'mach/mach.h',
  'mach-o/dyld.h'
];

const name = 'platform_mac';
const libs = [];
const obj = [];

export {
  api, includes, name, libs, obj, constants, structs
};

export default {
  api, includes, name, libs, obj, constants, structs
};
