/**
 * @file snapshot.h
 * @description Legacy forwarder to lib/v8/v8_snapshot.h. Note: lib/snapshot is deprecated in favor of lib/v8.
 */

#pragma once

#if __has_include("../v8/v8_snapshot.h")
#include "../v8/v8_snapshot.h"
#elif __has_include("v8_snapshot.h")
#include "v8_snapshot.h"
#elif __has_include("../v8_snapshot/snapshot.h")
#include "../v8_snapshot/snapshot.h"
#endif
