/*
 * main.cc - Standalone Bare-Metal PID 1 Runtime Entrypoint for lo Scheduler
 *
 * Designed to execute as the permanent PID 1 init process in bare-metal appliances
 * or as an autonomous multi-core system service.
 *
 * Responsibilities:
 * - Signal trap management (SIGINT, SIGTERM, SIGCHLD process reaping)
 * - Hardware core enumeration and affinity pinning
 * - Spawning 1 V8 Isolate & event loop per core via scheduler
 * - Continuous telemetry loop keeping the root process permanently alive
 */

#include "scheduler.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <csignal>
#include <atomic>
#include <thread>
#include <chrono>

#if defined(_WIN32)
  #include <windows.h>
#else
  #include <unistd.h>
  #include <sys/wait.h>
#endif

static std::atomic<bool> g_shutdown_requested{false};
static scheduler_context_t* g_scheduler_ctx = nullptr;

#if defined(_WIN32)
static BOOL WINAPI console_ctrl_handler(DWORD ctrl_type) {
  switch (ctrl_type) {
    case CTRL_C_EVENT:
    case CTRL_BREAK_EVENT:
    case CTRL_CLOSE_EVENT:
    case CTRL_SHUTDOWN_EVENT:
      fprintf(stdout, "[PID1] Shutdown signal received. Stopping scheduler...\n");
      g_shutdown_requested = true;
      return TRUE;
    default:
      return FALSE;
  }
}
#else
static void signal_handler(int signum) {
  if (signum == SIGINT || signum == SIGTERM) {
    fprintf(stdout, "\n[PID 1] Caught termination signal (%d). Shutting down...\n", signum);
    g_shutdown_requested = true;
  } else if (signum == SIGCHLD) {
    // Reap zombie processes in PID 1 mode
    while (waitpid(-1, nullptr, WNOHANG) > 0) {}
  }
}
#endif

static void sample_task(void* arg) {
  // Sample workload executed inside core isolate context
  uint64_t id = reinterpret_cast<uint64_t>(arg);
  // Simulates I/O or isolate task processing
}

int main(int argc, char** argv) {
  uint32_t num_cores = scheduler_cpu_count();
  uint16_t listen_port = 0;
  uint16_t http_port = 8080;
  uint16_t https_port = 0;
  uint16_t mysql_port = 3306;
  uint16_t git_port = 9418;

  fprintf(stdout, "========================================================\n");
  fprintf(stdout, "🚀 AwesomeOS Multi-Core Scheduler (PID 1 / Standalone Host)\n");
  fprintf(stdout, "   Zero-Context-Switch HTTP / HTTPS / Git / MySQL Native Host\n");
  fprintf(stdout, "========================================================\n");
  fprintf(stdout, "[Init] Detected Hardware Cores : %u\n", num_cores);

  for (int i = 1; i < argc; ++i) {
    if (strncmp(argv[i], "--http-port=", 12) == 0) {
      http_port = static_cast<uint16_t>(atoi(argv[i] + 12));
    } else if (strncmp(argv[i], "--https-port=", 13) == 0) {
      https_port = static_cast<uint16_t>(atoi(argv[i] + 13));
    } else if (strncmp(argv[i], "--mysql-port=", 13) == 0) {
      mysql_port = static_cast<uint16_t>(atoi(argv[i] + 13));
    } else if (strncmp(argv[i], "--git-port=", 11) == 0) {
      git_port = static_cast<uint16_t>(atoi(argv[i] + 11));
    } else if (strncmp(argv[i], "--port=", 7) == 0) {
      listen_port = static_cast<uint16_t>(atoi(argv[i] + 7));
    } else if (strncmp(argv[i], "--cores=", 8) == 0) {
      num_cores = static_cast<uint32_t>(atoi(argv[i] + 8));
    }
  }

  // Register signal traps
#if defined(_WIN32)
  SetConsoleCtrlHandler(console_ctrl_handler, TRUE);
#else
  struct sigaction sa;
  std::memset(&sa, 0, sizeof(sa));
  sa.sa_handler = signal_handler;
  sigaction(SIGINT, &sa, nullptr);
  sigaction(SIGTERM, &sa, nullptr);
  sigaction(SIGCHLD, &sa, nullptr);
#endif

  // Configure and create scheduler
  scheduler_config_t config;
  std::memset(&config, 0, sizeof(config));
  config.num_cores = num_cores;
  config.bind_address = "0.0.0.0";
  config.port = listen_port;
  config.http_port = http_port;
  config.https_port = https_port;
  config.mysql_port = mysql_port;
  config.git_port = git_port;
  config.enable_auto_demux = true;
  config.backlog = 4096;
  config.pin_threads = true;

  fprintf(stdout, "[Init] Initializing 1 Isolate & Event Loop per Core...\n");
  g_scheduler_ctx = scheduler_create(&config);
  if (!g_scheduler_ctx) {
    fprintf(stderr, "[Error] Failed to initialize scheduler.\n");
    return 1;
  }

  if (scheduler_start(g_scheduler_ctx) != 0) {
    fprintf(stderr, "[Error] Failed to start scheduler worker loops.\n");
    scheduler_destroy(g_scheduler_ctx);
    return 1;
  }

  fprintf(stdout, "[Init] Scheduler active.\n");
  if (config.http_port > 0) {
    fprintf(stdout, "       👉 HTTP Server         : http://%s:%u (Zero-Context-Switch)\n", config.bind_address, config.http_port);
    fprintf(stdout, "       👉 Git Smart-HTTP      : http://%s:%u/<repo>.git (In-Process V8 Authorized)\n", config.bind_address, config.http_port);
  }
  if (config.https_port > 0) {
    fprintf(stdout, "       👉 HTTPS Server        : https://%s:%u (Zero-Context-Switch)\n", config.bind_address, config.https_port);
  }
  if (config.git_port > 0) {
    fprintf(stdout, "       👉 Git Pack Wire       : git://%s:%u (Direct CAS Ingestion)\n", config.bind_address, config.git_port);
  }
  if (config.mysql_port > 0) {
    fprintf(stdout, "       👉 MySQL Interceptor   : mysql://%s:%u (Zero-Copy Query Rewriter)\n", config.bind_address, config.mysql_port);
  }

  // Allocate telemetry buffers
  std::vector<core_telemetry_t> core_stats(num_cores);
  scheduler_telemetry_t telem;
  telem.cores = core_stats.data();

  // Primary supervisory loop (keeps PID 1 alive permanently)
  uint64_t tick = 0;
  while (!g_shutdown_requested) {
    std::this_thread::sleep_for(std::chrono::seconds(5));
    tick++;

    if (scheduler_get_telemetry(g_scheduler_ctx, &telem) == 0) {
      fprintf(stdout, "[Status] Uptime: %llus | HTTP: %llu | Git Ops: %llu | MySQL Queries: %llu | Tasks: %llu | Workers: %u\n",
              static_cast<unsigned long long>(telem.uptime_ms / 1000),
              static_cast<unsigned long long>(telem.total_http_requests),
              static_cast<unsigned long long>(telem.total_git_operations),
              static_cast<unsigned long long>(telem.total_mysql_queries),
              static_cast<unsigned long long>(telem.total_tasks),
              telem.num_workers);

      // Submit test work-stealing ping to demonstrate round-robin
      scheduler_dispatch(g_scheduler_ctx, static_cast<uint32_t>(tick % num_cores), sample_task, reinterpret_cast<void*>(tick));
    }
  }

  fprintf(stdout, "[PID 1] Initiating graceful shutdown of all core workers...\n");
  scheduler_stop(g_scheduler_ctx);
  scheduler_destroy(g_scheduler_ctx);
  fprintf(stdout, "[PID 1] Scheduler cleanly halted. Exiting.\n");

  return 0;
}
