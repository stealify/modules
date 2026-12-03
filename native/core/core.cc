// [Auto-generated bindings by awesome-os-component]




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

#include <sys/reboot.h>

#include <string.h>

#include <termios.h>


#ifdef __linux__
#include <linux/reboot.h>
#include <sys/ioctl.h>
#include <dirent.h>
#include <sched.h>
#include <sys/sysmacros.h>
#endif



#include "binding.h"

static const component_api_t* g_component = nullptr;


#include <optional>
#include <sys/types.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <string.h>
#include "lo.h"
using namespace v8;
using CFunctionInfo = b8g::FastCallInfo;
using b8g::FastTypes;

struct lo_args {
  const v8::FunctionCallbackInfo<v8::Value>* info;
};

struct fastcall {
  void* wrapper;      // 0-7   :   v8 fastcall wrapper function pointer
  uint8_t result;     // 8     :   the type of the result
  uint8_t nparam;     // 9     :   the number of args (max 255) 
  uint8_t param[30];  // 10-39 :   an array of types of the arguments
  uint64_t args[32];  // 40-295:   an array of pointer slots for arguments
                      // these will be filled in dynamically by 
                      // b8g::core::SlowCallback for the slow call
                      // and then the slowcall wrapper will shift them from
                      // this structure into regs + stack and make the call
                      // the first slot is reserved for the result
  void* fn;           // 296-303:  the slowcall wrapper function pointer
  uint8_t has_receiver; // 304:  the slowcall wrapper function pointer
  uint8_t empty[7];     // 305-311 :   an array of types of the arguments
};

typedef void (*lo_fast_call)(void*);

inline uint8_t needsunwrap (b8g::FastTypes t) {
  if (t == b8g::FastTypes::buffer) return 1;
  if (t == b8g::FastTypes::u32array) return 1;
  if (t == b8g::FastTypes::pointer) return 1;
  if (t == b8g::FastTypes::u64) return 1;
  if (t == b8g::FastTypes::i64) return 1;
  return 0;
}

v8::CTypeInfo* CTypeFromV8 (uint8_t v8Type) {
  if (v8Type == b8g::FastTypes::boolean)
    return new v8::CTypeInfo(v8::CTypeInfo::Type::kBool);
  if (v8Type == b8g::FastTypes::i8)
    return new v8::CTypeInfo(v8::CTypeInfo::Type::kInt32);
  if (v8Type == b8g::FastTypes::i16)
    return new v8::CTypeInfo(v8::CTypeInfo::Type::kInt32);
  if (v8Type == b8g::FastTypes::i32)
    return new v8::CTypeInfo(v8::CTypeInfo::Type::kInt32);
  if (v8Type == b8g::FastTypes::u8)
    return new v8::CTypeInfo(v8::CTypeInfo::Type::kUint32);
  if (v8Type == b8g::FastTypes::u16)
    return new v8::CTypeInfo(v8::CTypeInfo::Type::kUint32);
  if (v8Type == b8g::FastTypes::u32)
    return new v8::CTypeInfo(v8::CTypeInfo::Type::kUint32);
  if (v8Type == b8g::FastTypes::f32)
    return new v8::CTypeInfo(v8::CTypeInfo::Type::kFloat32);
  if (v8Type == b8g::FastTypes::f64)
    return new v8::CTypeInfo(v8::CTypeInfo::Type::kFloat64);
  if (v8Type == b8g::FastTypes::i64)
    return new v8::CTypeInfo(v8::CTypeInfo::Type::kInt64);
  if (v8Type == b8g::FastTypes::u64)
    return new v8::CTypeInfo(v8::CTypeInfo::Type::kUint64);
  if (v8Type == b8g::FastTypes::iSize)
    return new v8::CTypeInfo(v8::CTypeInfo::Type::kInt64);
  if (v8Type == b8g::FastTypes::uSize)
    return new v8::CTypeInfo(v8::CTypeInfo::Type::kUint64);
  if (v8Type == b8g::FastTypes::pointer)
    return new v8::CTypeInfo(v8::CTypeInfo::Type::kUint64);
  if (v8Type == b8g::FastTypes::function)
    return new v8::CTypeInfo(v8::CTypeInfo::Type::kUint64);
  if (v8Type == b8g::FastTypes::string)
    return new v8::CTypeInfo(v8::CTypeInfo::Type::kSeqOneByteString);
  if (v8Type == b8g::FastTypes::buffer)
    return new v8::CTypeInfo(v8::CTypeInfo::Type::kUint64);
  if (v8Type == b8g::FastTypes::u32array)
    return new v8::CTypeInfo(v8::CTypeInfo::Type::kUint64);
  return new v8::CTypeInfo(v8::CTypeInfo::Type::kVoid);
}

void lo_fastcall (struct fastcall* state) {
  ((lo_fast_call)state->fn)(&state->args);
}

void SlowCallback(const FunctionCallbackInfo<Value> &args) {
  Isolate* isolate = args.GetIsolate();
  HandleScope scope(isolate);
#if LO_V8_INTERNAL_FIELD_TAG
  struct fastcall* state = (struct fastcall*)args.Data()
    .As<Object>()->GetAlignedPointerFromInternalField(1, v8::kEmbedderDataTypeTagDefault);
#else
  struct fastcall* state = (struct fastcall*)args.Data()
    .As<Object>()->GetAlignedPointerFromInternalField(1);
#endif
  int r = 1;
  int s = 0;
  char* temp_strs[100];
  for (int i = 0; i < state->nparam; i++) {
    switch (state->param[i]) {
      case FastTypes::string:
        {
          String::Utf8Value arg0(isolate, args[i]);
          temp_strs[s] = strdup(*arg0);
          state->args[r++] = (uint64_t)temp_strs[s++];
        }
        break;
      case FastTypes::u32:
        state->args[r++] = (uint32_t)Local<Integer>::Cast(args[i])->Value();
        break;
      case FastTypes::u16:
        state->args[r++] = (uint16_t)Local<Integer>::Cast(args[i])->Value();
        break;
      case FastTypes::u8:
        state->args[r++] = (uint8_t)Local<Integer>::Cast(args[i])->Value();
        break;
      case FastTypes::boolean:
        state->args[r++] = (bool)Local<Integer>::Cast(args[i])->Value();
        break;
      case FastTypes::i32:
        state->args[r++] = (int32_t)Local<Integer>::Cast(args[i])->Value();
        break;
      case FastTypes::i16:
        state->args[r++] = (int16_t)Local<Integer>::Cast(args[i])->Value();
        break;
      case FastTypes::i8:
        state->args[r++] = (int8_t)Local<Integer>::Cast(args[i])->Value();
        break;
      case FastTypes::i64:
      case FastTypes::iSize:
        state->args[r++] = (int64_t)Local<Number>::Cast(args[i])->Value();
        break;
      case FastTypes::u64:
      case FastTypes::pointer:
      case FastTypes::uSize:
        state->args[r++] = (uint64_t)Local<Number>::Cast(args[i])->Value();
        break;
      case FastTypes::buffer:
        {
          Local<Uint8Array> u8 = args[i].As<Uint8Array>();
          state->args[r++] = (uint64_t)((uint8_t*)u8->Buffer()->Data() +
            u8->ByteOffset());
        }
        break;
      case FastTypes::u32array:
        {
          Local<Uint32Array> u32 = args[i].As<Uint32Array>();
          state->args[r++] = (uint64_t)((uint8_t*)u32->Buffer()->Data() +
            u32->ByteOffset());
        }
        break;
      case FastTypes::function:
        break;
      case FastTypes::f32:
        {
          float src = (float)args[i].As<v8::Number>()->Value();
          float* dst = (float*)&state->args[r++];
          *dst = src;
        }
        break;
      case FastTypes::f64:
        {
          double src = (double)args[i].As<v8::Number>()->Value();
          double* dst = (double*)&state->args[r++];
          *dst = src;
        }
        break;
    }
  }
  lo_fastcall(state);
  for (int i = 0; i < s; i++) {
    free(temp_strs[i]);
  }
  switch (state->result) {
    case FastTypes::i32:
      args.GetReturnValue().Set((int32_t)state->args[0]);
      break;
    case FastTypes::u32:
      args.GetReturnValue().Set((uint32_t)state->args[0]);
      break;
    case FastTypes::boolean:
      args.GetReturnValue().Set((bool)state->args[0]);
      break;
    case FastTypes::f32:
      {
        float* dst = (float*)&state->args[0];
        args.GetReturnValue().Set(Number::New(isolate, *dst));
      }
      break;
    case FastTypes::f64:
      {
        double* dst = (double*)&state->args[0];
        args.GetReturnValue().Set(Number::New(isolate, *dst));
      }
      break;
    case FastTypes::i64:
      {
        int64_t* res = reinterpret_cast<int64_t*>((uint64_t)Local<Integer>::Cast(args[args.Length() - 1])->Value());
        *res = state->args[0];
      }
      break;
    case FastTypes::buffer:
    case FastTypes::u32array:
    case FastTypes::u64:
    case FastTypes::pointer:
      {
        uint64_t* res = reinterpret_cast<uint64_t*>((uint64_t)Local<Integer>::Cast(args[args.Length() - 1])->Value());
        *res = state->args[0];
      }
      break;
  }
}

void bind_fastcallSlow(lo_args_t* l_args) {
  const FunctionCallbackInfo<Value>& args = *l_args->info;
  Isolate *isolate = args.GetIsolate();
  Local<Context> context = isolate->GetCurrentContext();
  struct fastcall* state = nullptr;
  if (args[0]->IsBigInt()) {
    state = reinterpret_cast<struct fastcall*>(args[0].As<v8::BigInt>()->Uint64Value());
  } else if (args[0]->IsNumber()) {
    state = reinterpret_cast<struct fastcall*>(static_cast<uint64_t>(args[0].As<v8::Number>()->Value()));
  } else {
    state = reinterpret_cast<struct fastcall*>(Local<Integer>::Cast(args[0])->Value());
  }
  Local<ObjectTemplate> tpl = ObjectTemplate::New(isolate);
  tpl->SetInternalFieldCount(2);
  Local<Object> data = tpl->NewInstance(context).ToLocalChecked();
#if LO_V8_INTERNAL_FIELD_TAG
  data->SetAlignedPointerInInternalField(1, state, v8::kEmbedderDataTypeTagDefault);
#else
  data->SetAlignedPointerInInternalField(1, state);
#endif
  uint8_t unwrap = needsunwrap((FastTypes)state->result);
  int fastlen = state->nparam + 1 + unwrap;
  CTypeInfo* cargs = (CTypeInfo*)calloc(fastlen, sizeof(CTypeInfo));
  cargs[0] = CTypeInfo(CTypeInfo::Type::kV8Value);
  for (int i = 0; i < state->nparam; i++) {
    uint8_t ptype = state->param[i];
    cargs[i + 1] = *CTypeFromV8(ptype);
  }
  CTypeInfo* rc;
  if (unwrap) {
    cargs[fastlen - 1] = *CTypeFromV8(FastTypes::u32array);
    rc = CTypeFromV8(FastTypes::empty);
  } else {
    rc = CTypeFromV8((FastTypes)state->result);
  }
  b8g::FastCallInfo* info = new b8g::FastCallInfo(*rc, fastlen, cargs);
  CFunction* fastCFunc = new CFunction(state->wrapper, info);
  Local<FunctionTemplate> funcTemplate = FunctionTemplate::New(isolate,
    SlowCallback, data, Local<v8::Signature>(), 0, v8::ConstructorBehavior::kThrow,
    v8::SideEffectType::kHasNoSideEffect, fastCFunc
  );
  Local<Function> fun =
    funcTemplate->GetFunction(context).ToLocalChecked();
  args.GetReturnValue().Set(fun);
}

void bind_slowcallSlow(lo_args_t* l_args) {
  const FunctionCallbackInfo<Value>& args = *l_args->info;
  Isolate *isolate = args.GetIsolate();
  Local<Context> context = isolate->GetCurrentContext();
  struct fastcall* state = nullptr;
  if (args[0]->IsBigInt()) {
    state = reinterpret_cast<struct fastcall*>(args[0].As<v8::BigInt>()->Uint64Value());
  } else if (args[0]->IsNumber()) {
    state = reinterpret_cast<struct fastcall*>(static_cast<uint64_t>(args[0].As<v8::Number>()->Value()));
  } else {
    state = reinterpret_cast<struct fastcall*>(Local<Integer>::Cast(args[0])->Value());
  }
  Local<ObjectTemplate> tpl = ObjectTemplate::New(isolate);
  tpl->SetInternalFieldCount(2);
  Local<Object> data = tpl->NewInstance(context).ToLocalChecked();
#if LO_V8_INTERNAL_FIELD_TAG
  data->SetAlignedPointerInInternalField(1, state, v8::kEmbedderDataTypeTagDefault);
#else
  data->SetAlignedPointerInInternalField(1, state);
#endif
  Local<FunctionTemplate> funcTemplate = FunctionTemplate::New(isolate,
    SlowCallback, data, Local<v8::Signature>(), 0, v8::ConstructorBehavior::kThrow,
    v8::SideEffectType::kHasNoSideEffect, 0
  );
  Local<Function> fun =
    funcTemplate->GetFunction(context).ToLocalChecked();
  args.GetReturnValue().Set(fun);
}

#ifdef __linux__

pid_t vexecve (const char* pathname, char* const argv[], char* const envp[]) {
  pid_t pid = vfork();
  if (pid == 0) {
    int rc = execve(pathname, argv, envp);
    exit(rc);
  }
  if (pid == -1) return pid;
  int status = 0;
  int rc = waitpid(pid, &status, 0);
  if (rc == -1) return rc;
  return status;
}

pid_t vfexecve (int fd, char* const argv[], char* const envp[]) {
  pid_t pid = vfork();
  if (pid == 0) {
    int rc = fexecve(fd, argv, envp);
    exit(rc);
  }
  if (pid == -1) return pid;
  int status = 0;
  int rc = waitpid(pid, &status, 0);
  if (rc == -1) return rc;
  return status;
}

#endif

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
  int32_t v2 = (v1_len > 0) ? static_cast<int32_t>(v1_len) : static_cast<int32_t>(v1 ? strlen(v1) : 0);
  int32_t rc = write(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t write_stringFast(void* p, int32_t p0, component_fast_string* const p1) {
  int32_t v0 = p0;
  component_fast_string* const v1 = p1;
  int32_t v2 = p1->length;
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

static void unsetenvSlow(component_args_t* args) {
  size_t v0_len = 0;
  const char* v0 = g_component->arg_string(args, 0, &v0_len);
  int32_t rc = unsetenv(v0);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t unsetenvFast(void* p, component_fast_string* const p0) {
  component_fast_string* const v0 = p0;
  return unsetenv(v0->data);
}
static const component_type_t unsetenv_params[1] = {
  COMPONENT_TYPE_STRING
};
static const component_fast_call_def_t unsetenv_def = {
  "unsetenv",
  reinterpret_cast<void*>(&unsetenvFast),
  unsetenvSlow,
  COMPONENT_TYPE_I32,
  1,
  unsetenv_params,
  true
};

static void sleepSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  sleep(v0);
  g_component->return_void(args);
}

static void sleepFast(void* p, int32_t p0) {
  int32_t v0 = p0;
  sleep(v0);
}
static const component_type_t sleep_params[1] = {
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t sleep_def = {
  "sleep",
  reinterpret_cast<void*>(&sleepFast),
  sleepSlow,
  COMPONENT_TYPE_VOID,
  1,
  sleep_params,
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

static void dupSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  int32_t rc = dup(v0);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t dupFast(void* p, int32_t p0) {
  int32_t v0 = p0;
  return dup(v0);
}
static const component_type_t dup_params[1] = {
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t dup_def = {
  "dup",
  reinterpret_cast<void*>(&dupFast),
  dupSlow,
  COMPONENT_TYPE_I32,
  1,
  dup_params,
  true
};

static void dup2Slow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  int32_t v1 = static_cast<int32_t>(g_component->arg_i32(args, 1));
  int32_t rc = dup2(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t dup2Fast(void* p, int32_t p0, int32_t p1) {
  int32_t v0 = p0;
  int32_t v1 = p1;
  return dup2(v0, v1);
}
static const component_type_t dup2_params[2] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t dup2_def = {
  "dup2",
  reinterpret_cast<void*>(&dup2Fast),
  dup2Slow,
  COMPONENT_TYPE_I32,
  2,
  dup2_params,
  true
};

static void getcwdSlow(component_args_t* args) {
  char* v0 = reinterpret_cast<char*>(g_component->arg_pointer(args, 0));
  int32_t v1 = static_cast<int32_t>(g_component->arg_i32(args, 1));
  void* rc = getcwd(v0, v1);
  g_component->return_pointer(args, (void*)(rc));
}

static void getcwdFast(void* p, uint64_t* p0, int32_t p1, uint64_t* p_ret) {
  char* v0 = reinterpret_cast<char*>(p0);
  int32_t v1 = p1;
  void* r = getcwd(v0, v1);

  p_ret[0] = (uint64_t)r;
}
static const component_type_t getcwd_params[3] = {
  COMPONENT_TYPE_POINTER,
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

static void getsidSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  int32_t rc = getsid(v0);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t getsidFast(void* p, int32_t p0) {
  int32_t v0 = p0;
  return getsid(v0);
}
static const component_type_t getsid_params[1] = {
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t getsid_def = {
  "getsid",
  reinterpret_cast<void*>(&getsidFast),
  getsidSlow,
  COMPONENT_TYPE_I32,
  1,
  getsid_params,
  true
};

static void setsidSlow(component_args_t* args) {

  int32_t rc = setsid();
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t setsidFast(void* p) {

  return setsid();
}
static const component_fast_call_def_t setsid_def = {
  "setsid",
  reinterpret_cast<void*>(&setsidFast),
  setsidSlow,
  COMPONENT_TYPE_I32,
  0,
  nullptr,
  true
};

static void getpgrpSlow(component_args_t* args) {

  int32_t rc = getpgrp();
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t getpgrpFast(void* p) {

  return getpgrp();
}
static const component_fast_call_def_t getpgrp_def = {
  "getpgrp",
  reinterpret_cast<void*>(&getpgrpFast),
  getpgrpSlow,
  COMPONENT_TYPE_I32,
  0,
  nullptr,
  true
};

static void setpgidSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  int32_t v1 = static_cast<int32_t>(g_component->arg_i32(args, 1));
  int32_t rc = setpgid(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t setpgidFast(void* p, int32_t p0, int32_t p1) {
  int32_t v0 = p0;
  int32_t v1 = p1;
  return setpgid(v0, v1);
}
static const component_type_t setpgid_params[2] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t setpgid_def = {
  "setpgid",
  reinterpret_cast<void*>(&setpgidFast),
  setpgidSlow,
  COMPONENT_TYPE_I32,
  2,
  setpgid_params,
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

static void execvpSlow(component_args_t* args) {
  size_t v0_len = 0;
  const char* v0 = g_component->arg_string(args, 0, &v0_len);
  char* const* v1 = reinterpret_cast<char* const*>(g_component->arg_pointer(args, 1));
  int32_t rc = execvp(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t execvpFast(void* p, component_fast_string* const p0, uint64_t* p1) {
  component_fast_string* const v0 = p0;
  char* const* v1 = reinterpret_cast<char* const*>(p1);
  return execvp(v0->data, v1);
}
static const component_type_t execvp_params[2] = {
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t execvp_def = {
  "execvp",
  reinterpret_cast<void*>(&execvpFast),
  execvpSlow,
  COMPONENT_TYPE_I32,
  2,
  execvp_params,
  true
};

static void execveSlow(component_args_t* args) {
  size_t v0_len = 0;
  const char* v0 = g_component->arg_string(args, 0, &v0_len);
  char* const* v1 = reinterpret_cast<char* const*>(g_component->arg_pointer(args, 1));
  char* const* v2 = reinterpret_cast<char* const*>(g_component->arg_pointer(args, 2));
  int32_t rc = execve(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t execveFast(void* p, component_fast_string* const p0, uint64_t* p1, uint64_t* p2) {
  component_fast_string* const v0 = p0;
  char* const* v1 = reinterpret_cast<char* const*>(p1);
  char* const* v2 = reinterpret_cast<char* const*>(p2);
  return execve(v0->data, v1, v2);
}
static const component_type_t execve_params[3] = {
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_BUFFER,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t execve_def = {
  "execve",
  reinterpret_cast<void*>(&execveFast),
  execveSlow,
  COMPONENT_TYPE_I32,
  3,
  execve_params,
  true
};

static void isattySlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  int32_t rc = isatty(v0);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t isattyFast(void* p, int32_t p0) {
  int32_t v0 = p0;
  return isatty(v0);
}
static const component_type_t isatty_params[1] = {
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t isatty_def = {
  "isatty",
  reinterpret_cast<void*>(&isattyFast),
  isattySlow,
  COMPONENT_TYPE_I32,
  1,
  isatty_params,
  true
};

static void tcgetattrSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  struct termios * v1 = reinterpret_cast<struct termios *>(g_component->arg_pointer(args, 1));
  int32_t rc = tcgetattr(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t tcgetattrFast(void* p, int32_t p0, uint64_t* p1) {
  int32_t v0 = p0;
  struct termios * v1 = reinterpret_cast<struct termios *>(p1);
  return tcgetattr(v0, v1);
}
static const component_type_t tcgetattr_params[2] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t tcgetattr_def = {
  "tcgetattr",
  reinterpret_cast<void*>(&tcgetattrFast),
  tcgetattrSlow,
  COMPONENT_TYPE_I32,
  2,
  tcgetattr_params,
  true
};

static void tcsetattrSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  int32_t v1 = static_cast<int32_t>(g_component->arg_i32(args, 1));
  struct termios * v2 = reinterpret_cast<struct termios *>(g_component->arg_pointer(args, 2));
  int32_t rc = tcsetattr(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t tcsetattrFast(void* p, int32_t p0, int32_t p1, uint64_t* p2) {
  int32_t v0 = p0;
  int32_t v1 = p1;
  struct termios * v2 = reinterpret_cast<struct termios *>(p2);
  return tcsetattr(v0, v1, v2);
}
static const component_type_t tcsetattr_params[3] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t tcsetattr_def = {
  "tcsetattr",
  reinterpret_cast<void*>(&tcsetattrFast),
  tcsetattrSlow,
  COMPONENT_TYPE_I32,
  3,
  tcsetattr_params,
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

static void _exitSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  _exit(v0);
  g_component->return_void(args);
}

static void _exitFast(void* p, int32_t p0) {
  int32_t v0 = p0;
  _exit(v0);
}
static const component_type_t _exit_params[1] = {
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t _exit_def = {
  "_exit",
  reinterpret_cast<void*>(&_exitFast),
  _exitSlow,
  COMPONENT_TYPE_VOID,
  1,
  _exit_params,
  true
};

static void sysconfSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  uint32_t rc = sysconf(v0);
  g_component->return_u32(args, static_cast<uint32_t>(rc));
}

static uint32_t sysconfFast(void* p, int32_t p0) {
  int32_t v0 = p0;
  return sysconf(v0);
}
static const component_type_t sysconf_params[1] = {
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t sysconf_def = {
  "sysconf",
  reinterpret_cast<void*>(&sysconfFast),
  sysconfSlow,
  COMPONENT_TYPE_U32,
  1,
  sysconf_params,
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

static void timesSlow(component_args_t* args) {
  struct tms* v0 = reinterpret_cast<struct tms*>(g_component->arg_pointer(args, 0));
  uint32_t rc = times(v0);
  g_component->return_u32(args, static_cast<uint32_t>(rc));
}

static uint32_t timesFast(void* p, uint64_t* p0) {
  struct tms* v0 = reinterpret_cast<struct tms*>(p0);
  return times(v0);
}
static const component_type_t times_params[1] = {
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t times_def = {
  "times",
  reinterpret_cast<void*>(&timesFast),
  timesSlow,
  COMPONENT_TYPE_U32,
  1,
  times_params,
  true
};

static void memmemSlow(component_args_t* args) {
  void* v0 = reinterpret_cast<void*>(g_component->arg_pointer(args, 0));
  uint32_t v1 = static_cast<uint32_t>(g_component->arg_u32(args, 1));
  void* v2 = reinterpret_cast<void*>(g_component->arg_pointer(args, 2));
  uint32_t v3 = static_cast<uint32_t>(g_component->arg_u32(args, 3));
  void* rc = memmem(v0, v1, v2, v3);
  g_component->return_pointer(args, (void*)(rc));
}

static void memmemFast(void* p, uint64_t* p0, uint32_t p1, uint64_t* p2, uint32_t p3, uint64_t* p_ret) {
  void* v0 = reinterpret_cast<void*>(p0);
  uint32_t v1 = p1;
  void* v2 = reinterpret_cast<void*>(p2);
  uint32_t v3 = p3;
  void* r = memmem(v0, v1, v2, v3);

  p_ret[0] = (uint64_t)r;
}
static const component_type_t memmem_params[5] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t memmem_def = {
  "memmem",
  reinterpret_cast<void*>(&memmemFast),
  memmemSlow,
  COMPONENT_TYPE_VOID,
  5,
  memmem_params,
  true
};

static void strnlenSlow(component_args_t* args) {
  const char* v0 = reinterpret_cast<const char*>(g_component->arg_pointer(args, 0));
  uint32_t v1 = static_cast<uint32_t>(g_component->arg_u32(args, 1));
  uint32_t rc = strnlen(v0, v1);
  g_component->return_u32(args, static_cast<uint32_t>(rc));
}

static uint32_t strnlenFast(void* p, uint64_t* p0, uint32_t p1) {
  const char* v0 = reinterpret_cast<const char*>(p0);
  uint32_t v1 = p1;
  return strnlen(v0, v1);
}
static const component_type_t strnlen_params[2] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32
};
static const component_fast_call_def_t strnlen_def = {
  "strnlen",
  reinterpret_cast<void*>(&strnlenFast),
  strnlenSlow,
  COMPONENT_TYPE_U32,
  2,
  strnlen_params,
  true
};

static void symlinkSlow(component_args_t* args) {
  size_t v0_len = 0;
  const char* v0 = g_component->arg_string(args, 0, &v0_len);
  size_t v1_len = 0;
  const char* v1 = g_component->arg_string(args, 1, &v1_len);
  int32_t rc = symlink(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t symlinkFast(void* p, component_fast_string* const p0, component_fast_string* const p1) {
  component_fast_string* const v0 = p0;
  component_fast_string* const v1 = p1;
  return symlink(v0->data, v1->data);
}
static const component_type_t symlink_params[2] = {
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_STRING
};
static const component_fast_call_def_t symlink_def = {
  "symlink",
  reinterpret_cast<void*>(&symlinkFast),
  symlinkSlow,
  COMPONENT_TYPE_I32,
  2,
  symlink_params,
  true
};

static void strnlen_strSlow(component_args_t* args) {
  size_t v0_len = 0;
  const char* v0 = g_component->arg_string(args, 0, &v0_len);
  uint32_t v1 = (v0_len > 0) ? static_cast<uint32_t>(v0_len) : static_cast<uint32_t>(v0 ? strlen(v0) : 0);
  uint32_t rc = strnlen(v0, v1);
  g_component->return_u32(args, static_cast<uint32_t>(rc));
}

static uint32_t strnlen_strFast(void* p, component_fast_string* const p0) {
  component_fast_string* const v0 = p0;
  uint32_t v1 = p0->length;
  return strnlen(v0->data, v1);
}
static const component_type_t strnlen_str_params[2] = {
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_U32
};
static const component_fast_call_def_t strnlen_str_def = {
  "strnlen_str",
  reinterpret_cast<void*>(&strnlen_strFast),
  strnlen_strSlow,
  COMPONENT_TYPE_U32,
  2,
  strnlen_str_params,
  true
};

static void syncSlow(component_args_t* args) {

  sync();
  g_component->return_void(args);
}

static void syncFast(void* p) {

  sync();
}
static const component_fast_call_def_t sync_def = {
  "sync",
  reinterpret_cast<void*>(&syncFast),
  syncSlow,
  COMPONENT_TYPE_VOID,
  0,
  nullptr,
  true
};

static void fastcallSlow(component_args_t* args) {
  struct fastcall* v0 = reinterpret_cast<struct fastcall*>(g_component->arg_pointer(args, 0));
  lo_fastcall(v0);
  g_component->return_void(args);
}

static void fastcallFast(void* p, uint64_t* p0) {
  struct fastcall* v0 = reinterpret_cast<struct fastcall*>(p0);
  lo_fastcall(v0);
}
static const component_type_t fastcall_params[1] = {
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t fastcall_def = {
  "fastcall",
  reinterpret_cast<void*>(&fastcallFast),
  fastcallSlow,
  COMPONENT_TYPE_VOID,
  1,
  fastcall_params,
  true
};

static void isolate_createSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  char** v1 = reinterpret_cast<char**>(g_component->arg_pointer(args, 1));
  size_t v2_len = 0;
  const char* v2 = g_component->arg_string(args, 2, &v2_len);
  uint32_t v3 = static_cast<uint32_t>(g_component->arg_u32(args, 3));
  size_t v4_len = 0;
  const char* v4 = g_component->arg_string(args, 4, &v4_len);
  uint32_t v5 = static_cast<uint32_t>(g_component->arg_u32(args, 5));
  char* v6 = reinterpret_cast<char*>(g_component->arg_pointer(args, 6));
  int32_t v7 = static_cast<int32_t>(g_component->arg_i32(args, 7));
  int32_t v8 = static_cast<int32_t>(g_component->arg_i32(args, 8));
  uint64_t v9 = static_cast<uint64_t>(g_component->arg_u64(args, 9));
  size_t v10_len = 0;
  const char* v10 = g_component->arg_string(args, 10, &v10_len);
  size_t v11_len = 0;
  const char* v11 = g_component->arg_string(args, 11, &v11_len);
  int32_t v12 = static_cast<int32_t>(g_component->arg_i32(args, 12));
  int32_t v13 = static_cast<int32_t>(g_component->arg_i32(args, 13));
  void* v14 = reinterpret_cast<void*>(g_component->arg_pointer(args, 14));
  int32_t rc = lo_create_isolate(v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11, v12, v13, v14);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static void isolate_context_createSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  char** v1 = reinterpret_cast<char**>(g_component->arg_pointer(args, 1));
  size_t v2_len = 0;
  const char* v2 = g_component->arg_string(args, 2, &v2_len);
  uint32_t v3 = static_cast<uint32_t>(g_component->arg_u32(args, 3));
  size_t v4_len = 0;
  const char* v4 = g_component->arg_string(args, 4, &v4_len);
  uint32_t v5 = static_cast<uint32_t>(g_component->arg_u32(args, 5));
  char* v6 = reinterpret_cast<char*>(g_component->arg_pointer(args, 6));
  int32_t v7 = static_cast<int32_t>(g_component->arg_i32(args, 7));
  int32_t v8 = static_cast<int32_t>(g_component->arg_i32(args, 8));
  uint64_t v9 = static_cast<uint64_t>(g_component->arg_u64(args, 9));
  size_t v10_len = 0;
  const char* v10 = g_component->arg_string(args, 10, &v10_len);
  size_t v11_len = 0;
  const char* v11 = g_component->arg_string(args, 11, &v11_len);
  int32_t v12 = static_cast<int32_t>(g_component->arg_i32(args, 12));
  int32_t v13 = static_cast<int32_t>(g_component->arg_i32(args, 13));
  void* v14 = reinterpret_cast<void*>(g_component->arg_pointer(args, 14));
  struct isolate_context* v15 = reinterpret_cast<struct isolate_context*>(g_component->arg_pointer(args, 15));
  lo_create_isolate_context(v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11, v12, v13, v14, v15);
  g_component->return_void(args);
}

static void isolate_context_destroySlow(component_args_t* args) {
  struct isolate_context* v0 = reinterpret_cast<struct isolate_context*>(g_component->arg_pointer(args, 0));
  lo_destroy_isolate_context(v0);
  g_component->return_void(args);
}

static void isolate_context_destroyFast(void* p, uint64_t* p0) {
  struct isolate_context* v0 = reinterpret_cast<struct isolate_context*>(p0);
  lo_destroy_isolate_context(v0);
}
static const component_type_t isolate_context_destroy_params[1] = {
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t isolate_context_destroy_def = {
  "isolate_context_destroy",
  reinterpret_cast<void*>(&isolate_context_destroyFast),
  isolate_context_destroySlow,
  COMPONENT_TYPE_VOID,
  1,
  isolate_context_destroy_params,
  true
};

static void isolate_context_sizeSlow(component_args_t* args) {

  int32_t rc = lo_context_size();
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t isolate_context_sizeFast(void* p) {

  return lo_context_size();
}
static const component_fast_call_def_t isolate_context_size_def = {
  "isolate_context_size",
  reinterpret_cast<void*>(&isolate_context_sizeFast),
  isolate_context_sizeSlow,
  COMPONENT_TYPE_I32,
  0,
  nullptr,
  true
};

static void isolate_startSlow(component_args_t* args) {
  void* v0 = reinterpret_cast<void*>(g_component->arg_pointer(args, 0));
  lo_start_isolate(v0);
  g_component->return_void(args);
}

static void callbackSlow(component_args_t* args) {
  exec_info* v0 = reinterpret_cast<exec_info*>(g_component->arg_pointer(args, 0));
  lo_callback(v0);
  g_component->return_void(args);
}

#ifdef __linux__

static void makedevSlow(component_args_t* args) {
  uint32_t v0 = static_cast<uint32_t>(g_component->arg_u32(args, 0));
  uint32_t v1 = static_cast<uint32_t>(g_component->arg_u32(args, 1));
  uint32_t rc = makedev(v0, v1);
  g_component->return_u32(args, static_cast<uint32_t>(rc));
}

static uint32_t makedevFast(void* p, uint32_t p0, uint32_t p1) {
  uint32_t v0 = p0;
  uint32_t v1 = p1;
  return makedev(v0, v1);
}
static const component_type_t makedev_params[2] = {
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_U32
};
static const component_fast_call_def_t makedev_def = {
  "makedev",
  reinterpret_cast<void*>(&makedevFast),
  makedevSlow,
  COMPONENT_TYPE_U32,
  2,
  makedev_params,
  true
};

static void posix_fadviseSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  uint32_t v1 = static_cast<uint32_t>(g_component->arg_u32(args, 1));
  uint32_t v2 = static_cast<uint32_t>(g_component->arg_u32(args, 2));
  int32_t v3 = static_cast<int32_t>(g_component->arg_i32(args, 3));
  int32_t rc = posix_fadvise(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t posix_fadviseFast(void* p, int32_t p0, uint32_t p1, uint32_t p2, int32_t p3) {
  int32_t v0 = p0;
  uint32_t v1 = p1;
  uint32_t v2 = p2;
  int32_t v3 = p3;
  return posix_fadvise(v0, v1, v2, v3);
}
static const component_type_t posix_fadvise_params[4] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t posix_fadvise_def = {
  "posix_fadvise",
  reinterpret_cast<void*>(&posix_fadviseFast),
  posix_fadviseSlow,
  COMPONENT_TYPE_I32,
  4,
  posix_fadvise_params,
  true
};

static void ioctlSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  uint32_t v1 = static_cast<uint32_t>(g_component->arg_u32(args, 1));
  void* v2 = reinterpret_cast<void*>(g_component->arg_pointer(args, 2));
  int32_t rc = ioctl(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t ioctlFast(void* p, int32_t p0, uint32_t p1, uint64_t* p2) {
  int32_t v0 = p0;
  uint32_t v1 = p1;
  void* v2 = reinterpret_cast<void*>(p2);
  return ioctl(v0, v1, v2);
}
static const component_type_t ioctl_params[3] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t ioctl_def = {
  "ioctl",
  reinterpret_cast<void*>(&ioctlFast),
  ioctlSlow,
  COMPONENT_TYPE_I32,
  3,
  ioctl_params,
  true
};

static void ioctl2Slow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  uint32_t v1 = static_cast<uint32_t>(g_component->arg_u32(args, 1));
  int32_t v2 = static_cast<int32_t>(g_component->arg_i32(args, 2));
  int32_t rc = ioctl(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t ioctl2Fast(void* p, int32_t p0, uint32_t p1, int32_t p2) {
  int32_t v0 = p0;
  uint32_t v1 = p1;
  int32_t v2 = p2;
  return ioctl(v0, v1, v2);
}
static const component_type_t ioctl2_params[3] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t ioctl2_def = {
  "ioctl2",
  reinterpret_cast<void*>(&ioctl2Fast),
  ioctl2Slow,
  COMPONENT_TYPE_I32,
  3,
  ioctl2_params,
  true
};

static void ioctl3Slow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  uint32_t v1 = static_cast<uint32_t>(g_component->arg_u32(args, 1));
  void* v2 = reinterpret_cast<void*>(g_component->arg_pointer(args, 2));
  int32_t rc = ioctl(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t ioctl3Fast(void* p, int32_t p0, uint32_t p1, uint64_t* p2) {
  int32_t v0 = p0;
  uint32_t v1 = p1;
  void* v2 = reinterpret_cast<void*>(p2);
  return ioctl(v0, v1, v2);
}
static const component_type_t ioctl3_params[3] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t ioctl3_def = {
  "ioctl3",
  reinterpret_cast<void*>(&ioctl3Fast),
  ioctl3Slow,
  COMPONENT_TYPE_I32,
  3,
  ioctl3_params,
  true
};

static void rebootSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  int32_t rc = reboot(v0);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t rebootFast(void* p, int32_t p0) {
  int32_t v0 = p0;
  return reboot(v0);
}
static const component_type_t reboot_params[1] = {
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t reboot_def = {
  "reboot",
  reinterpret_cast<void*>(&rebootFast),
  rebootSlow,
  COMPONENT_TYPE_I32,
  1,
  reboot_params,
  true
};

static void getdentsSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  struct dirent* v1 = reinterpret_cast<struct dirent*>(g_component->arg_pointer(args, 1));
  uint32_t v2 = static_cast<uint32_t>(g_component->arg_u32(args, 2));
  uint32_t rc = getdents64(v0, v1, v2);
  g_component->return_u32(args, static_cast<uint32_t>(rc));
}

static uint32_t getdentsFast(void* p, int32_t p0, uint64_t* p1, uint32_t p2) {
  int32_t v0 = p0;
  struct dirent* v1 = reinterpret_cast<struct dirent*>(p1);
  uint32_t v2 = p2;
  return getdents64(v0, v1, v2);
}
static const component_type_t getdents_params[3] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32
};
static const component_fast_call_def_t getdents_def = {
  "getdents",
  reinterpret_cast<void*>(&getdentsFast),
  getdentsSlow,
  COMPONENT_TYPE_U32,
  3,
  getdents_params,
  true
};

static void getaffinitySlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  uint32_t v1 = static_cast<uint32_t>(g_component->arg_u32(args, 1));
  cpu_set_t* v2 = reinterpret_cast<cpu_set_t*>(g_component->arg_pointer(args, 2));
  int32_t rc = sched_getaffinity(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t getaffinityFast(void* p, int32_t p0, uint32_t p1, uint64_t* p2) {
  int32_t v0 = p0;
  uint32_t v1 = p1;
  cpu_set_t* v2 = reinterpret_cast<cpu_set_t*>(p2);
  return sched_getaffinity(v0, v1, v2);
}
static const component_type_t getaffinity_params[3] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t getaffinity_def = {
  "getaffinity",
  reinterpret_cast<void*>(&getaffinityFast),
  getaffinitySlow,
  COMPONENT_TYPE_I32,
  3,
  getaffinity_params,
  true
};

static void copy_file_rangeSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  loff_t* v1 = reinterpret_cast<loff_t*>(g_component->arg_pointer(args, 1));
  int32_t v2 = static_cast<int32_t>(g_component->arg_i32(args, 2));
  loff_t* v3 = reinterpret_cast<loff_t*>(g_component->arg_pointer(args, 3));
  uint32_t v4 = static_cast<uint32_t>(g_component->arg_u32(args, 4));
  uint32_t v5 = static_cast<uint32_t>(g_component->arg_u32(args, 5));
  uint32_t rc = copy_file_range(v0, v1, v2, v3, v4, v5);
  g_component->return_u32(args, static_cast<uint32_t>(rc));
}

static uint32_t copy_file_rangeFast(void* p, int32_t p0, uint64_t* p1, int32_t p2, uint64_t* p3, uint32_t p4, uint32_t p5) {
  int32_t v0 = p0;
  loff_t* v1 = reinterpret_cast<loff_t*>(p1);
  int32_t v2 = p2;
  loff_t* v3 = reinterpret_cast<loff_t*>(p3);
  uint32_t v4 = p4;
  uint32_t v5 = p5;
  return copy_file_range(v0, v1, v2, v3, v4, v5);
}
static const component_type_t copy_file_range_params[6] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_U32
};
static const component_fast_call_def_t copy_file_range_def = {
  "copy_file_range",
  reinterpret_cast<void*>(&copy_file_rangeFast),
  copy_file_rangeSlow,
  COMPONENT_TYPE_U32,
  6,
  copy_file_range_params,
  true
};

static void memfd_createSlow(component_args_t* args) {
  size_t v0_len = 0;
  const char* v0 = g_component->arg_string(args, 0, &v0_len);
  uint32_t v1 = static_cast<uint32_t>(g_component->arg_u32(args, 1));
  int32_t rc = memfd_create(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t memfd_createFast(void* p, component_fast_string* const p0, uint32_t p1) {
  component_fast_string* const v0 = p0;
  uint32_t v1 = p1;
  return memfd_create(v0->data, v1);
}
static const component_type_t memfd_create_params[2] = {
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_U32
};
static const component_fast_call_def_t memfd_create_def = {
  "memfd_create",
  reinterpret_cast<void*>(&memfd_createFast),
  memfd_createSlow,
  COMPONENT_TYPE_I32,
  2,
  memfd_create_params,
  true
};

static void setaffinitySlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  uint32_t v1 = static_cast<uint32_t>(g_component->arg_u32(args, 1));
  cpu_set_t* v2 = reinterpret_cast<cpu_set_t*>(g_component->arg_pointer(args, 2));
  int32_t rc = sched_setaffinity(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t setaffinityFast(void* p, int32_t p0, uint32_t p1, uint64_t* p2) {
  int32_t v0 = p0;
  uint32_t v1 = p1;
  cpu_set_t* v2 = reinterpret_cast<cpu_set_t*>(p2);
  return sched_setaffinity(v0, v1, v2);
}
static const component_type_t setaffinity_params[3] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t setaffinity_def = {
  "setaffinity",
  reinterpret_cast<void*>(&setaffinityFast),
  setaffinitySlow,
  COMPONENT_TYPE_I32,
  3,
  setaffinity_params,
  true
};

static void vforkSlow(component_args_t* args) {

  int32_t rc = vfork();
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t vforkFast(void* p) {

  return vfork();
}
static const component_fast_call_def_t vfork_def = {
  "vfork",
  reinterpret_cast<void*>(&vforkFast),
  vforkSlow,
  COMPONENT_TYPE_I32,
  0,
  nullptr,
  true
};

static void vexecveSlow(component_args_t* args) {
  size_t v0_len = 0;
  const char* v0 = g_component->arg_string(args, 0, &v0_len);
  char* const* v1 = reinterpret_cast<char* const*>(g_component->arg_pointer(args, 1));
  char* const* v2 = reinterpret_cast<char* const*>(g_component->arg_pointer(args, 2));
  int32_t rc = vexecve(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t vexecveFast(void* p, component_fast_string* const p0, uint64_t* p1, uint64_t* p2) {
  component_fast_string* const v0 = p0;
  char* const* v1 = reinterpret_cast<char* const*>(p1);
  char* const* v2 = reinterpret_cast<char* const*>(p2);
  return vexecve(v0->data, v1, v2);
}
static const component_type_t vexecve_params[3] = {
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t vexecve_def = {
  "vexecve",
  reinterpret_cast<void*>(&vexecveFast),
  vexecveSlow,
  COMPONENT_TYPE_I32,
  3,
  vexecve_params,
  true
};

static void vfexecveSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  char* const* v1 = reinterpret_cast<char* const*>(g_component->arg_pointer(args, 1));
  char* const* v2 = reinterpret_cast<char* const*>(g_component->arg_pointer(args, 2));
  int32_t rc = vfexecve(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t vfexecveFast(void* p, int32_t p0, uint64_t* p1, uint64_t* p2) {
  int32_t v0 = p0;
  char* const* v1 = reinterpret_cast<char* const*>(p1);
  char* const* v2 = reinterpret_cast<char* const*>(p2);
  return vfexecve(v0, v1, v2);
}
static const component_type_t vfexecve_params[3] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_BUFFER,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t vfexecve_def = {
  "vfexecve",
  reinterpret_cast<void*>(&vfexecveFast),
  vfexecveSlow,
  COMPONENT_TYPE_I32,
  3,
  vfexecve_params,
  true
};

static void getpagesizeSlow(component_args_t* args) {

  int32_t rc = getpagesize();
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t getpagesizeFast(void* p) {

  return getpagesize();
}
static const component_fast_call_def_t getpagesize_def = {
  "getpagesize",
  reinterpret_cast<void*>(&getpagesizeFast),
  getpagesizeSlow,
  COMPONENT_TYPE_I32,
  0,
  nullptr,
  true
};

static void madviseSlow(component_args_t* args) {
  void* v0 = reinterpret_cast<void*>(g_component->arg_pointer(args, 0));
  uint32_t v1 = static_cast<uint32_t>(g_component->arg_u32(args, 1));
  int32_t v2 = static_cast<int32_t>(g_component->arg_i32(args, 2));
  int32_t rc = madvise(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t madviseFast(void* p, uint64_t* p0, uint32_t p1, int32_t p2) {
  void* v0 = reinterpret_cast<void*>(p0);
  uint32_t v1 = p1;
  int32_t v2 = p2;
  return madvise(v0, v1, v2);
}
static const component_type_t madvise_params[3] = {
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t madvise_def = {
  "madvise",
  reinterpret_cast<void*>(&madviseFast),
  madviseSlow,
  COMPONENT_TYPE_I32,
  3,
  madvise_params,
  true
};

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif


static int init_core(component_env_t* env, component_module_t* target, const component_api_t* component) {
  g_component = component;
  component_module_t* mod = component->create_module(env, "core");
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
  component->set_fast_method(mod, &readlink_def);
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
  component->set_fast_method(mod, &unsetenv_def);
  component->set_fast_method(mod, &sleep_def);
  component->set_fast_method(mod, &usleep_def);
  component->set_fast_method(mod, &dup_def);
  component->set_fast_method(mod, &dup2_def);
  component->set_fast_method(mod, &getcwd_def);
  component->set_fast_method(mod, &getpid_def);
  component->set_fast_method(mod, &getsid_def);
  component->set_fast_method(mod, &setsid_def);
  component->set_fast_method(mod, &getpgrp_def);
  component->set_fast_method(mod, &setpgid_def);
  component->set_fast_method(mod, &fork_def);
  component->set_fast_method(mod, &kill_def);
  component->set_fast_method(mod, &waitpid_def);
  component->set_fast_method(mod, &execvp_def);
  component->set_fast_method(mod, &execve_def);
  component->set_fast_method(mod, &isatty_def);
  component->set_fast_method(mod, &tcgetattr_def);
  component->set_fast_method(mod, &tcsetattr_def);
  component->set_fast_method(mod, &exit_def);
  component->set_fast_method(mod, &_exit_def);
  component->set_fast_method(mod, &sysconf_def);
  component->set_fast_method(mod, &getrusage_def);
  component->set_fast_method(mod, &times_def);
  component->set_fast_method(mod, &memmem_def);
  component->set_fast_method(mod, &strnlen_def);
  component->set_fast_method(mod, &symlink_def);
  component->set_fast_method(mod, &strnlen_str_def);
  component->set_fast_method(mod, &sync_def);
  component->set_method(mod, "bind_fastcall", bind_fastcallSlow);
  component->set_method(mod, "bind_slowcall", bind_slowcallSlow);
  component->set_fast_method(mod, &fastcall_def);
  component->set_method(mod, "isolate_create", isolate_createSlow);
  component->set_method(mod, "isolate_context_create", isolate_context_createSlow);
  component->set_fast_method(mod, &isolate_context_destroy_def);
  component->set_fast_method(mod, &isolate_context_size_def);
  component->set_method(mod, "isolate_start", isolate_startSlow);
  component->set_method(mod, "callback", callbackSlow);

#ifdef __linux__
  component->set_fast_method(mod, &makedev_def);
  component->set_fast_method(mod, &posix_fadvise_def);
  component->set_fast_method(mod, &ioctl_def);
  component->set_fast_method(mod, &ioctl2_def);
  component->set_fast_method(mod, &ioctl3_def);
  component->set_fast_method(mod, &reboot_def);
  component->set_fast_method(mod, &getdents_def);
  component->set_fast_method(mod, &getaffinity_def);
  component->set_fast_method(mod, &copy_file_range_def);
  component->set_fast_method(mod, &memfd_create_def);
  component->set_fast_method(mod, &setaffinity_def);
  component->set_fast_method(mod, &vfork_def);
  component->set_fast_method(mod, &vexecve_def);
  component->set_fast_method(mod, &vfexecve_def);
  component->set_fast_method(mod, &getpagesize_def);
  component->set_fast_method(mod, &madvise_def);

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

#ifdef __linux__
  component->set_constant_u32(mod, "LINUX_REBOOT_CMD_HALT", (uint32_t)(LINUX_REBOOT_CMD_HALT));
  component->set_constant_u32(mod, "LINUX_REBOOT_CMD_POWER_OFF", (uint32_t)(LINUX_REBOOT_CMD_POWER_OFF));
  component->set_constant_u32(mod, "LINUX_REBOOT_CMD_RESTART", (uint32_t)(LINUX_REBOOT_CMD_RESTART));
  component->set_constant_i32(mod, "RB_POWER_OFF", (int32_t)(RB_POWER_OFF));
  component->set_constant_i32(mod, "EINTR", (int32_t)(EINTR));
  component->set_constant_i32(mod, "MFD_CLOEXEC", (int32_t)(MFD_CLOEXEC));
  component->set_constant_i32(mod, "MAP_HUGETLB", (int32_t)(MAP_HUGETLB));
  component->set_constant_i32(mod, "MAP_HUGE_SHIFT", (int32_t)(MAP_HUGE_SHIFT));
  component->set_constant_i32(mod, "MFD_HUGETLB", (int32_t)(MFD_HUGETLB));
  component->set_constant_i32(mod, "MADV_HUGEPAGE", (int32_t)(MADV_HUGEPAGE));
  component->set_constant_i32(mod, "MAP_FIXED", (int32_t)(MAP_FIXED));
  component->set_constant_i32(mod, "POSIX_FADV_SEQUENTIAL", (int32_t)(POSIX_FADV_SEQUENTIAL));
  component->set_constant_i32(mod, "POSIX_FADV_WILLNEED", (int32_t)(POSIX_FADV_WILLNEED));
  component->set_constant_i32(mod, "POSIX_FADV_RANDOM", (int32_t)(POSIX_FADV_RANDOM));
  component->set_constant_i32(mod, "POSIX_FADV_DONTNEED", (int32_t)(POSIX_FADV_DONTNEED));
  component->set_constant_i32(mod, "S_IFLNK", (int32_t)(S_IFLNK));

#endif
#ifdef __MACH__
  component->set_constant_i32(mod, "RTLD_FIRST", (int32_t)(RTLD_FIRST));
  component->set_constant_i64(mod, "RTLD_SELF", (int64_t)(RTLD_SELF));
  component->set_constant_i64(mod, "RTLD_MAIN_ONLY", (int64_t)(RTLD_MAIN_ONLY));
  component->set_constant_i32(mod, "MAP_JIT", (int32_t)(MAP_JIT));

#endif
#ifdef _WIN64

#endif



#ifdef __MACH__
  component->set_constant_u32(mod, "struct_clock_t_size", static_cast<uint32_t>(sizeof(clock_t)));
  component->set_constant_u32(mod, "struct_fastcall_size", static_cast<uint32_t>(sizeof(fastcall)));
  component->set_constant_u32(mod, "struct_struct stat_size", static_cast<uint32_t>(sizeof(struct stat)));
  component->set_constant_u32(mod, "struct_struct timespec_size", static_cast<uint32_t>(sizeof(struct timespec)));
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
  component->set_constant_u32(mod, "struct_fastcall_size", static_cast<uint32_t>(sizeof(fastcall)));
  component->set_constant_u32(mod, "struct_struct stat_size", static_cast<uint32_t>(sizeof(struct stat)));
  component->set_constant_u32(mod, "struct_struct timespec_size", static_cast<uint32_t>(sizeof(struct timespec)));
  component->set_constant_u32(mod, "struct_dev_t_size", static_cast<uint32_t>(sizeof(dev_t)));
  component->set_constant_u32(mod, "struct_ino_t_size", static_cast<uint32_t>(sizeof(ino_t)));
  component->set_constant_u32(mod, "struct_mode_t_size", static_cast<uint32_t>(sizeof(mode_t)));
  component->set_constant_u32(mod, "struct_nlink_t_size", static_cast<uint32_t>(sizeof(nlink_t)));
  component->set_constant_u32(mod, "struct_uid_t_size", static_cast<uint32_t>(sizeof(uid_t)));
  component->set_constant_u32(mod, "struct_gid_t_size", static_cast<uint32_t>(sizeof(gid_t)));
  component->set_constant_u32(mod, "struct_off_t_size", static_cast<uint32_t>(sizeof(off_t)));
  component->set_constant_u32(mod, "struct_blksize_t_size", static_cast<uint32_t>(sizeof(blksize_t)));
  component->set_constant_u32(mod, "struct_blkcnt_t_size", static_cast<uint32_t>(sizeof(blkcnt_t)));
  component->set_constant_u32(mod, "struct_cpu_set_t_size", static_cast<uint32_t>(sizeof(cpu_set_t)));

#endif
#ifdef _WIN64
  component->set_constant_u32(mod, "struct_clock_t_size", static_cast<uint32_t>(sizeof(clock_t)));
  component->set_constant_u32(mod, "struct_fastcall_size", static_cast<uint32_t>(sizeof(fastcall)));
  component->set_constant_u32(mod, "struct_struct stat_size", static_cast<uint32_t>(sizeof(struct stat)));
  component->set_constant_u32(mod, "struct_struct timespec_size", static_cast<uint32_t>(sizeof(struct timespec)));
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
  component->set_submodule(target, "core", mod);

  return 0;
}

COMPONENT_MODULE(core, init_core)


