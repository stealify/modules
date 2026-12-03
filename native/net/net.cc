// [Auto-generated bindings by awesome-os-component]




#include <sys/socket.h>

#include <arpa/inet.h>

#include <sys/un.h>

#include <sys/ioctl.h>

#include <net/if.h>

#include <netinet/tcp.h>

#include <netinet/if_ether.h>

#include <sys/types.h>

#include <unistd.h>

#include <errno.h>


#ifdef __linux__
#include <linux/if_packet.h>
#include <sys/sendfile.h>
#include <linux/if_tun.h>
#endif



#include "binding.h"

static const component_api_t* g_component = nullptr;


#ifdef __linux__

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif


static void socketSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  int32_t v1 = static_cast<int32_t>(g_component->arg_i32(args, 1));
  int32_t v2 = static_cast<int32_t>(g_component->arg_i32(args, 2));
  int32_t rc = socket(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t socketFast(void* p, int32_t p0, int32_t p1, int32_t p2) {
  int32_t v0 = p0;
  int32_t v1 = p1;
  int32_t v2 = p2;
  return socket(v0, v1, v2);
}
static const component_type_t socket_params[3] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t socket_def = {
  "socket",
  reinterpret_cast<void*>(&socketFast),
  socketSlow,
  COMPONENT_TYPE_I32,
  3,
  socket_params,
  true
};

static void socketpairSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  int32_t v1 = static_cast<int32_t>(g_component->arg_i32(args, 1));
  int32_t v2 = static_cast<int32_t>(g_component->arg_i32(args, 2));
  int* v3 = reinterpret_cast<int*>(g_component->arg_pointer(args, 3));
  int32_t rc = socketpair(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t socketpairFast(void* p, int32_t p0, int32_t p1, int32_t p2, uint64_t* p3) {
  int32_t v0 = p0;
  int32_t v1 = p1;
  int32_t v2 = p2;
  int* v3 = reinterpret_cast<int*>(p3);
  return socketpair(v0, v1, v2, v3);
}
static const component_type_t socketpair_params[4] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t socketpair_def = {
  "socketpair",
  reinterpret_cast<void*>(&socketpairFast),
  socketpairSlow,
  COMPONENT_TYPE_I32,
  4,
  socketpair_params,
  true
};

static void setsockoptSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  int32_t v1 = static_cast<int32_t>(g_component->arg_i32(args, 1));
  int32_t v2 = static_cast<int32_t>(g_component->arg_i32(args, 2));
  void* v3 = reinterpret_cast<void*>(g_component->arg_pointer(args, 3));
  int32_t v4 = static_cast<int32_t>(g_component->arg_i32(args, 4));
  int32_t rc = setsockopt(v0, v1, v2, v3, v4);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t setsockoptFast(void* p, int32_t p0, int32_t p1, int32_t p2, uint64_t* p3, int32_t p4) {
  int32_t v0 = p0;
  int32_t v1 = p1;
  int32_t v2 = p2;
  void* v3 = reinterpret_cast<void*>(p3);
  int32_t v4 = p4;
  return setsockopt(v0, v1, v2, v3, v4);
}
static const component_type_t setsockopt_params[5] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_BUFFER,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t setsockopt_def = {
  "setsockopt",
  reinterpret_cast<void*>(&setsockoptFast),
  setsockoptSlow,
  COMPONENT_TYPE_I32,
  5,
  setsockopt_params,
  true
};

static void bindSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  const struct sockaddr* v1 = reinterpret_cast<const struct sockaddr*>(g_component->arg_pointer(args, 1));
  int32_t v2 = static_cast<int32_t>(g_component->arg_i32(args, 2));
  int32_t rc = bind(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t bindFast(void* p, int32_t p0, uint64_t* p1, int32_t p2) {
  int32_t v0 = p0;
  const struct sockaddr* v1 = reinterpret_cast<const struct sockaddr*>(p1);
  int32_t v2 = p2;
  return bind(v0, v1, v2);
}
static const component_type_t bind_params[3] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_BUFFER,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t bind_def = {
  "bind",
  reinterpret_cast<void*>(&bindFast),
  bindSlow,
  COMPONENT_TYPE_I32,
  3,
  bind_params,
  true
};

static void connectSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  const sockaddr* v1 = reinterpret_cast<const sockaddr*>(g_component->arg_pointer(args, 1));
  int32_t v2 = static_cast<int32_t>(g_component->arg_i32(args, 2));
  int32_t rc = connect(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t connectFast(void* p, int32_t p0, uint64_t* p1, int32_t p2) {
  int32_t v0 = p0;
  const sockaddr* v1 = reinterpret_cast<const sockaddr*>(p1);
  int32_t v2 = p2;
  return connect(v0, v1, v2);
}
static const component_type_t connect_params[3] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_BUFFER,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t connect_def = {
  "connect",
  reinterpret_cast<void*>(&connectFast),
  connectSlow,
  COMPONENT_TYPE_I32,
  3,
  connect_params,
  true
};

static void listenSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  int32_t v1 = static_cast<int32_t>(g_component->arg_i32(args, 1));
  int32_t rc = listen(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t listenFast(void* p, int32_t p0, int32_t p1) {
  int32_t v0 = p0;
  int32_t v1 = p1;
  return listen(v0, v1);
}
static const component_type_t listen_params[2] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t listen_def = {
  "listen",
  reinterpret_cast<void*>(&listenFast),
  listenSlow,
  COMPONENT_TYPE_I32,
  2,
  listen_params,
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

static void shutdownSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  int32_t v1 = static_cast<int32_t>(g_component->arg_i32(args, 1));
  int32_t rc = shutdown(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t shutdownFast(void* p, int32_t p0, int32_t p1) {
  int32_t v0 = p0;
  int32_t v1 = p1;
  return shutdown(v0, v1);
}
static const component_type_t shutdown_params[2] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t shutdown_def = {
  "shutdown",
  reinterpret_cast<void*>(&shutdownFast),
  shutdownSlow,
  COMPONENT_TYPE_I32,
  2,
  shutdown_params,
  true
};

static void acceptSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  sockaddr* v1 = reinterpret_cast<sockaddr*>(g_component->arg_pointer(args, 1));
  socklen_t* v2 = reinterpret_cast<socklen_t*>(g_component->arg_pointer(args, 2));
  int32_t rc = accept(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t acceptFast(void* p, int32_t p0, uint64_t* p1, uint64_t* p2) {
  int32_t v0 = p0;
  sockaddr* v1 = reinterpret_cast<sockaddr*>(p1);
  socklen_t* v2 = reinterpret_cast<socklen_t*>(p2);
  return accept(v0, v1, v2);
}
static const component_type_t accept_params[3] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER
};
static const component_fast_call_def_t accept_def = {
  "accept",
  reinterpret_cast<void*>(&acceptFast),
  acceptSlow,
  COMPONENT_TYPE_I32,
  3,
  accept_params,
  true
};

static void sendSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  void* v1 = reinterpret_cast<void*>(g_component->arg_pointer(args, 1));
  uint32_t v2 = static_cast<uint32_t>(g_component->arg_u32(args, 2));
  int32_t v3 = static_cast<int32_t>(g_component->arg_i32(args, 3));
  int32_t rc = send(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t sendFast(void* p, int32_t p0, uint64_t* p1, uint32_t p2, int32_t p3) {
  int32_t v0 = p0;
  void* v1 = reinterpret_cast<void*>(p1);
  uint32_t v2 = p2;
  int32_t v3 = p3;
  return send(v0, v1, v2, v3);
}
static const component_type_t send_params[4] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_BUFFER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t send_def = {
  "send",
  reinterpret_cast<void*>(&sendFast),
  sendSlow,
  COMPONENT_TYPE_I32,
  4,
  send_params,
  true
};

static void send_stringSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  size_t v1_len = 0;
  const char* v1 = g_component->arg_string(args, 1, &v1_len);
  uint32_t v2 = (v1_len > 0) ? static_cast<uint32_t>(v1_len) : static_cast<uint32_t>(v1 ? strlen(v1) : 0);
  int32_t v3 = 0;
  int32_t rc = send(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t send_stringFast(void* p, int32_t p0, component_fast_string* const p1, int32_t p3) {
  int32_t v0 = p0;
  component_fast_string* const v1 = p1;
  uint32_t v2 = p1->length;
  int32_t v3 = 0;
  return send(v0, v1->data, v2, v3);
}
static const component_type_t send_string_params[4] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t send_string_def = {
  "send_string",
  reinterpret_cast<void*>(&send_stringFast),
  send_stringSlow,
  COMPONENT_TYPE_I32,
  4,
  send_string_params,
  true
};

static void send2Slow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  void* v1 = reinterpret_cast<void*>(g_component->arg_pointer(args, 1));
  uint32_t v2 = static_cast<uint32_t>(g_component->arg_u32(args, 2));
  int32_t v3 = static_cast<int32_t>(g_component->arg_i32(args, 3));
  int32_t rc = send(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t send2Fast(void* p, int32_t p0, uint64_t* p1, uint32_t p2, int32_t p3) {
  int32_t v0 = p0;
  void* v1 = reinterpret_cast<void*>(p1);
  uint32_t v2 = p2;
  int32_t v3 = p3;
  return send(v0, v1, v2, v3);
}
static const component_type_t send2_params[4] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t send2_def = {
  "send2",
  reinterpret_cast<void*>(&send2Fast),
  send2Slow,
  COMPONENT_TYPE_I32,
  4,
  send2_params,
  true
};

static void sendtoSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  void* v1 = reinterpret_cast<void*>(g_component->arg_pointer(args, 1));
  uint32_t v2 = static_cast<uint32_t>(g_component->arg_u32(args, 2));
  int32_t v3 = static_cast<int32_t>(g_component->arg_i32(args, 3));
  const struct sockaddr* v4 = reinterpret_cast<const struct sockaddr*>(g_component->arg_pointer(args, 4));
  uint32_t v5 = static_cast<uint32_t>(g_component->arg_u32(args, 5));
  int32_t rc = sendto(v0, v1, v2, v3, v4, v5);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t sendtoFast(void* p, int32_t p0, uint64_t* p1, uint32_t p2, int32_t p3, uint64_t* p4, uint32_t p5) {
  int32_t v0 = p0;
  void* v1 = reinterpret_cast<void*>(p1);
  uint32_t v2 = p2;
  int32_t v3 = p3;
  const struct sockaddr* v4 = reinterpret_cast<const struct sockaddr*>(p4);
  uint32_t v5 = p5;
  return sendto(v0, v1, v2, v3, v4, v5);
}
static const component_type_t sendto_params[6] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_BUFFER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_BUFFER,
  COMPONENT_TYPE_U32
};
static const component_fast_call_def_t sendto_def = {
  "sendto",
  reinterpret_cast<void*>(&sendtoFast),
  sendtoSlow,
  COMPONENT_TYPE_I32,
  6,
  sendto_params,
  true
};

static void recvSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  void* v1 = reinterpret_cast<void*>(g_component->arg_pointer(args, 1));
  uint32_t v2 = static_cast<uint32_t>(g_component->arg_u32(args, 2));
  int32_t v3 = static_cast<int32_t>(g_component->arg_i32(args, 3));
  int32_t rc = recv(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t recvFast(void* p, int32_t p0, uint64_t* p1, uint32_t p2, int32_t p3) {
  int32_t v0 = p0;
  void* v1 = reinterpret_cast<void*>(p1);
  uint32_t v2 = p2;
  int32_t v3 = p3;
  return recv(v0, v1, v2, v3);
}
static const component_type_t recv_params[4] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_BUFFER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t recv_def = {
  "recv",
  reinterpret_cast<void*>(&recvFast),
  recvSlow,
  COMPONENT_TYPE_I32,
  4,
  recv_params,
  true
};

static void recv2Slow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  void* v1 = reinterpret_cast<void*>(g_component->arg_pointer(args, 1));
  uint32_t v2 = static_cast<uint32_t>(g_component->arg_u32(args, 2));
  int32_t v3 = static_cast<int32_t>(g_component->arg_i32(args, 3));
  int32_t rc = recv(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t recv2Fast(void* p, int32_t p0, uint64_t* p1, uint32_t p2, int32_t p3) {
  int32_t v0 = p0;
  void* v1 = reinterpret_cast<void*>(p1);
  uint32_t v2 = p2;
  int32_t v3 = p3;
  return recv(v0, v1, v2, v3);
}
static const component_type_t recv2_params[4] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t recv2_def = {
  "recv2",
  reinterpret_cast<void*>(&recv2Fast),
  recv2Slow,
  COMPONENT_TYPE_I32,
  4,
  recv2_params,
  true
};

static void recvfromSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  void* v1 = reinterpret_cast<void*>(g_component->arg_pointer(args, 1));
  uint32_t v2 = static_cast<uint32_t>(g_component->arg_u32(args, 2));
  int32_t v3 = static_cast<int32_t>(g_component->arg_i32(args, 3));
  struct sockaddr* v4 = reinterpret_cast<struct sockaddr*>(g_component->arg_pointer(args, 4));
  socklen_t* v5 = reinterpret_cast<socklen_t*>(g_component->arg_pointer(args, 5));
  int32_t rc = recvfrom(v0, v1, v2, v3, v4, v5);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t recvfromFast(void* p, int32_t p0, uint64_t* p1, uint32_t p2, int32_t p3, uint64_t* p4, uint64_t* p5) {
  int32_t v0 = p0;
  void* v1 = reinterpret_cast<void*>(p1);
  uint32_t v2 = p2;
  int32_t v3 = p3;
  struct sockaddr* v4 = reinterpret_cast<struct sockaddr*>(p4);
  socklen_t* v5 = reinterpret_cast<socklen_t*>(p5);
  return recvfrom(v0, v1, v2, v3, v4, v5);
}
static const component_type_t recvfrom_params[6] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_BUFFER,
  COMPONENT_TYPE_U32,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_BUFFER,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t recvfrom_def = {
  "recvfrom",
  reinterpret_cast<void*>(&recvfromFast),
  recvfromSlow,
  COMPONENT_TYPE_I32,
  6,
  recvfrom_params,
  true
};

static void sendmsgSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  const msghdr* v1 = reinterpret_cast<const msghdr*>(g_component->arg_pointer(args, 1));
  int32_t v2 = static_cast<int32_t>(g_component->arg_i32(args, 2));
  int32_t rc = sendmsg(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t sendmsgFast(void* p, int32_t p0, uint64_t* p1, int32_t p2) {
  int32_t v0 = p0;
  const msghdr* v1 = reinterpret_cast<const msghdr*>(p1);
  int32_t v2 = p2;
  return sendmsg(v0, v1, v2);
}
static const component_type_t sendmsg_params[3] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_BUFFER,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t sendmsg_def = {
  "sendmsg",
  reinterpret_cast<void*>(&sendmsgFast),
  sendmsgSlow,
  COMPONENT_TYPE_I32,
  3,
  sendmsg_params,
  true
};

static void recvmsgSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  msghdr* v1 = reinterpret_cast<msghdr*>(g_component->arg_pointer(args, 1));
  uint32_t v2 = static_cast<uint32_t>(g_component->arg_u32(args, 2));
  int32_t rc = recvmsg(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t recvmsgFast(void* p, int32_t p0, uint64_t* p1, uint32_t p2) {
  int32_t v0 = p0;
  msghdr* v1 = reinterpret_cast<msghdr*>(p1);
  uint32_t v2 = p2;
  return recvmsg(v0, v1, v2);
}
static const component_type_t recvmsg_params[3] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_BUFFER,
  COMPONENT_TYPE_U32
};
static const component_fast_call_def_t recvmsg_def = {
  "recvmsg",
  reinterpret_cast<void*>(&recvmsgFast),
  recvmsgSlow,
  COMPONENT_TYPE_I32,
  3,
  recvmsg_params,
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

static void getsocknameSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  struct sockaddr* v1 = reinterpret_cast<struct sockaddr*>(g_component->arg_pointer(args, 1));
  socklen_t* v2 = reinterpret_cast<socklen_t*>(g_component->arg_pointer(args, 2));
  int32_t rc = getsockname(v0, v1, v2);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t getsocknameFast(void* p, int32_t p0, uint64_t* p1, uint64_t* p2) {
  int32_t v0 = p0;
  struct sockaddr* v1 = reinterpret_cast<struct sockaddr*>(p1);
  socklen_t* v2 = reinterpret_cast<socklen_t*>(p2);
  return getsockname(v0, v1, v2);
}
static const component_type_t getsockname_params[3] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_BUFFER,
  COMPONENT_TYPE_U32ARRAY
};
static const component_fast_call_def_t getsockname_def = {
  "getsockname",
  reinterpret_cast<void*>(&getsocknameFast),
  getsocknameSlow,
  COMPONENT_TYPE_I32,
  3,
  getsockname_params,
  true
};

static void getsockoptSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  int32_t v1 = static_cast<int32_t>(g_component->arg_i32(args, 1));
  int32_t v2 = static_cast<int32_t>(g_component->arg_i32(args, 2));
  void* v3 = reinterpret_cast<void*>(g_component->arg_pointer(args, 3));
  socklen_t* v4 = reinterpret_cast<socklen_t*>(g_component->arg_pointer(args, 4));
  int32_t rc = getsockopt(v0, v1, v2, v3, v4);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t getsockoptFast(void* p, int32_t p0, int32_t p1, int32_t p2, uint64_t* p3, uint64_t* p4) {
  int32_t v0 = p0;
  int32_t v1 = p1;
  int32_t v2 = p2;
  void* v3 = reinterpret_cast<void*>(p3);
  socklen_t* v4 = reinterpret_cast<socklen_t*>(p4);
  return getsockopt(v0, v1, v2, v3, v4);
}
static const component_type_t getsockopt_params[5] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_U32ARRAY,
  COMPONENT_TYPE_U32ARRAY
};
static const component_fast_call_def_t getsockopt_def = {
  "getsockopt",
  reinterpret_cast<void*>(&getsockoptFast),
  getsockoptSlow,
  COMPONENT_TYPE_I32,
  5,
  getsockopt_params,
  true
};

#ifdef __linux__

static void recvmmsgSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  struct mmsghdr* v1 = reinterpret_cast<struct mmsghdr*>(g_component->arg_pointer(args, 1));
  int32_t v2 = static_cast<int32_t>(g_component->arg_i32(args, 2));
  int32_t v3 = static_cast<int32_t>(g_component->arg_i32(args, 3));
  struct timespec* v4 = reinterpret_cast<struct timespec*>(g_component->arg_pointer(args, 4));
  int32_t rc = recvmmsg(v0, v1, v2, v3, v4);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t recvmmsgFast(void* p, int32_t p0, uint64_t* p1, int32_t p2, int32_t p3, uint64_t* p4) {
  int32_t v0 = p0;
  struct mmsghdr* v1 = reinterpret_cast<struct mmsghdr*>(p1);
  int32_t v2 = p2;
  int32_t v3 = p3;
  struct timespec* v4 = reinterpret_cast<struct timespec*>(p4);
  return recvmmsg(v0, v1, v2, v3, v4);
}
static const component_type_t recvmmsg_params[5] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_BUFFER,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_BUFFER
};
static const component_fast_call_def_t recvmmsg_def = {
  "recvmmsg",
  reinterpret_cast<void*>(&recvmmsgFast),
  recvmmsgSlow,
  COMPONENT_TYPE_I32,
  5,
  recvmmsg_params,
  true
};

static void sendmmsgSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  struct mmsghdr* v1 = reinterpret_cast<struct mmsghdr*>(g_component->arg_pointer(args, 1));
  int32_t v2 = static_cast<int32_t>(g_component->arg_i32(args, 2));
  int32_t v3 = static_cast<int32_t>(g_component->arg_i32(args, 3));
  int32_t rc = sendmmsg(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t sendmmsgFast(void* p, int32_t p0, uint64_t* p1, int32_t p2, int32_t p3) {
  int32_t v0 = p0;
  struct mmsghdr* v1 = reinterpret_cast<struct mmsghdr*>(p1);
  int32_t v2 = p2;
  int32_t v3 = p3;
  return sendmmsg(v0, v1, v2, v3);
}
static const component_type_t sendmmsg_params[4] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_BUFFER,
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t sendmmsg_def = {
  "sendmmsg",
  reinterpret_cast<void*>(&sendmmsgFast),
  sendmmsgSlow,
  COMPONENT_TYPE_I32,
  4,
  sendmmsg_params,
  true
};

static void pipe2Slow(component_args_t* args) {
  int* v0 = reinterpret_cast<int*>(g_component->arg_pointer(args, 0));
  int32_t v1 = static_cast<int32_t>(g_component->arg_i32(args, 1));
  int32_t rc = pipe2(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t pipe2Fast(void* p, uint64_t* p0, int32_t p1) {
  int* v0 = reinterpret_cast<int*>(p0);
  int32_t v1 = p1;
  return pipe2(v0, v1);
}
static const component_type_t pipe2_params[2] = {
  COMPONENT_TYPE_U32ARRAY,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t pipe2_def = {
  "pipe2",
  reinterpret_cast<void*>(&pipe2Fast),
  pipe2Slow,
  COMPONENT_TYPE_I32,
  2,
  pipe2_params,
  true
};

static void accept4Slow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  sockaddr* v1 = reinterpret_cast<sockaddr*>(g_component->arg_pointer(args, 1));
  socklen_t* v2 = reinterpret_cast<socklen_t*>(g_component->arg_pointer(args, 2));
  int32_t v3 = static_cast<int32_t>(g_component->arg_i32(args, 3));
  int32_t rc = accept4(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t accept4Fast(void* p, int32_t p0, uint64_t* p1, uint64_t* p2, int32_t p3) {
  int32_t v0 = p0;
  sockaddr* v1 = reinterpret_cast<sockaddr*>(p1);
  socklen_t* v2 = reinterpret_cast<socklen_t*>(p2);
  int32_t v3 = p3;
  return accept4(v0, v1, v2, v3);
}
static const component_type_t accept4_params[4] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_POINTER,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t accept4_def = {
  "accept4",
  reinterpret_cast<void*>(&accept4Fast),
  accept4Slow,
  COMPONENT_TYPE_I32,
  4,
  accept4_params,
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

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif


static int init_net(component_env_t* env, component_module_t* target, const component_api_t* component) {
  g_component = component;
  component_module_t* mod = component->create_module(env, "net");
  component->set_fast_method(mod, &socket_def);
  component->set_fast_method(mod, &socketpair_def);
  component->set_fast_method(mod, &setsockopt_def);
  component->set_fast_method(mod, &bind_def);
  component->set_fast_method(mod, &connect_def);
  component->set_fast_method(mod, &listen_def);
  component->set_fast_method(mod, &close_def);
  component->set_fast_method(mod, &shutdown_def);
  component->set_fast_method(mod, &accept_def);
  component->set_fast_method(mod, &send_def);
  component->set_fast_method(mod, &send_string_def);
  component->set_fast_method(mod, &send2_def);
  component->set_fast_method(mod, &sendto_def);
  component->set_fast_method(mod, &recv_def);
  component->set_fast_method(mod, &recv2_def);
  component->set_fast_method(mod, &recvfrom_def);
  component->set_fast_method(mod, &sendmsg_def);
  component->set_fast_method(mod, &recvmsg_def);
  component->set_fast_method(mod, &read_def);
  component->set_fast_method(mod, &write_string_def);
  component->set_fast_method(mod, &write_def);
  component->set_fast_method(mod, &dup2_def);
  component->set_fast_method(mod, &getsockname_def);
  component->set_fast_method(mod, &getsockopt_def);

#ifdef __linux__
  component->set_fast_method(mod, &recvmmsg_def);
  component->set_fast_method(mod, &sendmmsg_def);
  component->set_fast_method(mod, &pipe2_def);
  component->set_fast_method(mod, &accept4_def);
  component->set_fast_method(mod, &ioctl_def);
  component->set_fast_method(mod, &ioctl2_def);
  component->set_fast_method(mod, &ioctl3_def);

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif
  component->set_constant_i32(mod, "EINPROGRESS", (int32_t)(EINPROGRESS));
  component->set_constant_i32(mod, "EAGAIN", (int32_t)(EAGAIN));
  component->set_constant_i32(mod, "AF_INET", (int32_t)(AF_INET));
  component->set_constant_i32(mod, "AF_UNIX", (int32_t)(AF_UNIX));
  component->set_constant_i32(mod, "AF_VSOCK", (int32_t)(AF_VSOCK));
  component->set_constant_i32(mod, "SOCK_STREAM", (int32_t)(SOCK_STREAM));
  component->set_constant_i32(mod, "SOL_SOCKET", (int32_t)(SOL_SOCKET));
  component->set_constant_i32(mod, "SO_REUSEPORT", (int32_t)(SO_REUSEPORT));
  component->set_constant_i32(mod, "SOMAXCONN", (int32_t)(SOMAXCONN));
  component->set_constant_i32(mod, "MSG_NOSIGNAL", (int32_t)(MSG_NOSIGNAL));
  component->set_constant_i32(mod, "SOCK_DGRAM", (int32_t)(SOCK_DGRAM));
  component->set_constant_i32(mod, "SOCK_RAW", (int32_t)(SOCK_RAW));
  component->set_constant_i32(mod, "SIOCGIFADDR", (int32_t)(SIOCGIFADDR));
  component->set_constant_i32(mod, "IPPROTO_RAW", (int32_t)(IPPROTO_RAW));
  component->set_constant_i32(mod, "SIOCSIFFLAGS", (int32_t)(SIOCSIFFLAGS));
  component->set_constant_i32(mod, "SIOCSIFADDR", (int32_t)(SIOCSIFADDR));
  component->set_constant_i32(mod, "SIOCSIFNETMASK", (int32_t)(SIOCSIFNETMASK));
  component->set_constant_i64(mod, "SOCKADDR_LEN", static_cast<int64_t>(16));
  component->set_constant_i32(mod, "TCP_NODELAY", (int32_t)(TCP_NODELAY));
  component->set_constant_i32(mod, "SO_REUSEADDR", (int32_t)(SO_REUSEADDR));
  component->set_constant_i32(mod, "IPPROTO_TCP", (int32_t)(IPPROTO_TCP));
  component->set_constant_i32(mod, "SO_KEEPALIVE", (int32_t)(SO_KEEPALIVE));
  component->set_constant_i32(mod, "INADDR_ANY", (int32_t)(INADDR_ANY));
  component->set_constant_i32(mod, "IPPROTO_IP", (int32_t)(IPPROTO_IP));
  component->set_constant_i32(mod, "IP_ADD_MEMBERSHIP", (int32_t)(IP_ADD_MEMBERSHIP));
  component->set_constant_i32(mod, "SHUT_WR", (int32_t)(SHUT_WR));
  component->set_constant_i32(mod, "SHUT_RDWR", (int32_t)(SHUT_RDWR));

#ifdef __linux__
  component->set_constant_i32(mod, "SOCK_NONBLOCK", (int32_t)(SOCK_NONBLOCK));
  component->set_constant_i32(mod, "SOCK_CLOEXEC", (int32_t)(SOCK_CLOEXEC));
  component->set_constant_i32(mod, "PF_PACKET", (int32_t)(PF_PACKET));
  component->set_constant_i32(mod, "ETH_P_ALL", (int32_t)(ETH_P_ALL));
  component->set_constant_i32(mod, "ETH_P_ARP", (int32_t)(ETH_P_ARP));
  component->set_constant_i32(mod, "SIOCGIFHWADDR", (int32_t)(SIOCGIFHWADDR));
  component->set_constant_i32(mod, "SIOCGIFINDEX", (int32_t)(SIOCGIFINDEX));
  component->set_constant_i32(mod, "IFF_TUN", (int32_t)(IFF_TUN));
  component->set_constant_i32(mod, "IFF_TAP", (int32_t)(IFF_TAP));
  component->set_constant_i32(mod, "IFF_NO_PI", (int32_t)(IFF_NO_PI));
  component->set_constant_i32(mod, "IFF_UP", (int32_t)(IFF_UP));
  component->set_constant_i32(mod, "TUNSETIFF", (int32_t)(TUNSETIFF));
  component->set_constant_i32(mod, "TUNSETPERSIST", (int32_t)(TUNSETPERSIST));
  component->set_constant_i32(mod, "TCP_CORK", (int32_t)(TCP_CORK));
  component->set_constant_i32(mod, "SOCK_SEQPACKET", (int32_t)(SOCK_SEQPACKET));

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif



#ifdef __MACH__
  component->set_constant_u32(mod, "struct_ip_mreq_size", static_cast<uint32_t>(sizeof(ip_mreq)));
  component->set_constant_u32(mod, "struct_sockaddr_un_size", static_cast<uint32_t>(sizeof(sockaddr_un)));
  component->set_constant_u32(mod, "struct_sockaddr_in_size", static_cast<uint32_t>(sizeof(sockaddr_in)));

#endif
#ifdef __linux__
  component->set_constant_u32(mod, "struct_ip_mreq_size", static_cast<uint32_t>(sizeof(ip_mreq)));
  component->set_constant_u32(mod, "struct_sockaddr_un_size", static_cast<uint32_t>(sizeof(sockaddr_un)));
  component->set_constant_u32(mod, "struct_sockaddr_in_size", static_cast<uint32_t>(sizeof(sockaddr_in)));

#endif
#ifdef _WIN64
  component->set_constant_u32(mod, "struct_ip_mreq_size", static_cast<uint32_t>(sizeof(ip_mreq)));
  component->set_constant_u32(mod, "struct_sockaddr_un_size", static_cast<uint32_t>(sizeof(sockaddr_un)));
  component->set_constant_u32(mod, "struct_sockaddr_in_size", static_cast<uint32_t>(sizeof(sockaddr_in)));

#endif
  component->set_submodule(target, "net", mod);

  return 0;
}

COMPONENT_MODULE(net, init_net)


