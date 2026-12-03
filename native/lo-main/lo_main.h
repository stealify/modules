#pragma once

#ifndef DLL_PUBLIC
  #if defined(_WIN32)
    #define DLL_PUBLIC __declspec(dllexport)
  #elif defined(__GNUC__)
    #define DLL_PUBLIC __attribute__ ((visibility ("default")))
  #else
    #define DLL_PUBLIC
  #endif
#endif

#ifdef __cplusplus
extern "C" {
#endif

typedef struct lo_main_config_s {
  const char* entry_script_path;
  const char* snapshot_path;
  int cleanup_isolate;
  int on_exit;
} lo_main_config_t;

/**
 * Standard runtime CLI main entry point.
 * Parses command-line flags, configures snapshots/V8, and executes the JS main runtime.
 */
DLL_PUBLIC int lo_main(int argc, char** argv);

/**
 * Configurable runtime main entry point.
 */
DLL_PUBLIC int lo_main_run(int argc, char** argv, const lo_main_config_t* config);

#ifdef __cplusplus
}
#endif
