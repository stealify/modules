/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * stealify/modules/native/net/net.cc — Sockets & DNS Module (`stealify-net.dll`).
 * 4-symbol `B8G_STEALIFY_ABI` over WinSock2 (op=1 RESOLVE, 2 CONNECT, 3 SEND, 4 RECV, 5 CLOSE, 6 UDP_LOOPBACK).
 */

#include "b8g-stealify-abi.h"
#include <cstdint>
#include <cstdio>
#include <cstring>

#if defined(_WIN32)
  #define WIN32_LEAN_AND_MEAN
  #include <winsock2.h>
  #include <ws2tcpip.h>
#endif

struct stealify_net_arena_t {
  uint32_t magic;        /* [0] */
  uint32_t status;       /* [4] */
  uint32_t port;         /* [8] */
  uint32_t sock_fd;      /* [12] */
  uint32_t data_len;     /* [16] */
  uint32_t peer_ip;      /* [20] */
  uint32_t reserved[2];  /* [24..31] */
  char     host[256];    /* [32..287] */
  uint8_t  data[65536];  /* [288..65823] */
};

static stealify_net_arena_t *g_a = nullptr;
#if defined(_WIN32)
static bool g_wsa_ok = false;
static SOCKET g_sock = INVALID_SOCKET;
#endif

static const b8g_lo_info_t g_info = {
  B8G_STEALIFY_ABI_MAGIC, B8G_STEALIFY_ABI_VER, 1u,
  static_cast<uint32_t>(sizeof(stealify_net_arena_t)),
  "stealify-net", "oci://stealify/modules/net:1.0.0"
};

extern "C" {

B8G_STEALIFY_EXPORT const b8g_lo_info_t *b8g_mod_info(void) { return &g_info; }

B8G_STEALIFY_EXPORT int32_t b8g_mod_init(void *p, uint64_t n) {
  if (!p || n < sizeof(stealify_net_arena_t)) return -1;
  g_a = static_cast<stealify_net_arena_t *>(p);
  g_a->magic = B8G_STEALIFY_ABI_MAGIC;
  g_a->status = 0;
#if defined(_WIN32)
  if (!g_wsa_ok) {
    WSADATA wsa{};
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) return -2;
    g_wsa_ok = true;
  }
#endif
  return 0;
}

B8G_STEALIFY_EXPORT int64_t b8g_mod_step(uint32_t op, uint64_t arg) {
  (void)arg;
  if (!g_a) return -1;
#if defined(_WIN32)
  if (op == 1u) { /* RESOLVE_HOST */
    struct addrinfo hints{}, *res = nullptr;
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    if (getaddrinfo(g_a->host, nullptr, &hints, &res) != 0 || !res) return -1;
    auto *sin = reinterpret_cast<struct sockaddr_in *>(res->ai_addr);
    g_a->peer_ip = static_cast<uint32_t>(sin->sin_addr.s_addr);
    char ipbuf[64]{};
    inet_ntop(AF_INET, &sin->sin_addr, ipbuf, sizeof(ipbuf));
    size_t len = std::strlen(ipbuf);
    std::memcpy(g_a->data, ipbuf, len + 1);
    g_a->data_len = static_cast<uint32_t>(len);
    freeaddrinfo(res);
    return 0;
  }
  if (op == 2u) { /* TCP_CONNECT */
    char port_str[16];
    std::snprintf(port_str, sizeof(port_str), "%u", g_a->port);
    struct addrinfo hints{}, *res = nullptr;
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    if (getaddrinfo(g_a->host, port_str, &hints, &res) != 0 || !res) return -1;
    SOCKET s = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
    if (s == INVALID_SOCKET) { freeaddrinfo(res); return -2; }
    if (connect(s, res->ai_addr, static_cast<int>(res->ai_addrlen)) != 0) {
      closesocket(s); freeaddrinfo(res); return -3;
    }
    freeaddrinfo(res);
    if (g_sock != INVALID_SOCKET) closesocket(g_sock);
    g_sock = s;
    g_a->sock_fd = static_cast<uint32_t>(s);
    return 0;
  }
  if (op == 3u) { /* TCP_SEND */
    if (g_sock == INVALID_SOCKET) return -1;
    int len = static_cast<int>(g_a->data_len <= sizeof(g_a->data) ? g_a->data_len : sizeof(g_a->data));
    int sent = send(g_sock, reinterpret_cast<const char *>(g_a->data), len, 0);
    return sent < 0 ? -1 : sent;
  }
  if (op == 4u) { /* TCP_RECV */
    if (g_sock == INVALID_SOCKET) return -1;
    int n = recv(g_sock, reinterpret_cast<char *>(g_a->data), static_cast<int>(sizeof(g_a->data) - 1), 0);
    if (n < 0) return -1;
    g_a->data[n] = 0;
    g_a->data_len = static_cast<uint32_t>(n);
    return n;
  }
  if (op == 5u) { /* TCP_CLOSE */
    if (g_sock != INVALID_SOCKET) { closesocket(g_sock); g_sock = INVALID_SOCKET; }
    g_a->sock_fd = 0;
    return 0;
  }
  if (op == 6u) { /* UDP_LOOPBACK_TEST */
    SOCKET s = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (s == INVALID_SOCKET) return -1;
    struct sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    addr.sin_port = 0;
    if (bind(s, reinterpret_cast<struct sockaddr *>(&addr), sizeof(addr)) != 0) { closesocket(s); return -2; }
    int alen = sizeof(addr);
    getsockname(s, reinterpret_cast<struct sockaddr *>(&addr), &alen);
    int slen = static_cast<int>(g_a->data_len <= 1024 ? g_a->data_len : 1024);
    sendto(s, reinterpret_cast<const char *>(g_a->data), slen, 0, reinterpret_cast<struct sockaddr *>(&addr), sizeof(addr));
    uint8_t rx[1024]{};
    int rlen = recvfrom(s, reinterpret_cast<char *>(rx), sizeof(rx), 0, nullptr, nullptr);
    closesocket(s);
    if (rlen != slen) return -3;
    std::memcpy(g_a->data, rx, static_cast<size_t>(rlen));
    g_a->data_len = static_cast<uint32_t>(rlen);
    return rlen;
  }
#endif
  return -2;
}

B8G_STEALIFY_EXPORT void b8g_mod_close(void) {
#if defined(_WIN32)
  if (g_sock != INVALID_SOCKET) { closesocket(g_sock); g_sock = INVALID_SOCKET; }
#endif
  g_a = nullptr;
}

} /* extern "C" */
