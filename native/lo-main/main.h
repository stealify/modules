// [Auto-generated main header - awesome-os-component]
#pragma once

#if __has_include("v8_binding.h")
#include "v8_binding.h"
#elif __has_include("../v8/v8_binding.h")
#include "../v8/v8_binding.h"
#elif __has_include("v8.h")
#include "v8.h"
#endif

#include "builtins.h"
static unsigned int main_js_len = _binary_main_js_len;
static const char* main_js = (const char*)_binary_main_js_start;

// Component & Module registration function declarations
extern "C" {
  void* _register_platform_linux();
  void* _register_pico();
  void* _register_ts();
}

static void register_builtins() {
  v8::builtins_add("main.js", (const char*)_binary_main_js_start, _binary_main_js_len);
  v8::builtins_add("path.js", (const char*)_binary_path_js_start, _binary_path_js_len);
  v8::builtins_add("lib/path/path.js", (const char*)_binary_path_js_start, _binary_path_js_len);
  v8::builtins_add("COMPONENT::path", (const char*)_binary_path_js_start, _binary_path_js_len);
  v8::builtins_add("component:path", (const char*)_binary_path_js_start, _binary_path_js_len);

  v8::builtins_add("ansi.js", (const char*)_binary_ansi_js_start, _binary_ansi_js_len);
  v8::builtins_add("lib/ansi/ansi.js", (const char*)_binary_ansi_js_start, _binary_ansi_js_len);
  v8::builtins_add("COMPONENT::ansi", (const char*)_binary_ansi_js_start, _binary_ansi_js_len);
  v8::builtins_add("component:ansi", (const char*)_binary_ansi_js_start, _binary_ansi_js_len);

  v8::builtins_add("pico.js", (const char*)_binary_pico_js_start, _binary_pico_js_len);
  v8::builtins_add("lib/pico/pico.js", (const char*)_binary_pico_js_start, _binary_pico_js_len);
  v8::builtins_add("COMPONENT::pico", (const char*)_binary_pico_js_start, _binary_pico_js_len);
  v8::builtins_add("component:pico", (const char*)_binary_pico_js_start, _binary_pico_js_len);

  v8::builtins_add("fs.js", (const char*)_binary_fs_js_start, _binary_fs_js_len);
  v8::builtins_add("lib/fs/fs.js", (const char*)_binary_fs_js_start, _binary_fs_js_len);
  v8::builtins_add("COMPONENT::fs", (const char*)_binary_fs_js_start, _binary_fs_js_len);
  v8::builtins_add("component:fs", (const char*)_binary_fs_js_start, _binary_fs_js_len);

  v8::builtins_add("component-loader.js", (const char*)_binary_component_loader_js_start, _binary_component_loader_js_len);
  v8::builtins_add("lib/component-loader/component-loader.js", (const char*)_binary_component_loader_js_start, _binary_component_loader_js_len);
  v8::builtins_add("./lib/component-loader/component-loader.js", (const char*)_binary_component_loader_js_start, _binary_component_loader_js_len);
  v8::builtins_add("COMPONENT::component-loader", (const char*)_binary_component_loader_js_start, _binary_component_loader_js_len);
  v8::builtins_add("component:component-loader", (const char*)_binary_component_loader_js_start, _binary_component_loader_js_len);

  v8::modules_add("platform-linux", &_register_platform_linux);
  v8::modules_add("platform_linux", &_register_platform_linux);
  v8::modules_add("platform", &_register_platform_linux);
  v8::modules_add("core", &_register_platform_linux);
  v8::modules_add("pico", &_register_pico);
  v8::modules_add("ts", &_register_ts);
}

static const char* index_js = nullptr;
static unsigned int index_js_len = 0;
static const char* v8flags = "--stack-trace-limit=10 --use-strict --turbo-fast-api-calls --no-freeze-flags-after-init";
static unsigned int _v8flags_from_commandline = 0;
static unsigned int _v8_threads = 2;
static unsigned int _v8_cleanup = 0;
static unsigned int _on_exit = 0;
