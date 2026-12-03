// [Auto-generated bindings by awesome-os-component]










#include "binding.h"

static const component_api_t* g_component = nullptr;


#include <unistd.h>
#include <sys/un.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <linux/if_tun.h>
#include <linux/rtnetlink.h>
#include <errno.h>
#include <netdb.h>

#define INET_ADDRLEN 4
#define INET6_ADDRLEN 16

int string_to_ip (const char *string, struct sockaddr_storage *ss) {
  struct addrinfo hints, *ai;
  int ret;
  if (ss == NULL) {
    return -EFAULT;
  }
  memset(&hints, 0, sizeof(hints));
  hints.ai_family = AF_UNSPEC;
  hints.ai_flags = AI_NUMERICHOST;
  hints.ai_socktype = SOCK_DGRAM;
  ret = getaddrinfo(string, NULL, &hints, &ai);
  if (ret == 0) {
    memcpy(ss, ai->ai_addr, ai->ai_addrlen);
    freeaddrinfo(ai);
  } else {
    ret = (ret == EAI_SYSTEM) ? -errno : -EINVAL;
  }
  return ret;
}

int set_address (int action, const char *name, const char *address, int prefixlen) {
  int ifindex, s, len, ret;
  struct sockaddr_storage ss;
  void *addr;
  size_t addrlen;
  struct {
    struct nlmsghdr n;
    struct ifaddrmsg r;
    char attrbuf[NLMSG_ALIGN(sizeof(struct nlmsghdr)) +
      NLMSG_ALIGN(sizeof(struct rtattr)) +
      NLMSG_ALIGN(INET6_ADDRLEN)];
  } req;
  struct rtattr *rta;
  struct nlmsghdr *nh;
  struct nlmsgerr *err;
  char buf[NLMSG_ALIGN(sizeof(struct nlmsghdr)) +
    NLMSG_ALIGN(sizeof(struct nlmsgerr)) +
    NLMSG_ALIGN(sizeof(struct nlmsghdr))];
  ifindex = if_nametoindex(name);
  if (ifindex == 0) {
    return -errno;
  }
  ret = string_to_ip(address, &ss);
  if (ret) {
      return ret;
  }
  if (ss.ss_family == AF_INET) {
    struct sockaddr_in *sin = (struct sockaddr_in *) &ss;
    addr = &sin->sin_addr;
    addrlen = INET_ADDRLEN;
  } else if (ss.ss_family == AF_INET6) {
    struct sockaddr_in6 *sin6 = (struct sockaddr_in6 *) &ss;
    addr = &sin6->sin6_addr;
    addrlen = INET6_ADDRLEN;
  } else {
    return -EAFNOSUPPORT;
  }
  memset(&req, 0, sizeof(req));
  req.n.nlmsg_len = NLMSG_LENGTH(sizeof(req.r));
  req.n.nlmsg_type = action;
  req.n.nlmsg_flags = NLM_F_REQUEST | NLM_F_ACK;
  req.n.nlmsg_pid = getpid();
  req.r.ifa_family = ss.ss_family;
  req.r.ifa_prefixlen = prefixlen;
  req.r.ifa_index = ifindex;
  rta = (struct rtattr *) (((char *) &req) + NLMSG_ALIGN(req.n.nlmsg_len));
  rta->rta_type = IFA_LOCAL;
  rta->rta_len = RTA_LENGTH(addrlen);
  req.n.nlmsg_len = NLMSG_ALIGN(req.n.nlmsg_len) + RTA_LENGTH(addrlen);
  memcpy(RTA_DATA(rta), addr, addrlen);
  s = socket(PF_NETLINK, SOCK_RAW | SOCK_CLOEXEC, NETLINK_ROUTE);
  if (send(s, &req, req.n.nlmsg_len, 0) < 0) {
    close(s);
    return -errno;
  }
  len = recv(s, buf, sizeof(buf), 0);
  close(s);
  if (len < 0) {
    return -errno;
  }
  nh = (struct nlmsghdr *) buf;
  if (!NLMSG_OK(nh, (unsigned) len) || nh->nlmsg_type != NLMSG_ERROR) {
    return -EINVAL;
  }
  err = (struct nlmsgerr*)NLMSG_DATA(nh);
  return err->error;
}

int device_up (int fd, const char* name) {
  struct ifreq ifr;
  memset(&ifr, 0, sizeof(ifr));
  strncpy(ifr.ifr_name, name, sizeof(ifr.ifr_name));
  ifr.ifr_flags = IFF_UP;
  return ioctl(fd, SIOCSIFFLAGS, (void*)&ifr);
}

int device_down (int fd, const char* name) {
  struct ifreq ifr;
  memset(&ifr, 0, sizeof(ifr));
  strncpy(ifr.ifr_name, name, sizeof(ifr.ifr_name));
  ifr.ifr_flags = 0;
  return ioctl(fd, SIOCSIFFLAGS, (void*)&ifr);
}


#ifdef __linux__

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif


static void set_addressSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  size_t v1_len = 0;
  const char* v1 = g_component->arg_string(args, 1, &v1_len);
  size_t v2_len = 0;
  const char* v2 = g_component->arg_string(args, 2, &v2_len);
  int32_t v3 = static_cast<int32_t>(g_component->arg_i32(args, 3));
  int32_t rc = set_address(v0, v1, v2, v3);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t set_addressFast(void* p, int32_t p0, component_fast_string* const p1, component_fast_string* const p2, int32_t p3) {
  int32_t v0 = p0;
  component_fast_string* const v1 = p1;
  component_fast_string* const v2 = p2;
  int32_t v3 = p3;
  return set_address(v0, v1->data, v2->data, v3);
}
static const component_type_t set_address_params[4] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_STRING,
  COMPONENT_TYPE_I32
};
static const component_fast_call_def_t set_address_def = {
  "set_address",
  reinterpret_cast<void*>(&set_addressFast),
  set_addressSlow,
  COMPONENT_TYPE_I32,
  4,
  set_address_params,
  true
};

static void device_upSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  size_t v1_len = 0;
  const char* v1 = g_component->arg_string(args, 1, &v1_len);
  int32_t rc = device_up(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t device_upFast(void* p, int32_t p0, component_fast_string* const p1) {
  int32_t v0 = p0;
  component_fast_string* const v1 = p1;
  return device_up(v0, v1->data);
}
static const component_type_t device_up_params[2] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_STRING
};
static const component_fast_call_def_t device_up_def = {
  "device_up",
  reinterpret_cast<void*>(&device_upFast),
  device_upSlow,
  COMPONENT_TYPE_I32,
  2,
  device_up_params,
  true
};

static void device_downSlow(component_args_t* args) {
  int32_t v0 = static_cast<int32_t>(g_component->arg_i32(args, 0));
  size_t v1_len = 0;
  const char* v1 = g_component->arg_string(args, 1, &v1_len);
  int32_t rc = device_down(v0, v1);
  g_component->return_i32(args, static_cast<int32_t>(rc));
}

static int32_t device_downFast(void* p, int32_t p0, component_fast_string* const p1) {
  int32_t v0 = p0;
  component_fast_string* const v1 = p1;
  return device_down(v0, v1->data);
}
static const component_type_t device_down_params[2] = {
  COMPONENT_TYPE_I32,
  COMPONENT_TYPE_STRING
};
static const component_fast_call_def_t device_down_def = {
  "device_down",
  reinterpret_cast<void*>(&device_downFast),
  device_downSlow,
  COMPONENT_TYPE_I32,
  2,
  device_down_params,
  true
};

#ifdef __linux__

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif


static int init_netlink(component_env_t* env, component_module_t* target, const component_api_t* component) {
  g_component = component;
  component_module_t* mod = component->create_module(env, "netlink");
  component->set_fast_method(mod, &set_address_def);
  component->set_fast_method(mod, &device_up_def);
  component->set_fast_method(mod, &device_down_def);

#ifdef __linux__

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif
  component->set_constant_i32(mod, "RTM_NEWADDR", (int32_t)(RTM_NEWADDR));
  component->set_constant_i32(mod, "RTM_DELADDR", (int32_t)(RTM_DELADDR));

#ifdef __linux__

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif



#ifdef __MACH__

#endif
#ifdef __linux__

#endif
#ifdef _WIN64

#endif
  component->set_submodule(target, "netlink", mod);

  return 0;
}

COMPONENT_MODULE(netlink, init_netlink)


