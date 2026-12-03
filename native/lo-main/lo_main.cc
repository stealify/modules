#if defined(_WIN64)
  #if __has_include("main_win.h")
    #include "main_win.h"
    #define HAS_MAIN_HEADER 1
  #elif __has_include("../../main_win.h")
    #include "../../main_win.h"
    #define HAS_MAIN_HEADER 1
  #endif
#else
  #if __has_include("main.h")
    #include "main.h"
    #define HAS_MAIN_HEADER 1
  #elif __has_include("../../main.h")
    #include "../../main.h"
    #define HAS_MAIN_HEADER 1
  #endif
#endif

// Fallbacks if no generated main header is included
#ifndef HAS_MAIN_HEADER
static const char* main_js = nullptr;
static unsigned int main_js_len = 0;
static void register_builtins() {}
static const char* index_js = nullptr;
static unsigned int index_js_len = 0;
static const char* v8flags = "--stack-trace-limit=10 --use-strict --turbo-fast-api-calls --no-freeze-flags-after-init";
static unsigned int _v8flags_from_commandline = 0;
static unsigned int _v8_threads = 2;
static unsigned int _v8_cleanup = 0;
static unsigned int _on_exit = 0;
#endif

#if __has_include("v8_binding.h")
#include "v8_binding.h"
#elif __has_include("../v8/v8_binding.h")
#include "../v8/v8_binding.h"
#else
#include "lib/v8/v8_binding.h"
#endif

#include <cstring>

/**
 * lo_main:
 * Default CLI main entry point. Passes command-line variables and embedded builtins
 * to the v8 engine component.
 */
int lo_main(int argc, char **argv) {
  v8_main_options_t cfg;
  std::memset(&cfg, 0, sizeof(cfg));
  cfg.main_src = main_js;
  cfg.main_len = main_js_len;
  cfg.index_src = index_js;
  cfg.index_len = index_js_len;
  cfg.v8flags = v8flags;
  cfg.v8_threads = _v8_threads;
  cfg.v8flags_from_commandline = _v8flags_from_commandline;
  cfg.cleanup_isolate = _v8_cleanup;
  cfg.on_exit = _on_exit;
  cfg.register_builtins_fn = register_builtins;
  return v8_main_run(argc, argv, &cfg);
}

#if !defined(NO_MAIN_ENTRY)
int main(int argc, char **argv) {
  return lo_main(argc, argv);
}
#endif
