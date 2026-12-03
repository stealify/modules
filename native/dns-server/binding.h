/*
 * binding.h - Universal b8g-abi forwarder for dns-server component
 */

#ifndef B8G_DNS_SERVER_BINDING_H
#define B8G_DNS_SERVER_BINDING_H

#if __has_include("../../b8g-abi/b8g_abi.h")
#include "../../b8g-abi/b8g_abi.h"
#elif __has_include("../b8g-abi/b8g_abi.h")
#include "../b8g-abi/b8g_abi.h"
#elif __has_include("b8g_abi.h")
#include "b8g_abi.h"
#else
#include "../../b8g-abi/binding.h"
#endif

#endif /* B8G_DNS_SERVER_BINDING_H */
