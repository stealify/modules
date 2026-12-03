// lib/platform-linux/api.js - Native Linux / POSIX Kernel Syscall Binding Specification

const api = {
  // dynamic loader (libdl)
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
  putchar: {
    parameters: ['i32'],
    result: 'i32'
  },
  getchar: {
    parameters: [],
    result: 'i32'
  },
  close: {
    parameters: ['i32'],
    result: 'i32'
  },
  readlink: {
    parameters: ['string', 'buffer', 'u32'],
    pointers: ['const char*', 'char*'],
    result: 'i32'
  },
  readlink2: {
    parameters: ['string', 'pointer', 'u32'],
    pointers: ['const char*', 'char*'],
    result: 'i32',
    name: 'readlink'
  },
  pread: {
    parameters: ['i32', 'buffer', 'i32', 'u32'],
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
  mknod: {
    parameters: ['string', 'i32', 'i32'],
    result: 'i32'
  },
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
  fstatat: {
    parameters: ['i32', 'string', 'buffer', 'i32'],
    pointers: [, , 'struct stat *'],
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
  closedir: {
    parameters: ['pointer'],
    pointers: ['DIR*'],
    result: 'i32'
  },
  chdir: {
    parameters: ['string'],
    result: 'i32'
  },
  fchdir: {
    parameters: ['i32'],
    result: 'i32'
  },

  // virtual memory operations
  mprotect: {
    parameters: ['pointer', 'u32', 'i32'],
    result: 'i32'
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
  shm_open: {
    parameters: ['string', 'i32', 'i32'],
    result: 'i32'
  },
  shm_unlink: {
    parameters: ['string'],
    result: 'i32'
  },
  mmap: {
    parameters: ['pointer', 'u32', 'i32', 'i32', 'i32', 'u32'],
    result: 'pointer'
  },
  munmap: {
    parameters: ['pointer', 'u32'],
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
  aligned_alloc: {
    parameters: ['u32', 'u32'],
    result: 'pointer'
  },
  free: {
    parameters: ['pointer'],
    result: 'void'
  },

  // process & environment
  getenv: {
    parameters: ['string'],
    pointers: ['const char*'],
    rpointer: 'char*',
    result: 'pointer'
  },
  setenv: {
    parameters: ['string', 'string', 'i32'],
    pointers: ['const char*', 'const char*'],
    result: 'i32'
  },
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
  sleep: {
    parameters: ['u32'],
    result: 'u32'
  },
  fork: {
    parameters: [],
    result: 'i32'
  },
  getrusage: {
    parameters: ['i32', 'buffer'],
    pointers: [, 'struct rusage*'],
    result: 'i32'
  },
  clock_gettime: {
    parameters: ['i32', 'buffer'],
    pointers: [, 'struct timespec*'],
    result: 'i32'
  }
};

const linux = {
  constants: {
    LINUX_REBOOT_CMD_HALT: 'u32',
    LINUX_REBOOT_CMD_POWER_OFF: 'u32',
    LINUX_REBOOT_CMD_RESTART: 'u32',
    RB_POWER_OFF: 'i32',
    EINTR: 'i32',
    MFD_CLOEXEC: 'i32',
    MAP_HUGETLB: 'i32',
    MAP_HUGE_SHIFT: 'i32',
    MFD_HUGETLB: 'i32',
    MADV_HUGEPAGE: 'i32',
    MAP_FIXED: 'i32',
    POSIX_FADV_SEQUENTIAL: 'i32',
    POSIX_FADV_WILLNEED: 'i32',
    POSIX_FADV_RANDOM: 'i32',
    POSIX_FADV_DONTNEED: 'i32',
    S_IFLNK: 'i32'
  },
  includes: [
    'linux/reboot.h',
    'sys/ioctl.h',
    'dirent.h',
    'sched.h',
    'sys/sysmacros.h'
  ],
  api: {
    makedev: {
      parameters: ['u32', 'u32'],
      result: 'u32',
      name: 'makedev'
    },
    posix_fadvise: {
      parameters: ['i32', 'u32', 'u32', 'i32'],
      result: 'i32'
    },
    ioctl: {
      parameters: ['i32', 'u32', 'buffer'],
      result: 'i32'
    },
    ioctl2: {
      parameters: ['i32', 'u32', 'i32'],
      result: 'i32',
      name: 'ioctl'
    },
    ioctl3: {
      parameters: ['i32', 'u32', 'pointer'],
      result: 'i32',
      name: 'ioctl'
    },
    reboot: {
      parameters: ['i32'],
      result: 'i32'
    },
    getdents: {
      parameters: ['i32', 'pointer', 'u32'],
      pointers: [, 'struct dirent*'],
      result: 'u32',
      name: 'getdents64'
    },
    getaffinity: {
      parameters: ['i32', 'u32', 'pointer'],
      pointers: [, , 'cpu_set_t*'],
      result: 'i32',
      name: 'sched_getaffinity'
    },
    setaffinity: {
      parameters: ['i32', 'u32', 'pointer'],
      pointers: [, , 'cpu_set_t*'],
      result: 'i32',
      name: 'sched_setaffinity'
    },
    copy_file_range: {
      parameters: ['i32', 'pointer', 'i32', 'pointer', 'u32', 'u32'],
      pointers: [, 'loff_t*', , 'loff_t*'],
      result: 'u32'
    },
    memfd_create: {
      parameters: ['string', 'u32'],
      result: 'i32'
    },
    vfork: {
      parameters: [],
      result: 'i32'
    },
    getpagesize: {
      parameters: [],
      result: 'i32'
    },
    madvise: {
      parameters: ['pointer', 'u32', 'i32'],
      result: 'i32'
    }
  },
  structs: ['cpu_set_t']
};

const constants = {
  S_IFBLK: 'i32', S_IFCHR: 'i32', S_IFIFO: 'i32',
  S_IRUSR: 'i32', S_IWUSR: 'i32', S_IRGRP: 'i32', S_IWGRP: 'i32',
  S_IROTH: 'i32', S_IWOTH: 'i32', O_RDONLY: 'i32', O_WRONLY: 'i32',
  O_CREAT: 'i32', S_IXOTH: 'i32', 
  S_IXUSR: 'i32', S_IXGRP: 'i32', S_IRWXU: 'i32', S_IRWXG: 'i32',
  O_TRUNC: 'i32', STDIN: 0, STDOUT: 1, STDERR: 2, O_CLOEXEC: 'i32', 
  RUSAGE_SELF: 'i32', SEEK_SET: 'i32', SEEK_CUR: 'i32',
  SEEK_END: 'i32', S_IRWXO: 'i32', F_OK: 'i32', S_IFMT: 'i32', S_IFDIR: 'i32',
  S_IFREG: 'i32', NAME_MAX: 'u32', O_RDWR: 'i32', O_SYNC: 'i32',
  O_DIRECTORY: 'i32', F_SETFL: 'i32', O_NONBLOCK: 'i32',
  EAGAIN: 'i32',
  WNOHANG: 'i32', SIGTERM: 'i32', SIGHUP: 'i32', SIGUSR1: 'i32',
  MAP_SHARED: 'i32', MAP_ANONYMOUS: 'i32', MAP_PRIVATE: 'i32',
  MS_ASYNC: 'i32', MS_SYNC: 'i32', MS_INVALIDATE: 'i32',
  _SC_CLK_TCK: 'i32',
  F_GETFL: 'i32',
  RTLD_NOW: 'i32', RTLD_LAZY: 'i32', RTLD_GLOBAL: 'i32', RTLD_LOCAL: 'i32',
  RTLD_NODELETE: 'i32', RTLD_NOLOAD: 'i32',
  RTLD_DEFAULT: 'u64', RTLD_NEXT: 'u64',
  PROT_READ: 'i32', PROT_WRITE: 'i32', PROT_EXEC: 'i32', _SC_PAGESIZE: 'i32',
  DT_BLK: 'i32', DT_CHR: 'i32', DT_DIR: 'i32', DT_FIFO: 'i32',
  DT_LNK: 'i32', DT_REG: 'i32', DT_SOCK: 'i32', DT_UNKNOWN: 'i32',
  CLOCK_REALTIME: 0, CLOCK_MONOTONIC: 1
};

const structs = [
  'clock_t', 'struct stat', 'struct timespec', 'struct rusage',
  'dev_t', 'ino_t', 'mode_t', 'nlink_t', 'uid_t', 'gid_t', 'off_t',
  'blksize_t', 'blkcnt_t'
];

const includes = [
  'stdlib.h', 'unistd.h', 'sys/stat.h', 'fcntl.h', 'dirent.h', 'dlfcn.h', 'sys/mman.h',
  'stdio.h', 'sys/wait.h', 'signal.h', 'sys/resource.h', 'sys/times.h',
  'string.h', 'time.h', 'errno.h', 'sys/reboot.h', 'sys/types.h'
];

const name = 'platform_linux';
const libs = ['dl'];
const obj = [];

export {
  api, includes, name, libs, obj, constants, structs, linux
};

export default {
  api, includes, name, libs, obj, constants, structs, linux
};
