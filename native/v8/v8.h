/**
 * @file v8.h
 * @description Engine header and diagnostics forwarder.
 */

#pragma once
#if defined(__has_include)
  #if __has_include("include/v8.h")
    #include "include/v8.h"
  #endif
#endif
#include "v8_diagnostics.h"
#include "v8_snapshot.h"
#include "v8_binding.h"
